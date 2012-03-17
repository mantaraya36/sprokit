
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
#include "rtpartial.h"
#include "topology.h"
#include "lorisanalysis.h"
#include <QList>

class Modulators;

typedef struct {
	double frequency;
	double modulation;
} ModBreakpoint;

/// \ingroup Synthesizer
class Synth
{
public:
	/** \brief Constructor
 \param numOutChnls number of channels of output file
   \param numOscillators number of oscillators in the resynthesis bank
   \param sampleRate sampling rate
  */
	Synth(int numOutChnls, int numOscillators = 1024,
		  double sampleRate = 44100, int numPartialBreakpoints = 32);
	~Synth();
	std::string error() {return m_error;}
	/** \brief Sets the speaker topology
	  \param topology Speaker topology
	  */
	void defineTopology(Topology topology);

	typedef enum {
		/* analysis parameters first */
		SP_PARAM_RESOLUTION,
		SP_PARAM_HOP,
		SP_PARAM_SIDELOBES,
		SP_PARAM_RESOLUTION2,
		SP_PARAM_HOP2,
		SP_PARAM_SIDELOBES2,
		SP_PARAM_SYNTH_BW,
		SP_PARAM_BW,
		SP_PARAM_ATT_TIME,
		SP_PARAM_REL_TIME,
		SP_PARAM_ADAPTIVE_THRESHOLD,  /* Threshold under maximum peak */
		SP_PARAM_USE_THRESHOLD,
		SP_PARAM_TH_ADJUST,
		SP_PARAM_MIN_PEAK,
		SP_PARAM_USE_TRANSIENTS,
		SP_PARAM_TRANS_THOLD, /* Transients threshold */
		SP_PARAM_DRIFT_FACTOR,
		SP_PARAM_MAX_AMP_CHANGE,
		SP_PARAM_VECTOR_DISTANCE,
		SP_PARAM_TRACK_BIAS,

		/* now resynth parameters */
		SP_PARAM_AMDEPTH,
		SP_PARAM_FMDEPTH,
		SP_PARAM_MIX,
		SP_PARAM_MAXJUMP,
		SP_PARAM_RANDOMFREQ,
		SP_PARAM_RANDOFFSET,
		SP_PARAM_GAIN,
		SP_PARAM_END
	} ParameterType;

	/** \brief Set Synth parameter
	  */
	void setParameter(ParameterType pt, double value);

	/** \brief Set breakpoint list which determines the amount of amplitude modulation
with respect to frequency. The breakpoints must be monotonic in their frequency component and
their first frequency value must be 0.
	  */
	void setAmModBreakpoints(QList<ModBreakpoint> amBreakpoints);

	/** \brief Set breakpoint list which determines the amount of frequency modulation
with respect to frequency. The breakpoints must be monotonic in their frequency component and
their first frequency value must be 0.
	  */
	void setFmModBreakpoints(QList<ModBreakpoint> fmBreakpoints);

	/** \brief This is the function that should be called to process
a buffer of samples
*/
	int processBuffer();
	int processBufferInterleaved();

#ifdef SP_STORE_INTERNAL_DATA
	InternalData &getAnalysisData() {return m_loris->m_internalData;}
#endif

protected:
	/** \brief Fill array with one buffer of audio samples. The input should be stored in the internal input buffers
   \return the number of audio samples in buffer
   \todo allow multiple input channels */
	virtual int getBuffer() = 0;

	/** \brief Write buffer of audio samples to output
   \param samples number of samples to copy
   \return the number of audio samples in buffer */
	virtual void putBuffers(int samples) = 0;

	/** \brief Write buffer of audio samples to output
   \param samples number of samples to copy
   \return the number of audio samples in buffer */
	virtual void putBufferInterleaved(int samples) = 0;

	// Analyses one channel stored in the non-interleaved buffer
	void analyseBuffer(int bufsize);
	// Synthesize channels to non-interleaved buffer
	void synthesizeBuffer(int bufsize);

	int m_numOutChnls;
	int m_numOscillators;
	double m_sampleRate;

protected:

	/** \brief De-interleave channels from m_inbuf to m_chanbufs, used after reading samples from file
	*/
	void deinterleaveBuffer(int numFileChnls, int bufferSize,
							 double *inbuf, double **outbufs);
	void interleaveBuffers(int numFileChnls, int bufferSize,
						   double **inbufs, double *outbuf);
	/// Only for testing, should not be used
	PartialCollection *getPartialCollection() {return m_partialCollection;}

	/// An array to be passed to oscillators for oscillation waveform. contains guard point for interpolation
	double *m_table;
	/// Number of samples that have been read.
	unsigned long m_elapsedSamples;
	/// Non-interleaved input buffers
	double **m_inBufs;
	/// Interleaved input buffers
	double *m_intBuf;
	/// Single input buffer to be analysed
	double *m_inBuf;
	/// Interleaved input ring buffer to compensate for analysis delay
	double *m_intRingBuf;
	int m_ringBufRead;
	int m_ringBufWrite;
	int m_ringBufSize;
	/// Non-interleaved output buffers
	double **m_outBufs;
	/// Interleaved output buffer
	double *m_outBuf;
	/// Number of samples to delay resynth by to accomodate analysis. Set this using setLatency to ensure ring buffer size is changed
	int m_latency;
	/// Loris analyser
	LorisAnalysis *m_loris;
	/// Collection of partial tracks
	PartialCollection *m_partialCollection;

	// Configuration
	/// Depth of frequency modulation
	double m_fmDepth;
	/// Depth of amplitude modulation
	double m_amDepth;
	/// Maximum normalized random offset for each oscillator
	double m_randOffset;
	/// Dry-wet mix factor
	double m_mix;
	/// Output gain factor
	double m_gain;
	/// Synthesize noise bandwidth
	bool m_synthBw;

	// Error
	std::string m_error;

private:
	double amForFrequency(double frequency);
	double fmForFrequency(double frequency);
	Modulators *m_modulators;
	double m_bwAmount;
	Topology m_topology;
	QList<ModBreakpoint> m_fmModBreakpoints;
	QList<ModBreakpoint> m_amModBreakpoints;

	void setLatency(int latency);
};

#endif // SYNTH_H
