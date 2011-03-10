/**
\author Andres Cabrera
*/

#include "lorisanalysis.h"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <algorithm>

#include <limits.h> // for UINT_MAX value
#include "Loris/KaiserWindow.h"
#include "Loris/BreakpointEnvelope.h"

// From http://music.columbia.edu/cmc/music-dsp/musicdspFAQ.html#denormals
#define IS_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) == 0)
#define IS_ALMOST_DENORMAL(f) (fabs(f) < 3.e-34)
//#define IS_ALMOST_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) < 0x08000000)

/// \todo What to do with sample rate, should it be here?
/// \todo hopsize and alpha should be related
// hop time (in seconds) is the inverse of the
//  window width....really. Smith and Serra (1990) cite
//  Allen (1977) saying: a good choice of hop is the window
//  length divided by the main lobe width in frequency samples,
//  which turns out to be just the inverse of the width.
/// \todo Loris calculates the length of the kaiser window independently to the FFT window size
/// \todo frequency drift should be frequency dependant (it should be a factor of frequency to accomodate the ear's perception
LorisAnalysis::LorisAnalysis(double resolutionHz, double windowWidthHz , unsigned int maxPartials)
{
  m_srate = 44100.0;
//  m_winsize = winsize;
  m_maxPartials = maxPartials;
  m_processedSamples = 0;
//  double resolutionHz = m_srate/m_winsize;
  m_freqFloor = resolutionHz;
  m_ampFloor = -60.0; // FIXME put back to -90.0
  m_driftFactor = 0.1;
  m_windowWidth = windowWidthHz;
  m_sideLobeLevel = 90;  // Inverse value of amp floor
  m_hopsize = (double) m_srate/(double) m_windowWidth; // See Loris Analyzer.C:414 for explanation
  m_cropTime = m_hopsize/ m_srate ;
//  m_freqDrift = 0.5 * resolutionHz;  // FIXME use proper value

#ifdef SP_INTERNAL_ANALYSIS
  m_breakPoints = (BreakPoint *) calloc(SP_MAX_BREAKPOINTS, sizeof(BreakPoint));
  for (unsigned int i = 0 ; i < SP_MAX_BREAKPOINTS ; i++ ) {
    m_breakPoints[i].amp = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].freq = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].phs = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].bw = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].offset = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].numPartials = 0;
  }
  m_numBreakPoints = 0;
  m_fftnew = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * m_winsize);
  m_windowfn =  (double *) calloc (m_winsize, sizeof(double));
  fillWindowFn(m_winsize, alpha);
  m_plan = fftw_plan_dft_r2c_1d(m_winsize,  m_buffer, m_fftnew, FFTW_ESTIMATE);
//  fftw_print_plan(m_plan);
#else
  double winshape = Loris::KaiserWindow::computeShape(m_sideLobeLevel );
  m_winsize = Loris::KaiserWindow::computeLength( m_windowWidth / m_srate, winshape );
  if (! (m_winsize % 2 == 0)) {
      ++m_winsize;
  }
//  m_winsize = 2048;
//  winshape = 0.3 * M_PI;
//  m_hopsize = 512;
  m_winBuffer = (double *) calloc (m_winsize, sizeof(double));
  m_inputBuffer = (double *) calloc (m_winsize * 2, sizeof(double));
  m_inBufferWrite = 0;
  m_inBufferRead = 0;
  window.resize(m_winsize);
  windowDerivative.resize(m_winsize);
  Loris::KaiserWindow::buildWindow( window, winshape );
  Loris::KaiserWindow::buildTimeDerivativeWindow( windowDerivative, winshape );

  std::cerr << "Kaiser window " << m_winsize << " shape: " << winshape << " Hopsize: " << m_hopsize <<std::endl;
  m_spectrum = new Loris::ReassignedSpectrum(window, windowDerivative);
  m_selector = new Loris::SpectralPeakSelector(m_srate, m_cropTime);
  Loris::BreakpointEnvelope reference(1.0);
  m_builder = new Loris::PartialBuilder(1000*m_driftFactor, reference);
//  m_freqResolutionEnv.reset( new Loris::LinearEnvelope(  ) );
#endif
}

