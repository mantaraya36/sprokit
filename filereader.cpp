#include "filereader.h"

FileReader::FileReader()
{
	inbuf = NULL;
}

FileReader::~FileReader()
{
	if (inbuf) {
		free(inbuf);
	}
}

int FileReader::processInputBuffer()
{
	sf_count_t framesRead = 0;
	if ((framesRead = sf_readf_double(m_inputFile, m_inbuf, m_bufferSize)) < m_bufferSize) {
		// Discard last incomplete buffer maybe should be fixed...
		//      std::cerr << "AudioFileSynth::fillPathsFrame read " << framesRead  << " at " << m_elapsedSamples << std::endl;
		return -1;
	}
	deInterleaveChannels(); // Copy from m_inbuf to m_chanbufs
}

double FileReader::getFileLengthSeconds()
{
	return m_lenSeconds;
}

void FileReader::setFilename(std::string inputName)
{
	m_inputName = inputName;
	SF_INFO sfinfo;
	if (!(m_inputFile = sf_open(m_inputName.c_str(), SFM_READ, &sfinfo))) {
		std::cerr << "AudioFileSynth::setFileProperties failed to open audio file"<<  std::endl;
	}
	if (sfinfo.samplerate != sampleRate) {
		sampleRate = sfinfo.samplerate;
		std::cerr <<  "AudioFileSynth::setFileProperties input sample rate does not match. Using value from file."<<  std::endl;
	}
	assert(sfinfo.channels <= SP_MAX_IN);
	if (sfinfo.channels < numInChnls) {
		numInChnls = sfinfo.channels;
		std::cerr <<  "AudioFileSynth::setFileProperties not enough channels, set to channels in file"<<  std::endl;
	}
	else if (numInChnls == -1 ) {
		numInChnls = sfinfo.channels;
	}
	m_inbuf = (double *) realloc(m_inbuf, numInChnls * bufferSize * sizeof(double));
	m_lenSeconds = (double) sfinfo.frames /(double) (numInChnls * sampleRate);
}

void FileReader::deInterleaveChannels()
{
	for (int i = 0; i < m_numInChnls; i ++) {
		double *buf = m_chanbufs[i];
		for (int j = 0; j < m_bufferSize; j++) {
			buf[j] = m_inbuf[(j*m_numInChnls) + i];
			//      std::cerr << "deInterleaveChannels " << i << " value " << j << ":" << m_chanbufs[i][j] << std::endl;
		}
	}
}
