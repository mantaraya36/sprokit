
/**
\file synth.h
\brief Additive Synthesis Base class

\author Andres Cabrera
\todo Parallellize rendering to increase efficiency (maybe using OpenMP)
\todo What about using phase occasionally, e.g. to set it when a track starts?
\todo Allow more than 1 input channel
*/

#ifndef SYNTH_H
#define SYNTH_H

#include <vector>

class OscillatorBank;
class Modulators;
class Topology;

/// \ingroup Synthesizer
class Synth
{
  public:  /** \brief Constructor
    \param numOutChnls number of channels of output file
      \param numOscillators number of oscillators in the resynthesis bank
    \param bufferSize internal processing block size
  */
    Synth(int numOutChnls, int numOscillators = 1024, int bufferSize = 1024);
    ~Synth();
    /** \brief Set properties of synthesizer
      This method is called internally by the constructor
      \param numChnls number of channels of output file
      \param numOscillators number of oscillators in the resynthesis bank
      \param bufferSize internal processing block size
    */
    void setProperties(int numoutChnls, int numOscillators, int bufferSize);
    /** \brief Sets the sepaker topology
      \param topology Speaker topology
      */
    void defineTopology(Topology topology);
    /** \brief Fills output buffer with oscillator output
      The pointer to the buffer must be correctly pre-allocated.
      \param outBufs Pointer to the output buffer to be filled.
      */
    int fillOutputBuffer(double *outBufs);
    /** \brief Fills output buffer with oscillator output as interleaved samples
      The pointer to the buffer must be correctly pre-allocated.
      \param outBufs Pointer to the output buffer to be filled.
      */
    int fillOutputBufferInterleaved(double *outBufs);

    /** \brief Set Am modulation amount percentage for all channels (global depth)
      */
    void setAmModulationDepth(double amDepth);

    /** \brief Set Pm modulation amount percentage for all channels (global depth)
      */
    void setPmModulationDepth(double pmDepth);

protected:
  /** \brief Get the frequency, amplitude and bandwidth vectors for a single sample frame.
    This pure virtual method is reimplemented in child classes and will fill the internal buffers
    with the frequency, amplitude and bandiwidht values from the analysis.
    This data can come from SDIF files or from realtime analysis of incoming audio.
    \param channel Index of the channel to fill the buffer for.
    \retval int Returns a negative error code on failure, a positive number to indicate the end of processing and a zero otherwise
  */
    virtual int fillPathsFrame(int channel) = 0;

    unsigned int m_numOutChnls;
    unsigned int m_numOscillators;
    unsigned int m_bufferSize;
    /// Number of samples that have been processed. Calculated at the end of each buffer.
    unsigned long m_elapsedSamples;

    /// Amplitude buffer for a single frame for all channels
    double *m_amps;
    /// Frequency buffer for a single frame for all channels. When frequency is negative, this means there are no more active oscillators
    double *m_freqs;
    /// Phase buffer for a single frame for all channels
    double *m_phs;
    /// Bandwidth buffer for a single frame for all channels
    double *m_bws;
    /// Number of partials in current frame
    int m_numPartials;

    /// Oscillator bank pointer
    std::vector<OscillatorBank *> m_oscBanks;

private:
    /// Depth of phase modulation
    double m_pmDepth;
    /// Depth of amplitude modulation
    double m_amDepth;
    /// Number of control bands in the frequency spectrum (presumable Barks scale or similar)
    int m_numControlBands;

    Modulators *m_modulators;
    Topology *m_topology;
};

#endif // SYNTH_H