LorisAnalysis::~LorisAnalysis()
{
  free(m_winBuffer);
  free(m_inputBuffer);
#ifdef SP_INTERNAL_ANALYSIS
  free(m_fftnew);
  free(m_windowfn);
  fftw_destroy_plan(m_plan);
  for (unsigned int i = 0 ; i < SP_MAX_BREAKPOINTS ; i++ ) {
    free(m_breakPoints[i].amp);
    free(m_breakPoints[i].freq);
    free(m_breakPoints[i].phs);
    free(m_breakPoints[i].bw);
    free(m_breakPoints[i].offset);
  }
  free(m_breakPoints);
#else
  free(m_spectrum);
  free(m_selector);
  free(m_builder);
#endif
}

void LorisAnalysis::reset()
{
  m_inBufferWrite = 0;
  m_inBufferRead = 0;
#ifdef SP_INTERNAL_ANALYSIS
  m_numBreakPoints = 0;
#endif
}

/** \todo Fix setting of breakpoint offset
\todo check if amplitude scaling is correct
*/
void LorisAnalysis::processBuffer(double *inbuf, unsigned int nsamps)
{
  assert(nsamps < m_winsize * 2);
//  std::cerr << "LorisAnalysis::processBuffer (double buffer)" << std::endl;
  double *buf;
  int totalsamps;
//  double *ringbuf = m_inputBuffer + m_inBufferWrite;
  for (int i = 0; i < nsamps; i++) {
    m_inputBuffer[m_inBufferWrite] = *inbuf++;
    m_inBufferWrite++;
    if (m_inBufferWrite == m_winsize * 2) {
      m_inBufferWrite = 0;
    }
  }
  totalsamps = m_inBufferWrite - m_inBufferRead;
  if (totalsamps < 0) {
    totalsamps += m_winsize * 2;
  }
  while (totalsamps >= m_winsize) {
    const double currentFrameSamples = m_processedSamples + m_winsize/2;
    buf = m_winBuffer;
#ifdef SP_INTERNAL_ANALYSIS
    double *winfn;
    winfn = m_windowfn;
    while (tailsz-- > 0) {
      *buf++ = (*buft++)  * (*winfn++);
    }
    for (unsigned int i = 0; i < m_winsize - m_tailSize; i++) { /* copy new buffer while transforming to double */
//      std::cerr << "LorisAnalysis::processBuffer "  << nsamps <<"--"<< m_tailSize << "...---" << *buf <<  std::endl;
      *buf++ = (*bufin++  * *winfn++);
    }
    /* fftwf_  could be used to avoid the conversion to doubles, but this seems fast enough anyway and you get double precision */
    fftw_execute(m_plan); // Remember to put windowing back if using this!
#else
    for (int i = 0; i < m_winsize; i++) {
      int winindex = m_inBufferRead + i;
      while (winindex > m_winsize * 2) {
        winindex = winindex - m_winsize * 2;
      }
      *buf++ = m_inputBuffer[winindex];
    }
    m_spectrum->transform(m_winBuffer, m_winBuffer + m_winsize/2, m_winBuffer + m_winsize);
    Loris::Peaks peaks = m_selector->selectPeaks(*m_spectrum, m_freqFloor);
    Loris::Peaks::iterator it = peaks.begin();
//    while (it != peaks.end()) {
//      std::cerr << "Peak " << (*it).frequency() << " Hz - " << (*it).amplitude() << std::endl;
//      it++;
//    }
    Loris::Peaks::iterator rejected = thinPeaks( peaks, m_processedSamples/m_srate );
    peaks.erase(rejected, peaks.end());
    m_builder->buildPartials(peaks, (currentFrameSamples - (m_winsize/2))/m_srate ); // Time is middle of window
    m_partials =  m_builder->mCollectedPartials; // Very inefficient!
    std::cerr << "Num partials " << m_partials.size() << std::endl;

    // Assign noise band
#endif
    totalsamps -= m_hopsize;
    m_inBufferRead += m_hopsize;
    while (m_inBufferRead > m_winsize * 2) {
      m_inBufferRead = m_inBufferRead - m_winsize * 2;
    }
    m_processedSamples += m_hopsize;
#ifdef SP_INTERNAL_ANALYSIS
    if (m_numBreakPoints < SP_MAX_BREAKPOINTS) {
      for (int i = 0; i < peaks.size(); i++) {
        double newreal, newimag;
        newreal = m_fftnew[i][0];
        newimag = m_fftnew[i][1];
        std::cerr << i << " - real " << newreal << " imag " << newimag << std::endl;
        m_breakPoints[m_numBreakPoints].amp[i] = sqrt(newreal * newreal + newimag * newimag) * 2.0 /m_winsize;
        m_breakPoints[m_numBreakPoints].freq[i] = ( i  != 0 ? m_srate * i / m_winsize : 0 );
        m_breakPoints[m_numBreakPoints].phs[i] = atan2(newreal, newimag);
        m_breakPoints[m_numBreakPoints].bw[i] = 0;
      }
      m_breakPoints[m_numBreakPoints].sampoffset = 0;   // Fix
      m_breakPoints[m_numBreakPoints].numPartials = peaks.size();
      m_numBreakPoints++;
    }
    else {
      std::cerr << "LorisAnalysis::processBuffer SP_MAX_BREAKPOINTS exceeded" << std::endl;
    }
#else
//    Loris::PartialList::iterator it;
//    int j = 0;
//    it =m_partials.begin();
//    while ( it != m_partials.end()) {
//      printf("Partial %i-", j);
//      int k = 0;
//      Loris::Breakpoint b = (*it).first();
//      std::map< double, Loris::Breakpoint > map = (*it)._breakpoints;
//      std::map< double, Loris::Breakpoint >::iterator it2 = map.begin();
//      while (it2 != map.end() ) {
//        printf("BKP %i:\n\tTime: %f\n\tAmp %f\n\tFreq %f\n\tPhase %f\n\tBw %f\n", k ,
//               it2->first, it2->second.amplitude(), it2->second.frequency(), it2->second.phase(), it2->second.bandwidth());
//        k++;
//        it2++;
//      }
//      it++;
//      j++;
//    }
#endif
  }
#ifdef SP_INTERNAL_ANALYSIS
#else
//  m_builder->finishBuilding(m_partials); // What exactly does this do? Loris says: //  unwarp the Partial frequency envelopes
#endif
}

