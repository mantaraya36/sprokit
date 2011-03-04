/**
\author Andres Cabrera
*/

#include "lorisanalysis.h"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits.h> // for UINT_MAX value

// From http://music.columbia.edu/cmc/music-dsp/musicdspFAQ.html#denormals
#define IS_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) == 0)
#define IS_ALMOST_DENORMAL(f) (fabs(f) < 3.e-34)
//#define IS_ALMOST_DENORMAL(f) (((*(unsigned int *)&(f))&0x7f800000) < 0x08000000)

LorisAnalysis::LorisAnalysis(unsigned int winsize, unsigned int hopsize, unsigned int maxPartials, double alpha)
{
  m_winsize = winsize;
  m_hopsize = hopsize;
  m_maxPartials = maxPartials;
  m_tailSize = 0;
  m_buffer = (double *) calloc (m_winsize * 2, sizeof(double));
  m_bufferTail = (double *) calloc (m_winsize, sizeof(double));
  m_fftnew = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * m_winsize);
  m_windowfn =  (double *) calloc (m_winsize, sizeof(double));
  fillWindowFn(m_winsize, alpha);
  m_breakPoints = (BreakPoint *) calloc(SP_MAX_BREAKPOINTS, sizeof(BreakPoint));
  for (unsigned int i = 0 ; i < SP_MAX_BREAKPOINTS ; i++ ) {
    m_breakPoints[i].amp = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].freq = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].phs = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].bw = (double *) calloc (m_maxPartials, sizeof(double));
    m_breakPoints[i].numPartials = 0;
  }
  m_numBreakPoints = 0;
  m_plan = fftw_plan_dft_r2c_1d(m_winsize,  m_buffer, m_fftnew, FFTW_ESTIMATE);
//  fftw_print_plan(m_plan);
}

LorisAnalysis::~LorisAnalysis()
{
  free(m_buffer);
  free(m_bufferTail);
  free(m_fftnew);
  free(m_windowfn);
  for (unsigned int i = 0 ; i < SP_MAX_BREAKPOINTS ; i++ ) {
    free(m_breakPoints[i].amp);
    free(m_breakPoints[i].freq);
    free(m_breakPoints[i].phs);
    free(m_breakPoints[i].bw);
  }
  free(m_breakPoints);
  fftw_destroy_plan(m_plan);
}

void LorisAnalysis::reset()
{
  m_tailSize = 0;
  m_numBreakPoints = 0;
}

void LorisAnalysis::processFloatBuffer(float *inbuf, unsigned int nsamps)
{
  assert(nsamps < UINT_MAX);
  float *bufin = inbuf;
  double *buft = m_bufferTail;
  unsigned int tailsz;
  unsigned int totalsamps;
  totalsamps = nsamps + m_tailSize;
  while (totalsamps >= m_winsize) {
    double *buf, *winfn;
    buf = m_buffer;
    winfn = m_windowfn;
    tailsz = m_tailSize;
    while (tailsz-- > 0) {
      *buf++ = (*buft++) * (*winfn++);
    }
    for (unsigned int i = 0; i < m_winsize - m_tailSize; i++) { /* copy new buffer while transforming to double */
//      std::cerr << "LorisAnalysis::processBuffer "  << nsamps <<"--"<< m_tailSize << "...---" << *buf <<  std::endl;
      *buf++ = (double) (*bufin++ * *winfn++);
    }
    /* fftwf_  could be used to avoid the conversion to doubles, but this seems fast enough anyway and you get double precision */
    fftw_execute(m_plan);
    if (m_numBreakPoints < SP_MAX_BREAKPOINTS) {
      for (unsigned int i = 0 ; i < m_maxPartials ; i++ ) {
        double newreal, newimag;
        newreal = m_fftnew[i][0];
        newimag = m_fftnew[i][1];
        m_breakPoints[m_numBreakPoints].amp[i] = sqrt(newreal * newreal + newimag * newimag) / m_winsize;
        m_breakPoints[m_numBreakPoints].freq[i] = ( i  != 0 ? 44100 * i / m_winsize : 0 );
        m_breakPoints[m_numBreakPoints].phs[i] = atan2(newreal, newimag);
        m_breakPoints[m_numBreakPoints].bw[i] = 0;
//        std::cerr << m_breakPoints[m_numBreakPoints].amp[i] << "-- "  << m_breakPoints[m_numBreakPoints].phs[i] << std::endl;
      }
      m_breakPoints[m_numBreakPoints].numPartials = m_maxPartials;
      m_numBreakPoints++;
    }
    else {
      std::cerr << "LorisAnalysis::processBuffer SP_MAX_BREAKPOINTS exceeded" << std::endl;
    }
    totalsamps -= m_hopsize;
    m_tailSize -= m_hopsize;
    inbuf += m_hopsize;
  }
  double *tail = m_bufferTail;
  m_tailSize = totalsamps;
  while (totalsamps-- > 0) { /* copy remaining samples to tail buffer */
    *tail++ = (double) *inbuf++;
  }
}

