/**
\author Andres Cabrera
*/

#include "lorisanalysis.h"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits.h> // for UINT_MAX value

LorisAnalysis::LorisAnalysis(unsigned int winsize, unsigned int hopsize, unsigned int maxPartials, double alpha)
{
  m_winsize = winsize;
  m_hopsize = hopsize;
  m_maxPartials = maxPartials;
  m_tailSize = 0;
  m_buffer = (double *) calloc (m_winsize * 2, sizeof(double));
  m_bufferTail = (double *) calloc (m_winsize, sizeof(double));
  m_amps = (double **) calloc (m_maxPartials, sizeof(double *));
  m_freqs = (double **) calloc (m_maxPartials, sizeof(double *));
  m_phs = (double **) calloc (m_maxPartials, sizeof(double *));
  m_bws = (double **) calloc (m_maxPartials, sizeof(double *));
  for (unsigned int i = 0; i < m_maxPartials; i++ ) {
    m_amps[i] = (double *) calloc (m_winsize, sizeof(double));
    m_freqs[i] = (double *) calloc (m_winsize, sizeof(double));
    m_phs[i] = (double *) calloc (m_winsize, sizeof(double));
    m_bws[i] = (double *) calloc (m_winsize, sizeof(double));
  }
  m_fftold = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * m_winsize);
  m_fftnew = (fftw_complex*) fftw_malloc(sizeof(fftw_complex) * m_winsize);
  m_windowfn =  (double *) calloc (m_winsize, sizeof(double));
  m_ampDelta =  (double *) calloc (m_maxPartials, sizeof(double));
  m_freqDelta =  (double *) calloc (m_maxPartials, sizeof(double));
  m_phsDelta =  (double *) calloc (m_maxPartials, sizeof(double));
  m_bwDelta =  (double *) calloc (m_maxPartials, sizeof(double));
  fillWindowFn(winsize, alpha);
}

LorisAnalysis::~LorisAnalysis()
{
  free(m_buffer);
  free(m_bufferTail);
  for (unsigned int i = 0; i < m_maxPartials; i++ ) {
    free(m_amps[i]);
    free(m_freqs[i]);
    free(m_phs[i]);
    free(m_bws[i]);
  }
  free(m_amps);
  free(m_freqs);
  free(m_phs);
  free(m_bws);
  free(m_fftold);
  free(m_fftnew);
  free(m_windowfn);
  free(m_ampDelta);
  free(m_freqDelta);
  free(m_phsDelta);
  free(m_bwDelta);
}

void LorisAnalysis::reset()
{
  m_tailSize = 0;
  for (unsigned int i = 0; i < m_maxPartials; i++ ) {
    m_freqs[i][0] = -1;  // Turn off all partials
  }
}

