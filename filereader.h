#ifndef FILEREADER_H
#define FILEREADER_H

#include <string>
#include "reader.h"
#include "sndfile.h"
#include "lorisanalysis.h"

class FileReader : public Reader
{
public:
	FileReader(int sampleRate = 44100, int numPartialBreakpoints = 64);
	~FileReader();

	virtual int processInputBuffer(int bufferSize);
	double getFileLengthSamples();
	double *getInterleavedInputBuffers();
	/// Input file name
	void setFilename(std::string inputName, int bufferSize);
	/// Set resolution for Loris analysis
	void setResolution(double resolution);
	/// Set hopsize for Loris
	void setHop(double hop);

	void setNumInChnls(int numInChnls);
	int numInChnls();

private:

	/** \brief De-interleave channels from m_inbuf to m_chanbufs, used after reading samples from file
	*/
	void deInterleaveChannels(int bufferSize);

	int m_numInChnls;
	int m_numFileChnls;
	std::string m_inputName;
	/// Pre allocated buffer to hold interleaved data from the audio file reading
	double *m_inbuf;
	/// Hold the de-interleaved data
	double **m_chanbufs;
	/// Input file struct
	SNDFILE *m_inputFile;
	/// Filename length in samples
	double m_lenSamples;
	/// Loris analyser
	LorisAnalysis *m_loris;
	/// Additional samples of latency to accomodate partial tracking.
	long m_extraLatency;
};

#endif // FILEREADER_H
