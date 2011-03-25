/**
\file modulators.h
\brief Hold the random modulators and can produce different streams for usage in the OscillatorBank class.

\author Andres Cabrera
*/

#ifndef MODULATORS_H
#define MODULATORS_H

#include <vector>
#include "randomspline.h"
#include "randomstream.h"
#include "frequencybands.h"
#include "lpfilter.h"

typedef struct {
  double am;
  double pm;
  double bw;
} MODSAMPLE;

class Modulators
{
public:
  /** \brief Constructor
      \param numChannels Number of output channels
      \param numBands Number of control bands per output channel
      \param bufferSize Processing buffer size
    */
    Modulators(int numChannels, int numBands, int bufferSize);
    ~Modulators();
    /** \brief Fill preallocated C arrays with one frame of modulation for a certain channel
      \param channel index of channel to calculate modulation for
      \param pmframe array where the phase modulation will be stored
      \param amframe array where the amp modulation will be stored
      \param bwframe array where the bw modulation will be stored
      \param frequencies array containing the frequencies for the current frame, to calculate the modulation amount from the modulator streams
      \param skip Number of samples to skip
      \retval a negative number on error, a 0 if all is well
    */
    int fillModulationFrame(int channel, double *pmframe, double *amframe,
                            double *bwframe, double *frequencies, int skip = 1);
    void setBands(std::vector<double> &bands) {m_frequencyBands.setBands(bands);}
    void setMode(BandMode mode) {m_frequencyBands.setMode(mode);}

  private:
    /** \brief Interpolate the amp and phase modulation value from two streams according to the control band frequencies and the input frequency
      \param channel channel to calculate block for
      \param frequency Input frequency
      \retval returns a MODSAMPLE structure which contains the phase modulation, the amplitude modulation and the bandwidth modulation value for the current sample
    */
    MODSAMPLE getModulation(int channel, double frequency);
    /** \brief Fill the modulation buffers for a particular channel, according to the frequency vector containing the partial frequencies
      \param channel channel to calculate block for
      \param frequencies Input frequencies
      \retval returns 0 on success
    */
    int fillBuffer(int channel, double *frequencies);

    /** \brief Determine the amount of modulation (0-1) for a particular speaker and frequency combination
      \param channel channel to calculate modulation for
      \param frequency Input frequency
      \retval the modulation value
    */
    double calculateMod(int channel, double frequency);

    /// Number of output channels
    int m_numChannels;
    /// Number of noise bands
    int m_numBands;
    int m_bufferSize;
    /// Counter to keep track when a new buffer should be processed
    int m_counter;
    /// vector containing a random jitter splines for amplitude modulation for all control bands of all channels
    std::vector<std::vector<RandomSpline > > m_amsplines;
    /// vector containing a random jitter splines for phase modulation for all control bands of all channels
    std::vector<std::vector<RandomSpline > > m_pmsplines;
    /// vector containing random noise streams for all control bands of all channels used for bw modulation
    std::vector<std::vector<RandomStream > > m_noiseStreams;
    /// vector containing the filter classes for all control bands of all channels used for bw modulation
    std::vector<std::vector<LPFilter *> > m_bwfilters;

    FrequencyBands m_frequencyBands;
    /// Vector containing the phase modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_PhaseModulationBlocks;
    /// Vector containing the amp modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_AmpModulationBlocks;
    /// Vector containing the bw modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_BwModulationBlocks;
};


#endif // MODULATORS_H
