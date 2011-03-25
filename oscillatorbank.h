
/**
\file oscillatorbank.h
\brief Oscillator Bank

Oscillator Bank

\author Andres Cabrera
\todo freq,amp and bw buffers should not be passed on every call to run, but pointers to them should be set before starting rendering.
*/

#ifndef OSCILLATORBANK_H
#define OSCILLATORBANK_H

#include <vector>
#include <cassert>
#include "oscillator.h"
#include "modulators.h"
#include "lorisanalysis.h"

class Speaker;

class OscillatorBank
{
  public:
    /** \brief Constructor
    * \param numOscillators Number of oscillators in oscillator bank.
    * \param modulators Pointer to the Modulators object shared with all oscillator banks.
    * \param bufferSize Processing buffer size
    * \param speaker Pointer to the speaker which is fed from the output of the oscillator.
    * \param numControlBands Number of control bands for setting amount of PM and AM
    */
    OscillatorBank(int numOscillators, Modulators *modulators,
                   int bufferSize,
                   Speaker *speaker, int numControlBands = 24);
    ~OscillatorBank();

    /** \brief Set the Cross-correlation parameters for the oscillator bank (all in range 0-1)
    * \param globalLowCC The target CC for low frequencies
    * \param neighborLowCC
    * \param globalHighCC
    * \param neighborHighCC
    */
    void setParameters(double &globalAmCC,
                       double &neighborAmCC,
                       double &globalPmCC,
                       double &neighborPmCC) {
      m_globalAmCc = globalAmCC;
      m_neighborAmCc = neighborAmCC;
      m_globalPmCc = globalPmCC;
      m_neighborPmCc = neighborPmCC;
    }

    /** \brief Set the amount of Phase Modulation for each frequency band for a particular channel
      \param channel Channel to set PM amount for
    * \param bandPhaseModulation Vector containing the amount fo phase modulation
    */
    void setPMAmount(int channel, std::vector<double> &bandPhaseModulation) {
      assert(channel >= 0 && channel < (int) m_pmAmount.size() &&
             bandPhaseModulation.size() == m_pmAmount[channel].size());
      m_pmAmount[channel] = bandPhaseModulation;
    }

    /** \brief Set the amount of Amplitude Modulation for each frequency band for a particular channel
      \param channel Channel to set AM amount for
    * \param bandAmpModulation Vector containing the amount fo phase modulation
    */
    void setAMAmount(int channel, std::vector<double> &bandAmpModulation) {
      assert(channel >= 0 && channel < (int) m_amAmount.size() &&
             bandAmpModulation.size() == m_amAmount.size());
      m_amAmount[channel] = bandAmpModulation;
    }

    /** \brief Calculate next sample for oscillator bank

      The length of the input vectors is not checked and they must be equal to the number of oscillators for the oscillator bank.
      Frequency is not checked for aliasing. Frequency should not go above Nyquist
      Bandwidth is not checked and it should be clamped at one at the source.
      When a frequency value is 0, no output is generated or calculated. When it is -1 it is assumed to be the last partial and the function exits.
    * \param freqs vector containing the oscillator bank frequencies
    * \param amps vector containing the oscillator bank amplitudes
    * \param bws vector containing the oscillator bank bandwidths
    * \return output sample
    */
    double next(double *freqs, double *amps, double *bws);

//    int fillBuffer(int channel, double *buffer, int nsamps, BreakPoint *breakPoints);

  private:
    /** @name Parameters
     *  Algorithm parameters
     */
    //@{
    /// Global Cross-correlation control for amplitude modulation. Controls CC between all speakers.
    double m_globalAmCc;
    /// Global Cross-correlation control for frequency modulation. Controls CC between all speakers.
    double m_globalPmCc;
    double m_globalNoiseCc;
    /// Neighbor Cross-correlation control for amplitude modulation. Controls CC between neighbors.
    double m_neighborAmCc;
    /// Neighbor Cross-correlation control for frequency modulation. Controls CC between neighbors.
    double m_neighborPmCc;
    double m_neighborNoiseCc;
    /// Vectors containing the amount of phase modulation per frequency band for each oscillator/speaker
    std::vector<std::vector<double> > m_pmAmount;
    /// Vectors containing the amount of amplitude modulation per frequency band for each oscillator/speaker
    std::vector<std::vector<double> > m_amAmount;
    //@}
    /** @name Internal
     *  Variables for internal calculations
     */
    //@{
    /// Buffer size
    int m_bufferSize;
    /// vector containing oscillators
    std::vector<Oscillator> m_bank;
    /// pointer to the Modulator object shared with all the other oscillator banks
    Modulators *m_modulators;
    Speaker *m_speaker;
    /// An array to be passed to oscillators for oscillation waveform. contains guard point for interpolation
    double *m_table;

    /// Preallocated array to hold one frame of Phase modulation (for all oscilators in bank)
    double *m_pmframe;
    /// Preallocated array to hold one frame of Phase modulation (for all oscilators in bank)
    double *m_amframe;
    /// Preallocated array to hold one frame of Bw modulation (for all oscilators in bank)
    double *m_bwframe;
    //@}

};


#endif // OSCILLATORBANK_H
