
/**
\file synth.h
\brief Additive Synthesis Base class

\author Andres Cabrera
\todo Parallellize rendering to increase efficiency (maybe using OpenMP)
\todo Allow more than 1 input channel
*/

#ifndef SYNTH_H
#define SYNTH_H

#include <vector>
#include "reader.h"
#include "writer.h"

class Modulators;
class PartialCollection;
class Topology;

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
	/** \brief Process one buffer of data */
	virtual int processBuffer() = 0;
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
	double m_sampleRate;

	int m_numPartialBreakpoints;

protected:
	/// Class which will read breakpoint data
	Reader *m_reader;
	Writer *m_writer;
	int m_bufferSize;
private:
	/// Number of samples that have been read.
	unsigned long m_elapsedSamples;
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
