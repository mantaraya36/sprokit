/**
\author Andres Cabrera
*/

#ifndef LORISANALYSIS_H
#define LORISANALYSIS_H

#include <complex.h> // This makes fftw3 output use the native double-precision complex type which supports direct arithmetic
#include <fftw3.h>
#include <cmath>

class LorisAnalysis
{
public:
    LorisAnalysis(unsigned int winsize = 2048, unsigned int hopsize = 512, unsigned int maxPartials = 1024, double alpha = M_PI);
    ~LorisAnalysis();

    void reset();
    /// Assumes al input is from a soundcard which produces float values
    void processBuffer(float *inbuf, unsigned int nsamps);

    double *getAmpTrajectory(unsigned int partial);
    double *getFreqTrajectory(unsigned int partial);
    double *getPhsTrajectory(unsigned int partial);
    double *getBwTrajectory(unsigned int partial);

private:
    unsigned int m_winsize;
    unsigned int m_maxPartials;
    unsigned int m_hopsize;
    /// Buffer for processing, must accomodate old tail and new buffer
    double *m_buffer;
    /// Last samples from the input buffer which don't make a complete FFT window are copied here
    double *m_bufferTail;
    /// Window function (Kaiser)
    double *m_windowfn;
    /// Amplitude trajectory for all partials
    double **m_amps;
    /// Amplitude delta for all partials
    double *m_ampDelta;
    /// Frequency trajectory for all partials. If first element for a track is 0 it indicates track is off for the whole buffer, if -1 it indicates there are no more tracks in the current frame
    double **m_freqs;
    /// Frequency delta for all partials
    double *m_freqDelta;
    /// Phase trajectory for all partials
    double **m_phs;
    /// Phase delta for all partials
    double *m_phsDelta;
    /// Bandwidth trajectory for all partials
    double **m_bws;
    /// Bw delta for all partials
    double *m_bwDelta;
    /// Number of samples brought from previous buffer
    unsigned int m_tailSize;
    fftw_complex* m_fftold;
    fftw_complex* m_fftnew;

    void fillWindowFn(unsigned short size, double alpha);
    double zerothInvBessel(double x);
    double firstInvBessel(double x);
};

#endif // LORISANALYSIS_H
