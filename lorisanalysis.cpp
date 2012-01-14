/**
\author Andres Cabrera
*/

#include "lorisanalysis.h"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <list>

#include <limits.h> // for UINT_MAX value
#include "Loris/KaiserWindow.h"
#include "Loris/BreakpointEnvelope.h"
#include "Loris/AssociateBandwidth.h"

// From http://music.columbia.edu/cmc/music-dsp/musicdspFAQ.html#denormals
#define IS_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) == 0)
#define IS_ALMOST_DENORMAL(f) (fabs(f) < 3.e-34)
//#define IS_ALMOST_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) < 0x08000000)

#define SP_IN_BUFFER_SIZE 8192

// From Loris:
static unsigned long nextPO2( unsigned long N )
{
	return (unsigned long)ceil( log( double(N) ) / log( 2. ) );
}


/// \todo Loris calculates the length of the kaiser window independently to the FFT window size
/// \todo Use spectrum buffer to calculate stochastic part.
LorisAnalysis::LorisAnalysis(PartialCollection *partialCollection,
							 double sampleRate, double minFrequency,
							 double windowWidthHz , unsigned int maxPartials)
{
	m_spectrum = 0;
	m_winBuffer = 0;
	m_inputBuffer = 0; // Set pointers to NULL
	m_srate = sampleRate;
	m_maxPartials = maxPartials;
	m_processedSamples = 0;
	m_freqFloor = minFrequency;
	m_ampFloor = -90.0;
	m_maxFreqDev = 0.05;
	m_windowWidth = windowWidthHz;
	m_sideLobeHysteresis = 30.0;
	m_sideLobeLevel = m_ampFloor;
	m_partialCollection = partialCollection;
	setResolution(windowWidthHz);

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

	m_selector = new Loris::SpectralPeakSelector(m_srate, m_cropTimeSamples);
	m_builder = new RtPartialBuilder(m_maxFreqDev);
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
	for (int i = 0; i < m_maxPartials; i++) {
		free(m_partials[i].partial);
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

void LorisAnalysis::setResolution(double resolution)
{
#ifdef SP_INTERNAL_ANALYSIS

#else
	m_windowWidth = resolution * 2;
	m_winshape = Loris::KaiserWindow::computeShape(-m_sideLobeLevel );
	m_winsize = Loris::KaiserWindow::computeLength( m_windowWidth / m_srate, m_winshape );
	if (! (m_winsize % 2)) {
		++m_winsize;
	}
	m_hopsize = (double) m_srate/(double) m_windowWidth; // See Loris Analyzer.C:414 for explanation
	m_cropTimeSamples = m_hopsize;
	m_window.resize(m_winsize);
	m_windowDerivative.resize(m_winsize);
	Loris::KaiserWindow::buildWindow( m_window, m_winshape );
	Loris::KaiserWindow::buildTimeDerivativeWindow( m_windowDerivative, m_winshape );

	m_specBufferSize = 6;
	m_specIndex = 0;
//	m_ftBuffer = std::vector<Loris::FourierTransform>(m_specBufferSize,Loris::FourierTransform(nextPO2(m_winsize)));
//	m_reassignedBuffer = std::vector<Loris::FourierTransform>(m_specBufferSize,Loris::FourierTransform(nextPO2(m_winsize)));
	if (m_spectrum) {
		delete (m_spectrum);
	}
	m_spectrum = new Loris::ReassignedSpectrum(m_window, m_windowDerivative);
	if (m_winBuffer) {
		free(m_winBuffer);
	}
	if (m_inputBuffer) {
		free(m_inputBuffer);
	}
	m_winBuffer = (double *) calloc (m_winsize * 2, sizeof(double));
	m_inputBuffer = (double *) calloc (SP_IN_BUFFER_SIZE, sizeof(double));
	m_inBufferWrite = 0;
	m_inBufferRead = 0;
#endif
	std::cerr << "Kaiser window " << m_winsize << " shape: " << m_winshape << " Hopsize: " << m_hopsize <<std::endl;
}


void LorisAnalysis::setSidelobeLevel(double level)
{
	m_sideLobeLevel = level;
	m_ampFloor = level;
	setResolution(m_windowWidth/2);
}

void LorisAnalysis::setHop(double hop)
{
	if (hop == -1.0) {
		return;
	}
	m_hopsize = hop * m_srate;
	std::cerr << "Kaiser window " << m_winsize << " shape: " << m_winshape << " Hopsize: " << m_hopsize <<std::endl;

}


void LorisAnalysis::setResolution2(double resolution)
{
#ifdef SP_INTERNAL_ANALYSIS

#else
	m_windowWidth2 = resolution * 2;
	m_winshape2 = Loris::KaiserWindow::computeShape(-m_sideLobeLevel2 );
	m_winsize2 = Loris::KaiserWindow::computeLength( m_windowWidth2 / m_srate, m_winshape2 );
	if (! (m_winsize2 % 2)) {
		++m_winsize2;
	}
	m_hopsize2 = (double) m_srate/(double) m_windowWidth2; // See Loris Analyzer.C:414 for explanation
//	m_cropTimeSamples = m_hopsize;
	m_window2.resize(m_winsize2);
	m_windowDerivative2.resize(m_winsize2);
	Loris::KaiserWindow::buildWindow( m_window2, m_winshape2 );
	Loris::KaiserWindow::buildTimeDerivativeWindow( m_windowDerivative2, m_winshape2 );

#endif
	std::cerr << "Kaiser window 2--" << m_winsize2 << " shape: " << m_winshape2 << " Hopsize: " << m_hopsize2 <<std::endl;
}


void LorisAnalysis::setSidelobeLevel2(double level)
{
	m_sideLobeLevel2 = level;
	setResolution2(m_windowWidth2/2);
}

void LorisAnalysis::setHop2(double hop)
{
	if (hop == -1.0) {
		return;
	}
	m_hopsize2 = hop * m_srate;
	std::cerr << "Kaiser window 2--" << m_winsize2 << " shape: " << m_winshape2 << " Hopsize: " << m_hopsize2 <<std::endl;
}

/** \todo Fix setting of breakpoint offset
*/
void LorisAnalysis::processBuffer(double *inbuf, unsigned int nsamps)
{
	assert(nsamps < (unsigned int) m_winsize * 2);
	assert(m_winsize < SP_IN_BUFFER_SIZE);
	double *buf;
	int totalsamps;
	//  double *ringbuf = m_inputBuffer + m_inBufferWrite;
	for (unsigned int i = 0; i < nsamps; i++) {
		m_inputBuffer[m_inBufferWrite] = *inbuf++;
		m_inBufferWrite++;
		if (m_inBufferWrite == SP_IN_BUFFER_SIZE) {
			m_inBufferWrite = 0;
		}
	}
	totalsamps = m_inBufferWrite - m_inBufferRead;
	if (totalsamps < 0) {
		totalsamps += SP_IN_BUFFER_SIZE;
	}
	while (totalsamps > m_winsize) {
		//    const double currentFrameSamples = m_processedSamples + m_winsize/2;
		buf = m_winBuffer;

		std::auto_ptr< Loris::AssociateBandwidth > bwAssociator;
		bwAssociator.reset( new Loris::AssociateBandwidth( 2000, m_srate ) );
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
		for (int i = 0; i < m_winsize + 1; i++) {
			int winindex = m_inBufferRead + i;
			while (winindex >= SP_IN_BUFFER_SIZE) {
				winindex = winindex - SP_IN_BUFFER_SIZE;
			}
			m_winBuffer[i] = m_inputBuffer[winindex];
		}

#ifdef SP_STORE_INTERNAL_DATA
		m_internalData.newWindow(m_processedSamples, m_winsize);
#endif
		m_spectrum->transform(m_winBuffer, m_winBuffer + m_winsize/2, m_winBuffer + m_winsize);
		// Store analysis in buffer
//		m_ftBuffer[m_specIndex] = m_spectrum->getMagnitudeTransform();
//		m_reassignedBuffer[m_specIndex++] = m_spectrum->getCorrectionTransform();
		if (m_specIndex == m_specBufferSize) {
			m_specIndex = 0;
		}
		Loris::Peaks peaks = m_selector->selectPeaks(*m_spectrum, m_freqFloor);
#ifdef SP_DIAGNOSTICS
		std::cerr << "--- Analyse Block. Processed samples = " << m_processedSamples <<  std::endl;
#endif
#ifdef SP_DEEP_DIAGNOSTICS
		int c = 0;
		Loris::Peaks::iterator itp = peaks.begin();
		std::cerr << "Peaks detected: " << std::endl;
		while (itp != peaks.end()) {
			std::cerr << "Peak " << c << ":" << (*itp).frequency() << " Hz - " << (*itp).amplitude() << std::endl;
			itp++; c++;
		}
#endif // SP_DEEP_DIAGNOSTICS
		Loris::Peaks::iterator rejected = thinPeaks( peaks, m_processedSamples, m_spectrum );
		// Mixed phase derivative is stored on the bw parameter (as a hack), so clear it
		for ( Loris::Peaks::iterator it = peaks.begin(); it != peaks.end(); ++it ) {
			Loris::SpectralPeak & pk = *it;
			pk.setBandwidth( 0 );
		}
		bwAssociator->associateBandwidth( peaks.begin(), rejected, peaks.end() );
		peaks.erase(rejected, peaks.end());
#ifdef SP_DEEP_DIAGNOSTICS
		std::cerr << "Peaks left after rejection testing: " << std::endl;
		itp = peaks.begin();
		c = 0;
		while (itp != peaks.end()) {
			Loris::SpectralPeak &pk = *itp;
			std::cerr << "Peak filtered " << c << ":" << pk.frequency() << " Hz - "
					  << pk.amplitude() << " NBD " << pk.nbd() /*<< " phase:" << (*itp).phase()*/ << std::endl;
			itp++; c++;
		}
#endif // SP_DEEP_DIAGNOSTICS
		m_builder->buildPartials(peaks, m_partialCollection, m_processedSamples + (m_winsize/2) ); // Time is middle of window
#ifdef SP_STORE_INTERNAL_DATA
		m_internalData.addRejected(m_builder->getNumRejected());
		m_internalData.setMaxAbsReassignment(m_selector->m_maxAbsReassignment);
		m_internalData.setMinAbsReassignment(m_selector->m_minAbsReassignment);
		m_internalData.setMaxReassignment(m_selector->m_maxReassignment);
		m_internalData.setMinReassignment(m_selector->m_minReassignment);
		m_internalData.setAvgReassignment(m_selector->m_avgReassignment/m_selector->m_avgReassignmentCounter);
#endif // SP_STORE_INTERNAL_DATA
#endif // !SP_INTERNAL_ANALYSIS
		totalsamps -= m_hopsize;
		m_inBufferRead += m_hopsize;
		while (m_inBufferRead > SP_IN_BUFFER_SIZE) {
			m_inBufferRead = m_inBufferRead - SP_IN_BUFFER_SIZE;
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

#ifdef SP_DIAGNOSTICS
		PartialNode *p = m_partialCollection->partialsHead;
		while ( p!= NULL  ) {
			if (p->partial->isActive()) {
				RtBreakPoint b = p->partial->getLastBreakPoint();
				std::cerr << std::setprecision(10) << p->number
						  << " " << b.totalTimeSamples() << " " << b.amplitude()
						  << " " << b.frequency() << " " << b.phase()
						  << " " << b.bw() << std::endl;
			}
			p = p->next;
		}
#endif

#endif
	}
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

double LorisAnalysis::firstInvBessel(double x)
{
	// This function has better presicion than the one in Loris. Is more needed?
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
		return 0 > ( v.timeSamples() + _frameTime );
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
LorisAnalysis::thinPeaks( Loris::Peaks & peaks, double frameTime, Loris::ReassignedSpectrum *spectrum )
{
	const double ampFloordB = m_ampFloor;

	//  fade quiet peaks out over 10 dB:
	const double fadeRangedB = 10.0;

	//	compute absolute magnitude thresholds:
	double threshold;
	double beginFade;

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
	if (it == peaks.end()) {
		return beginRejected;
	}
	double maxAmp = (*it).amplitude(), minAmp = (*it).amplitude(), ampAvg = 0;
	while ( it != peaks.end() ) {
		Loris::SpectralPeak & pk = *it;
		if (pk.amplitude() > maxAmp) {
			maxAmp = pk.amplitude();
		}
		if (pk.amplitude() < minAmp) {
			minAmp = pk.amplitude();
		}
		ampAvg += pk.amplitude();
		++it;
	} // FIXME: peaks are sorted! no need to iterate over them
	ampAvg /= peaks.size(); // ampAvg is not being used, so might as well remove

	if (m_useThreshold) {
		threshold = maxAmp * std::pow( 10., 0.05 * m_threshold);
		beginFade = maxAmp * std::pow( 10., 0.05 * (m_threshold+fadeRangedB) );
	} else {
		threshold = std::pow( 10., 0.05 * ampFloordB );
		beginFade = std::pow( 10., 0.05 * (ampFloordB+fadeRangedB) );
	}

	it = peaks.begin();

	while ( it != peaks.end() )
	{
		Loris::SpectralPeak & pk = *it;

		//	keep this peak if it is loud enough and not
		//	 too near in frequency to a louder one:
//		double lower = pk.frequency() * (1 - m_maxFreqDev);
//		double upper = pk.frequency() * (1 + m_maxFreqDev);
		// AC: Sometimes freuqnecies above Nyquist turn up... Why!!??
		// FIXME: This should not be calculated here, but earlier!!
		double nbd = calculateNBD(pk.start(), pk.end(), spectrum);
		pk.setNbd(nbd);
		if (pk.amplitude() > m_minPeakLin && pk.amplitude() > threshold
				 && nbd < m_nbdThreshold
				/*&&
				beginRejected == std::find_if( peaks.begin(), beginRejected, can_mask(lower, upper) )*/ )
		{
			//	this peak is a keeper, fade its
			//	amplitude if it is too quiet:
//			if ( pk.amplitude() < beginFade )
//			{
//				double alpha = (beginFade - pk.amplitude())/(beginFade - threshold);
//				pk.setAmplitude( pk.amplitude() * (1. - alpha) );
//			}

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

double LorisAnalysis::calculateNBD(int start, int end, Loris::ReassignedSpectrum *spectrum)
{
	double sum_k = 0, w = 0, B = 0, NBD, L;

	for (int i = start; i <= end; i++) {
		// FIXME magnitude spectrum should be precomputed as this calculation is done more times than necessary!
		double mag = spectrum->magnitude(i);
		sum_k += pow(mag,2);
	}
	for (int i = start; i <= end; i++) {
		// FIXME magnitude spectrum should be precomputed as this calculation is done more times than necessary!
		double mag = spectrum->magnitude(i);
		w += (i * pow(mag,2));
	}
	w = w/sum_k;
	for (int i = start; i <= end; i++) {
		// FIXME magnitude spectrum should be precomputed as this calculation is done more times than necessary!
		double mag = spectrum->magnitude(i);
		B += pow(i - w, 2) * pow(mag,2);
	}
	B = B/sum_k;
	L = (end - start + 1);
	NBD = sqrt(B)/ L;
	return NBD;
}

#endif
