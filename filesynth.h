/**
\file filesynth.h
\brief Base class to synthesize oscillator bank to file.
\author Andres Cabrera
*/

#ifndef FILESYNTH_H
#define FILESYNTH_H

#include <string>
#include <vector>

#include "synth.h"

class SndfileHandle;

/** \brief Base class to synthesize oscillator bank to file
 \ingroup Synthesizer
 */
class FileSynth : public Synth
{
public:
	/** \brief Constructor
	  \param inChnl index of the input channel in the file
	  \param numOutChnls number of channels of output file
	  \param inputName name of the input file to read
	  \param outputName name of the output file to create and write to
	  \param numOscillators number of oscillators in the resynthesis bank
	  \param outBitDepth bit depth of output file (0=16 bit, 1=24 bit, 2=32 bit floats)
	  \param bufferSize internal processing block size
	  \param multipleFiles true if multiple mono files rather than a multichannel file will be written
  */
	FileSynth(double sampleRate,
			  int inChannel = 0, int numOutChnls = 1,
	          std::string inputName = std::string(),  std::string outputName = std::string(),
			  int numOscillators = 1024, int outBitDepth = 0, int bufferSize = 512,
			  bool multipleFiles = true);
	~FileSynth();

	int percentageDone();
	static int getNumChannels(std::string fileName);

protected:
	// Implementation of functions from pure virtual parent class
	virtual int getBuffer();
	virtual void putBuffers(int nsamps);
	virtual void putBufferInterleaved(int nsamps);

	std::string m_outputName;
	int m_outBitDepth;

private:
	SndfileHandle *m_infile;
	std::vector<SndfileHandle *> m_outfiles;
	int m_numInFileChnls;
	/// Filename length in samples
	long m_lenSamples;
	int m_inChannel;
	bool m_multipleFiles; // multiple mono files rather than a single multichannel file will be generated
};

#endif // FILESYNTH_H