#ifdef SP_INTERNAL_ANALYSIS
/// \todo Check a minor discrepancy in the window values against numpy
void LorisAnalysis::fillWindowFn(unsigned short size, double alpha)
{
  double *fn = m_windowfn;
  double factor;
  const unsigned int M = size - 1;
  const double beta = M_PI * alpha;
  const double invdenom = 1.0 / zerothInvBessel(beta);
  double kvalue;
  for (int i = 0; i < size; i++) {
    factor = ((2.0 * i) / M) - 1.0;
    kvalue = zerothInvBessel(beta * sqrt(1 - factor*factor)) * invdenom ;
    *fn++ = kvalue;
  }
}

void LorisAnalysis::fillTimeDerivativeFn(unsigned short size, double alpha )
{
    const unsigned int M = size - 1;
    const double beta = M_PI * alpha;
    double *fn = m_derivwinfn;
    const double invm = 1.0 / M;
    const double commonFac = - 2.0 * beta / (M * zerothInvBessel( beta ) );
    *fn++ = 0.0;
    for ( unsigned int n = 1; n < M; ++n )
    {
        const double K = (2.0 * n * invm) - 1.0;
        const double arg = sqrt( 1.0 - (K * K) );
        *fn++ = commonFac * firstInvBessel( beta * arg ) * K / arg;
    }
    *fn = 0.0;
}

double LorisAnalysis::zerothInvBessel(double x)
{
  double I0 = 0.0;
  const double eps = 0.000000001;
  double term = 1.0;
  double m = 0.0;
  while(term  > eps * I0)
  {
      I0 += term;
      ++m;
      term *= (x*x) / (4*m*m);
  }
  return I0;
}

/// \todo Already better precision than original Loris, but how much more is needed?
double LorisAnalysis::firstInvBessel(double x)
{
  double I1 = 0.0;
  const double eps = 0.000000001;
  double term = .5*x;
  double m = 0.0;
  while(term  > eps * I1)
  {
      I1 += term;
      ++m;
      term *= (x*x) / (4*m*(m+1));
  }
  return I1;
}
#else

// ---------------------------------------------------------------------------
//	can_mask
// ---------------------------------------------------------------------------
//	functor used for identying peaks that are too close
//	in frequency to another louder peak:
struct can_mask
{
        //	masking occurs if any (louder) peak falls
        //	in the frequency range delimited by fmin and fmax:
        bool operator()( const Loris::SpectralPeak & v )  const
        {
                return	( v.frequency() > _fmin ) &&
                                ( v.frequency() < _fmax );
        }