/// \todo Fix setting of breakpoint offset
void LorisAnalysis::processBuffer(double *inbuf, unsigned int nsamps)
{
  assert(nsamps < UINT_MAX);
  double *buf, *winfn;
  double *bufin = inbuf;
  double *buft = m_bufferTail;
  unsigned int tailsz;
  unsigned int totalsamps;
  totalsamps = nsamps + m_tailSize;
  while (totalsamps >= m_winsize) {

    buf = m_buffer;
    winfn = m_windowfn;
    tailsz = m_tailSize;
    while (tailsz-- > 0) {
      *buf++ = (*buft++) * (*winfn++);
    }
    for (unsigned int i = 0; i < m_winsize - m_tailSize; i++) { /* copy new buffer while transforming to double */
//      std::cerr << "LorisAnalysis::processBuffer "  << nsamps <<"--"<< m_tailSize << "...---" << *buf <<  std::endl;
      *buf++ = (*bufin++ * *winfn++);
    }
    /* fftwf_  could be used to avoid the conversion to doubles, but this seems fast enough anyway and you get double precision */
    fftw_execute(m_plan);
    if (m_numBreakPoints < SP_MAX_BREAKPOINTS) {
      for (unsigned int i = 0 ; i < m_maxPartials ; i++ ) {
        double newreal, newimag;
        newreal = m_fftnew[i][0];
        newimag = m_fftnew[i][1];
        std::cerr << i << ":" << m_buffer[i] << "..--.." << newreal << "," << newimag << std::endl;
        m_breakPoints[m_numBreakPoints].amp[i] = sqrt(newreal * newreal + newimag * newimag);
        m_breakPoints[m_numBreakPoints].freq[i] = ( i  != 0 ? 44100 * i / m_winsize : 0 );
        m_breakPoints[m_numBreakPoints].phs[i] = atan2(newreal, newimag);
        m_breakPoints[m_numBreakPoints].bw[i] = 0;
//        std::cerr << m_breakPoints[m_numBreakPoints].amp[i] << "-- "  << m_breakPoints[m_numBreakPoints].phs[i] << std::endl;
      }
      m_breakPoints[m_numBreakPoints].sampoffset = 0;   // Fix
      m_breakPoints[m_numBreakPoints].numPartials = m_maxPartials;
      m_numBreakPoints++;
    }
    else {
      std::cerr << "LorisAnalysis::processBuffer SP_MAX_BREAKPOINTS exceeded" << std::endl;
    }
    totalsamps -= m_hopsize;
    m_tailSize -= m_hopsize;
    inbuf += m_hopsize;
  }
  double *tail = m_bufferTail;
  m_tailSize = totalsamps;
  while (totalsamps-- > 0) { /* copy remaining samples to tail buffer */
    *tail++ = (double) *inbuf++;
  }
}

/// \todo Check a minor discrepancy in the window values against numpy
void LorisAnalysis::fillWindowFn(unsigned short size, double alpha)
{
  double *fn = m_windowfn;
  double factor;
  const unsigned int M = size - 1;
  double beta = M_PI * alpha;
  double invdenom = 1.0 / zerothInvBessel(beta);
  double kvalue;
  for (int i = 0; i < size; i++) {
    factor = ((2.0 * i) / M) - 1.0;
    kvalue = zerothInvBessel(beta * sqrt(1 - factor*factor)) * invdenom ;
    *fn++ = kvalue;
  }
}

double LorisAnalysis::zerothInvBessel(double x)
{
  double I0 = 0.0;
  const double eps = 0.000000001;
  double term = 1.0;
  double m = 0.0;

  //  accumulate terms as long as they are significant
  while(term  > eps * I0)
  {
      I0 += term;
      //  update the term
      ++m;
      term *= (x*x) / (4*m*m);
  }
  return I0;
}

double LorisAnalysis::firstInvBessel(double x)
{
  double I1 = 0.0;
  const double eps = 0.000000001;
  double term = .5*x;
  double m = 0.0;

  //  accumulate terms as long as they are significant
  while(term  > eps * I1)
  {
      I1 += term;

      //  update the term
      ++m;
      term *= (x*x) / (4*m*(m+1));
  }
  return I1;
}
