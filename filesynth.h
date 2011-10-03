/**
\file filesynth.h
\brief Base class to synthesize oscillator bank to file.
\author Andres Cabrera
*/

#ifndef FILESYNTH_H
#define FILESYNTH_H

#include <string>

#include "synth.h"

class SndfileHandle;

/** \brief Base class to synthesize oscillator bank to file
 \ingroup Synthesizer
 */
class FileSynth : public Synth
{
public:
	/** \brief Constructor
	  \param sampleRate output file sample rate
	  \param inChnl index of the input channel in the file
	  \param numOutChnls number of channels of output file
	  \param inputName name of the input file to read
	  \param outputName name of the output file to create and write to
	  \param numOscillators number of oscillators in the resynthesis bank
	  \param outBitDepth bit depth of output file (0=16 bit, 1=24 bit, 2=32 bit floats)
	  \param bufferSize internal processing block size
  */
	FileSynth(double sampleRate,
			  int inChannel, int numOutChnls,
			  std::string inputName,  std::string outputName,
			  int numOscillators = 1024, int outBitDepth = 1, int bufferSize = 512);
	~FileSynth();

	/** \brief Generate an audio file.
	  Internally calls the virtual method fillPathsFrame() which will be reimplemented by all children classes
	  to produce the paths/trajectories that drive the oscillator bank
	  \retval int Returns a negative error code on failure
	*/

	int percentageDone();

protected:
	// Implementation of functions from pure virtual parent class
	virtual int getBuffer();
	virtual void putBuffers(int nsamps);
	virtual void putBufferInterleaved(int nsamps);

	std::string m_outputName;
	int m_outBitDepth;

private:
	SndfileHandle *m_infile;
	SndfileHandle *m_outfile;
	int m_numInFileChnls;
	/// Filename length in samples
	long m_lenSamples;
	int m_inChannel;
	int m_bufferSize;
};

#endif // FILESYNTH_H
