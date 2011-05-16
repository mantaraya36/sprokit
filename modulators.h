/**
\file modulators.h
\brief Hold the random modulators and can produce different streams for usage in the OscillatorBank class.

\author Andres Cabrera
*/

#ifndef MODULATORS_H
#define MODULATORS_H

#include <vector>
#include <cassert>
#include "randomspline.h"
#include "randomstream.h"
#include "frequencybands.h"
#include "lpfilter.h"

typedef struct {
  double am;
  double pm;
//  double bw;
} MODSAMPLE;

class ModBreakPoint{
public:
  ModBreakPoint(double freq = 0.0, double am = 1.0) {
    m_frequency = freq; m_amount = am;
  }
  double frequency() {return m_frequency;}
  double amount() {return m_amount;}
private:
  double m_frequency;
  double m_amount;
};

/// \todo Should all these classes be on their own files?
class ModAmount {
public:
  ModAmount() { m_amounts.clear(); m_amounts.push_back(ModBreakPoint());}
  ModAmount(std::vector<ModBreakPoint> amounts) {
    assert(amounts.size() > 0);
    assert(amounts[0].frequency() == 0); // First breakpoint must always be at 0
    setBreakPoints(amounts);
  }

  void setBreakPoints(std::vector<ModBreakPoint> amounts) {m_amounts = amounts;}
  double getAmountAt(double frequency) {
    assert(frequency > 0 && frequency < 22010);
    std::vector<ModBreakPoint>::iterator previt;
    std::vector<ModBreakPoint>::iterator it = m_amounts.begin();
    while( it != m_amounts.end() && (*it).frequency() < frequency) {
      previt = it;
      it++;
    }
    if (it == m_amounts.end()) { // Beyond the last breakpoint, so use last
      return m_amounts.back().amount();
    }
    double amount = frequency - (*previt).frequency() /
                    ( (*it).frequency() - (*previt).frequency() );
    amount *= (*it).amount() - (*previt).amount();
    return amount;
  }

private:
  std::vector<ModBreakPoint> m_amounts;
};

class Modulators
{
public:
  /** \brief Constructor
      \param numChannels Number of output channels
      \param bands Vector containing the control band centre frequency
      \param bufferSize Processing buffer size
    */
    Modulators(int numChannels, std::vector<double> &bands, int bufferSize);
    ~Modulators();
    /** \brief Fill the modulation buffers for all channels for all the frequency bands of each channel. These buffers hold the random curves for modulation for each frequency band.
      \retval returns 0 on success
    */
    int fillModBuffer();
    /** \brief Fill preallocated C arrays with one frame of modulation data for a particular channel
      \param channel index of channel to calculate modulation for
      \param pmframe array where the phase modulation will be stored
      \param amframe array where the amp modulation will be stored
      \param frequencies array containing the frequencies for the current frame, to calculate the modulation amount from the modulator streams
      \param skip Number of samples to skip
      \retval a negative number on error, a 0 if all is well
    */
    int fillModulationFrame(int channel, double *pmframe, double *amframe,
                            double *frequencies/*, int skip = 1*/);
    void setMode(BandMode mode) {m_frequencyBands.setMode(mode);}
    /** \brief Set breakpoints describing the amount of amplitude modulation amount as a function of frequency
    */
    void setAmAmount(std::vector<ModBreakPoint> breakpoints);
    /** \brief Set breakpoints describing the amount of phase modulation amount as a function of frequency
    */
    void setPmAmount(std::vector<ModBreakPoint> breakpoints);
    /** \brief Set the channel matrix m_channelMatrix
      */
    void setChannelMatrix(std::vector<std::vector<double> > &matrix);
    /** \brief Increment read position counter. Must be called after processing all channels with thier modulators, before going into the next sample
      */
    void nextPosition();

  private:
    /** \brief Interpolate the amp and phase modulation value from two streams according to the control band frequencies and the input frequency
      \param channel channel to calculate block for
      \param frequency Input frequency
      \retval returns a MODSAMPLE structure which contains the phase modulation, the amplitude modulation and the bandwidth modulation value for the current sample
    */
    MODSAMPLE getModulation(int channel, double frequency);

    void setBands(std::vector<double> &bands) {m_frequencyBands.setBands(bands);m_numBands = bands.size();}

    /// Number of output channels
    int m_numChannels;
    /// Number of noise bands
    int m_numBands;
    int m_bufferSize;
    /// Position to read in curves buffer
    int m_position;
    /// vector containing a random jitter splines for amplitude modulation for all control bands of all channels
    std::vector<std::vector<RandomSpline > > m_amsplines;
    /// vector containing a random jitter splines for phase modulation for all control bands of all channels
    std::vector<std::vector<RandomSpline > > m_pmsplines;
//    /// vector containing random noise streams for all control bands of all channels used for bw modulation
//    std::vector<std::vector<RandomStream > > m_noiseStreams;
    /// vector containing the filter classes for all control bands of all channels used for bw modulation
    std::vector<std::vector<LPFilter *> > m_bwfilters;

    /// 2D Matrix to store coefficients to relate modulators to channels
    /// Each row of the vector corresponds to a channel and contains the amount of each modulator to add into the total channel modulation
    /// Is a unity matrix by default (except for the global modulator which is 0, the matrix is not symmetrical...)
    std::vector<std::vector<double> > m_channelMatrix;

    /// Global amount/depth of amplitude modulation (0-1)
    ModAmount m_amAmount;
    /// Global amount/depth of phase modulation (0-1)
    ModAmount m_pmAmount;
    FrequencyBands m_frequencyBands;
    /// Vector containing the phase modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_PhaseModulationBlocks;
    /// Vector containing the amp modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_AmpModulationBlocks;
    /// Vector containing the bw modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
    std::vector<std::vector<double *> > m_BwModulationBlocks;
};


#endif // MODULATORS_H