void LorisAnalysis::processBuffer(float *inbuf, unsigned int nsamps)
{
  assert(nsamps < UINT_MAX);
  double *buf, *winfn;
  float *bufin;
  double *buft = m_bufferTail;
  double *ampDelta, *freqDelta, *phsDelta, *bwDelta;
  double *amps, *freqs, *phs, *bws;
  double newamp, newfreq, newphs, newbw;
  unsigned int tailsz;
  unsigned int totalsamps;
  totalsamps = nsamps + m_tailSize;
  if (totalsamps < m_winsize) { /* no new analysis, so continue filling paths */
    for (unsigned int i = 0 ; i < m_maxPartials ; i++ ) {
      amps = m_amps[i]; freqs = m_freqs[i]; phs = m_phs[i]; bws = m_bws[i];
      ampDelta = m_ampDelta; freqDelta = m_freqDelta;
      phsDelta = m_phsDelta; bwDelta = m_bwDelta;
      amps[0] = amps[m_maxPartials];
      freqs[0] = freqs[m_maxPartials];
      phs[0] = phs[m_maxPartials];
      bws[0] = bws[m_maxPartials];
      for (unsigned int j = 1; j < nsamps; j++) {
        newamp = *amps++ + *ampDelta++;
        *amps = newamp;
        newfreq = *freqs++ + *freqDelta++;
        *freqs = newfreq;
        newphs = *phs++ + *phsDelta++;
        *phs = newphs;
        newbw = *bws++ + *bwDelta++;
        *bws = newbw;
      }
    }
  }
  while (totalsamps >= m_winsize) {
//    std::cerr << "LorisAnalysis::processBuffer "  << nsamps <<"--"<< m_tailSize << std::endl;

    buf = m_buffer;
    winfn = m_windowfn;
    tailsz = m_tailSize;
    while (tailsz-- > 0) {
      *buf++ = *buft++ * *winfn++;
    }
    bufin = inbuf;
    for (unsigned int i = 0; i < m_winsize - m_tailSize; i++) { /* copy new buffer while transforming to double */
      *buf++ = (double) (*bufin++ * *winfn++);
    }
    /* fftwf_  could be used to avoid the conversion to doubles. */
    memcpy(m_fftold, m_fftnew, sizeof(fftw_complex)*m_winsize / 2);
//    fftw_plan p = fftw_plan_dft_r2c_1d(m_winsize,  buf, m_fftnew, FFTW_ESTIMATE);
//    fftw_execute(p);
//    fftw_destroy_plan(p);
    for (unsigned int i = 0 ; i < m_maxPartials ; i++ ) {
      double oldreal, oldimag, newreal, newimag;
      double oldamp, newamp, oldphs, newphs;
      amps = m_amps[i]; freqs = m_freqs[i]; phs = m_phs[i]; bws = m_bws[i];
      ampDelta = m_ampDelta; freqDelta = m_freqDelta;
      phsDelta = m_phsDelta; bwDelta = m_bwDelta;
      oldreal = m_fftold[i][0];
      oldimag = m_fftold[i][1];
      newreal = m_fftnew[i][0];
      newimag = m_fftnew[i][1];
      oldamp = sqrt(oldreal * oldreal + oldimag * oldimag);
      oldphs = atan2(oldreal, oldimag);
      newamp = sqrt(newreal * newreal + newimag * newimag);
      newphs = atan2(newreal, newimag);
      amps[0] = oldamp;
      freqs[0] = 22050.0 / i;
      phs[0] = oldphs;
      bws[0] = 0;
      ampDelta[i] = (newamp - oldamp) / m_hopsize;
      freqDelta[i] = 0;
      phsDelta[i] = (newphs - oldphs) / m_hopsize;
      bwDelta[i] = 0;
      for (unsigned int j = 1; j < nsamps; j++) {
        newamp = *amps + *ampDelta++;
        *++amps = newamp;
        newfreq = *freqs + *freqDelta++;
        *++freqs = newfreq;
        newphs = *phs + *phsDelta++;
        *++phs = newphs;
        newbw = *bws + *bwDelta++;
        *++bws = newbw;
      }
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

double *LorisAnalysis::getAmpTrajectory(unsigned int partial)
{
  assert(partial < m_maxPartials);
  return m_amps[partial];
}

double *LorisAnalysis::getFreqTrajectory(unsigned int partial)
{
  assert(partial < m_maxPartials);
  return m_freqs[partial];
}

double *LorisAnalysis::getPhsTrajectory(unsigned int partial)
{
  assert(partial < m_maxPartials);
  return m_phs[partial];
}

double *LorisAnalysis::getBwTrajectory(unsigned int partial)
{
  assert(partial < m_maxPartials);
  return m_bws[partial];
}

void LorisAnalysis::fillWindowFn(unsigned short size, double alpha)
{
  double *fn = m_windowfn;
  double factor;
  const unsigned int M = size - 1;
  double beta = M_PI * alpha;
  double invdenom = 1.0 / zerothInvBessel(beta);
  for (int i = 0; i < size; i++) {
    factor = ((2.0 * i) / M) - 1;
    *fn++ = zerothInvBessel(beta * sqrt(1 - factor)) * invdenom ;
  }
}

double LorisAnalysis::zerothInvBessel(double x)
{
  double I0 = 0.0;
  const double eps = 0.000001;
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
  const double eps = 0.000001;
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
