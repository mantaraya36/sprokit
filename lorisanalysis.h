/**
\author Andres Cabrera
\todo Use a ring buffer for the tail buffer to reduce amount of buffer copying
*/

#ifndef LORISANALYSIS_H
#define LORISANALYSIS_H

#include <fftw3.h>
#include <cmath>

#define SP_MAX_BREAKPOINTS 16

typedef struct {
  double *amp;
  double *freq;
  double *phs;
  double *bw;
  int numPartials;
  int sampoffset;
} BreakPoint;

class LorisAnalysis
{
public:
    LorisAnalysis(unsigned int winsize = 2048, unsigned int hopsize = 512, unsigned int maxPartials = 1024, double alpha = 0.3);
    ~LorisAnalysis();

    void reset();

    void processFloatBuffer(float *inbuf, unsigned int nsamps);
    void processBuffer(double *inbuf, unsigned int nsamps);

    BreakPoint *m_breakPoints;
    int m_numBreakPoints;

private:
    /// Size of the FFT window
    unsigned int m_winsize;
    /// Number of samples to hop between FFT windows
    unsigned int m_hopsize;
    /// Maximum number of partials to generate
    unsigned int m_maxPartials;
    /// Buffer for processing, must accomodate old tail and new buffer
    double *m_buffer;
    /// Last samples from the input buffer which don't make a complete FFT window are copied here
    double *m_bufferTail;
    /// Window function (Kaiser)
    double *m_windowfn;

    /// Number of samples brought from previous buffer
    unsigned int m_tailSize;
    /// Pre-allocated buffer to store the complex fft analysis data
    fftw_complex* m_fftnew;
    fftw_plan m_plan;

    /// Fill m_windowfn array with Kaiser window
    void fillWindowFn(unsigned short size, double alpha);
    double zerothInvBessel(double x);
    double firstInvBessel(double x);
};

#endif // LORISANALYSIS_H
