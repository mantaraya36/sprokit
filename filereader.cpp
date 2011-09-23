#include "filereader.h"
#include <iostream>
#include <cassert>
#include <cstdlib>

FileReader::FileReader(int sampleRate, int numPartialBreakpoints) :
	Reader(sampleRate, numPartialBreakpoints)
{
	m_inbuf = NULL;
	m_loris = new LorisAnalysis(m_partialCollection, sampleRate);	m_extraLatency = m_loris->windowSize() * 2; // Probably should be winsize + hopsize
	m_chanbufs = NULL;
}

FileReader::~FileReader()
{
	if (m_inbuf) {
		free(m_inbuf);
	}
	delete m_loris;
}

int FileReader::processInputBuffer(int bufferSize)
{
	sf_count_t framesRead = 0;
	if ((framesRead = sf_readf_double(m_inputFile, m_inbuf, bufferSize)) < bufferSize) {
		// TODO Discard last incomplete buffer maybe should be fixed...
		return -1;
	}
	deInterleaveChannels(bufferSize); // Copy from m_inbuf to m_chanbufs
	// TODO allow multiple channels
	m_loris->processBuffer(m_chanbufs[0], bufferSize);
	return 0;
}

double FileReader::getFileLengthSamples()
{
	return m_lenSamples;
}

void FileReader::setFilename(std::string inputName, int bufferSize)
{
	m_inputName = inputName;
	SF_INFO sfinfo;

	if (!(m_inputFile = sf_open(m_inputName.c_str(), SFM_READ, &sfinfo))) {
		std::cerr << "FileReader::setFilename failed to open audio file"<<  std::endl;
	}
	std::cerr <<  "FileReader::setFilename input sample rate " << sfinfo.samplerate <<  std::endl;
	assert(sfinfo.channels <= SP_MAX_IN);
	m_numFileChnls = sfinfo.channels;
	if (m_numFileChnls < m_numInChnls) {
		m_numInChnls = sfinfo.channels;
		std::cerr <<  "FileReader::setFilename not enough channels, set to channels in file"<<  std::endl;
	}
	else if (m_numInChnls == -1 ) {
		m_numInChnls = m_numFileChnls;
	}
	m_inbuf = (double *) realloc(m_inbuf, m_numInChnls * bufferSize * sizeof(double));
	m_lenSamples = (double) sfinfo.frames /(double) (m_numFileChnls);
	if (m_chanbufs) {
		int i = 0;
		while (m_chanbufs[i]) {
			free(m_chanbufs[i]);
		}
		free (m_chanbufs);
	}
	m_chanbufs = (double **) calloc (m_numFileChnls, sizeof(double *));
	for (int i = 0; i < m_numFileChnls; i++) {
		m_chanbufs[i] = (double *) calloc (bufferSize, sizeof(double));
	}
}

void FileReader::deInterleaveChannels(int bufferSize)
{
	for (int i = 0; i < m_numFileChnls; i ++) {
		double *buf = m_chanbufs[i];
		for (int j = 0; j < bufferSize; j++) {
			buf[j] = m_inbuf[(j*m_numFileChnls) + i];
			//      std::cerr << "deInterleaveChannels " << i << " value " << j << ":" << m_chanbufs[i][j] << std::endl;
		}
	}
}

double *FileReader::getInterleavedInputBuffers()
{
	return m_inbuf;
}


void FileReader::setResolution(double resolution)
{
	m_loris->setResolution(resolution);
}

void FileReader::setHop(double hop)
{
	if (hop == -1) {
		return;
	}
	m_loris->setHop(hop/1000.0);
	std::cerr << "Kaiser window " << m_loris->windowSize() << " shape: " << m_loris->winShape() << " Hoptime (secs): " << m_loris->hop() <<std::endl;

}

void FileReader::setNumInChnls(int numInChnls)
{
	m_numInChnls = numInChnls;
}

int FileReader::numInChnls()
{
	return m_numInChnls;
}
