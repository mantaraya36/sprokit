#ifndef FILEREADER_H
#define FILEREADER_H

#include "reader.h"
#include "sndfile.h"
#include <string>

class FileReader : public Reader
{
public:
	FileReader();
	~FileReader();

	virtual int processInputBuffer();
	double getFileLengthSeconds();

private:
	/** \brief Set properties of input and output files
	*/
	void setFilename(std::string outputName);
	/// Input file name

	/** \brief De-interleave channels from m_inbuf to m_chanbufs, used after reading samples from file
	*/
	void deInterleaveChannels();

	std::string m_inputName;
	/// Pre allocated buffer to hold interleaved data from the audio file reading
	double *m_inbuf;
	/// Input file struct
	SNDFILE *m_inputFile;
	double m_lenSeconds;
};

#endif // FILEREADER_H