        //	constructor:
        can_mask( double x, double y ) :
                _fmin( x ), _fmax( y )
                { if (x>y) std::swap(x,y); }

        //	bounds:
private:
        double _fmin, _fmax;
};


// ---------------------------------------------------------------------------
//	negative_time
// ---------------------------------------------------------------------------
//	functor used to identify peaks that have reassigned times
//	before 0:
struct negative_time
{
        //	negative times occur when the reassigned time
        // 	plus the current frame time is less than 0:
  bool operator()( const Loris::Peaks::value_type & v )  const
        {
                return 0 > ( v.time() + _frameTime );
        }

        //	constructor:
        negative_time( double t ) :
                _frameTime( t ) {}

        //	bounds:
private:
        double _frameTime;

};
// ---------------------------------------------------------------------------
//	thinPeaks (HELPER)
// ---------------------------------------------------------------------------
//	Reject peaks that are too quiet (low amplitude). Peaks that are retained,
//	but are quiet enough to be in the specified fadeRange should be faded.
//	Peaks having negative times are also rejected.
//
//	This is exactly the same as the basic peak selection strategy, there
//	is no tracking here.
//
//	Rejected peaks are placed at the end of the peak collection.
//	Return the first position in the collection containing a rejected peak,
//	or the end of the collection if no peaks are rejected.
//
//	This used to be part of SpectralPeakSelector, but it really had no place
//	there. It _should_ remove the rejected peaks, but for now, those are needed
//	by the bandwidth association strategy.
//
Loris::Peaks::iterator
LorisAnalysis::thinPeaks( Loris::Peaks & peaks, double frameTime  )
{
  const double ampFloordB = m_ampFloor;

  //  fade quiet peaks out over 10 dB:
  const double fadeRangedB = 10.0;

  //	compute absolute magnitude thresholds:
  const double threshold = std::pow( 10., 0.05 * ampFloordB );
  const double beginFade = std::pow( 10., 0.05 * (ampFloordB+fadeRangedB) );

  //	louder peaks are preferred, so consider them
  //	in order of louder magnitude:
  std::sort( peaks.begin(), peaks.end(), Loris::SpectralPeak::sort_greater_amplitude );

  //  negative times are not real, but still might represent
  //  a noisy part of the spectrum...
  Loris::Peaks::iterator bogusTimes =
      std::remove_if( peaks.begin(), peaks.end(), negative_time( frameTime ) );

  //	...get rid of them anyway
  peaks.erase( bogusTimes, peaks.end() );
  bogusTimes = peaks.end();

  Loris::Peaks::iterator it = peaks.begin();
  Loris::Peaks::iterator beginRejected = it;

//  const double freqResolution =
//      std::max( m_freqResolutionEnv->valueAt( frameTime ), 0.0 );

  while ( it != peaks.end() )
  {
    Loris::SpectralPeak & pk = *it;

    //	keep this peak if it is loud enough and not
    //	 too near in frequency to a louder one:
    double lower = pk.frequency() - 30;
    double upper = pk.frequency() + 30;
//    double lower = pk.frequency() * (1 - m_driftFactor);
//    double upper = pk.frequency() *( 1 + m_driftFactor);
    if ( pk.amplitude() > threshold &&
         beginRejected == std::find_if( peaks.begin(), beginRejected, can_mask(lower, upper) ) )
    {
      //	this peak is a keeper, fade its
      //	amplitude if it is too quiet:
      if ( pk.amplitude() < beginFade )
      {
        double alpha = (beginFade - pk.amplitude())/(beginFade - threshold);
        pk.setAmplitude( pk.amplitude() * (1. - alpha) );
      }

      //	keep retained peaks at the front of the collection:
      if ( it != beginRejected )
      {
        std::swap( *it, *beginRejected );
      }
      ++beginRejected;
    }
    ++it;
  }

  // debugger << "thinPeaks retained " << std::distance( peaks.begin(), beginRejected ) << endl;

  //  remove rejected Breakpoints:
  //peaks.erase( beginRejected, peaks.end() );

  return beginRejected;
}

#endif
