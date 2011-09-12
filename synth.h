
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

#define SP_MAX_IN 8 // Maximum number of input channels

class Modulators;
class PartialCollection;
class Topology;

/// \todo implement mix parameter
/// \ingroup Synthesizer
class Synth
{
  public:  /** \brief Constructor
    \param numOutChnls number of channels of output file
      \param numOscillators number of oscillators in the resynthesis bank
    \param bufferSize internal processing block size
  */
    Synth(int numOutChnls, int numOscillators = 1024, int bufferSize = 1024,
          double sampleRate = 44100);
    ~Synth();
    /** \brief Set properties of synthesizer
      This method is called internally by the constructor
      \param numChnls number of channels of output file
      \param numOscillators number of oscillators in the resynthesis bank
      \param bufferSize internal processing block size
    */
    void setProperties(int numoutChnls, int numOscillators, int bufferSize,
                       double sampleRate);
    /** \brief Sets the speaker topology
      \param topology Speaker topology
      */
    void defineTopology(Topology topology);

    /** \brief Set Am modulation amount percentage for all channels (global depth)
      */
    void setAmModulationDepth(double amDepth);

    /** \brief Set Pm modulation amount percentage for all channels (global depth)
      */
    void setPmModulationDepth(double pmDepth);
    /** \brief Set dry-wet mix factor
      */
    void setMix(double mix);
	/** \brief Set maximum jump between modulator breakpoints
      */
	void setMaxJump(double max);
	/** \brief Set maximum jump between modulator breakpoints
	  */
	void setMinJump(double min);
	/** \brief Set random breakpoint frequecy
	  */
	void setRandomFrequency(double freq);
	/** \brief Set gain factor (1 = no change)
	  */
    void setGain(double gain);

protected:
    /** \brief Fill partial data from a buffer of samples
      This pure virtual method is reimplemented in child classes and will fill
      the partial list in m_partialCollection
      \retval int Returns a negative error code on failure, a positive number to indicate the end of processing and a zero otherwise
      */
    virtual int processInputBuffer() = 0;

    /** \brief Fills output buffers with oscillator output
      The pointer to the buffer array and the buffers must be correctly pre-allocated.
      \param outBufs Pointer to the array of output buffers to be filled.
      */
    int fillOutputBuffers(double **outBufs);
    /** \brief Fills output buffer with oscillator output as interleaved samples
      The pointer to the buffer must be correctly pre-allocated.
      \param outBuf Pointer to the output buffer to be filled.
      */
    int fillOutputBufferInterleaved(double *outBuf);

    int m_numOutChnls;
    int m_numOscillators;
    int m_bufferSize;
    double m_sampleRate;
    /// Number of samples that have been processed. Calculated at the end of each buffer.
    unsigned long m_elapsedSamples;

    PartialCollection *m_partialCollection;
    /// Buffer containing the input samples. It should be filled by the virtual function processInputBuffer(). de-interleaved data.
    double **m_chanbufs;
    int m_numPartialBreakpoints;

private:
    /// Depth of phase modulation
    double m_pmDepth;
    /// Depth of amplitude modulation
    double m_amDepth;
    /// Dry-wet mix factor
    double m_mix;
    /// Output gain factor
    double m_gain;

    /// Number of control bands in the frequency spectrum (presumable Barks scale or similar)
    int m_numControlBands;
    /// An array to be passed to oscillators for oscillation waveform. contains guard point for interpolation
    double *m_table;
    int m_maxPartials;

    Modulators *m_modulators;
    Topology *m_topology;
};

#endif // SYNTH_H
