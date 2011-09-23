/**
\file filesynth.cpp
\author Andres Cabrera
*/

#include "filesynth.h"
#include "sndfile.hh"
#include "modulators.h"
#include "filereader.h"

#include <ctime>
#include <iostream>

FileSynth::FileSynth(double sampleRate, int numInChnls, int numOutChnls,
					 std::string inputName,   std::string outputName,
					 int numOscillators, int outBitDepth, int bufferSize,
					 int numControlBands)
	: Synth(numOutChnls, numOscillators, bufferSize, sampleRate)
{
	m_numControlBands = numControlBands;
	m_reader = NULL;
	m_outfile = NULL;
	m_outBufs = NULL;
	setFileProperties(sampleRate, numInChnls, numOutChnls, inputName, outputName,
					  outBitDepth, numOscillators, bufferSize);

}

FileSynth::~FileSynth()
{
	if (m_reader) {
		delete m_reader;
	}
	if (m_outfile) {
		delete m_outfile;
	}
	if (m_outBufs) {
		free(m_outBufs);
	}
}

void FileSynth::setFileProperties(double sampleRate, int numInChnls, int numOutChnls,
								  std::string inputName, std::string outputName, int outBitDepth, int numOscillators, int bufferSize)
{
	m_outputName = outputName;
	m_outBitDepth = outBitDepth;
	m_sampleRate = sampleRate;
	if (m_reader) {
		delete m_reader;
	}
	m_reader = new FileReader(m_sampleRate, 64);
	static_cast<FileReader *>(m_reader)->setNumInChnls(numInChnls);
	static_cast<FileReader *>(m_reader)->setFilename(inputName, bufferSize);
	Synth::setProperties(numOutChnls, numOscillators, bufferSize, sampleRate);
	setNumBuffers(1+ (2174 + (2*275))/m_bufferSize);

	// Allocate oscillators for partials in partial collection
	PartialNode *node = m_reader->getPartialCollection()->freeNodes;
	while (node) {
		Oscillator *oscils = (Oscillator *) calloc(m_numOutChnls,
												   sizeof(Oscillator));
		for (int j = 0; j < m_numOutChnls; j++) {
			oscils[j] = Oscillator(m_sampleRate);
			oscils[j].setTable(m_table);
		}
		node->partial->m_oscillators = oscils;
		node = node->next;
	}

	// Set up output file
	if (m_outfile) {
		delete m_outfile;
	}
	int bitFormat = SF_FORMAT_PCM_16;
	switch (m_outBitDepth) {
	case 0:
		bitFormat = SF_FORMAT_PCM_16;
		break;
	case 1:
		bitFormat = SF_FORMAT_PCM_24;
		break;
	case 2:
		bitFormat = SF_FORMAT_PCM_32;
		break;
	}
	m_outfile = new SndfileHandle(m_outputName, SFM_WRITE,
						  SF_FORMAT_WAV | bitFormat, m_numOutChnls, m_sampleRate);
	m_outfile->command(SFC_SET_CLIPPING, NULL, SF_TRUE); // Do clipping instead of wrapping

	if (m_outBufs) {
		delete m_outBufs;
	}
	//Set up output buffers
	m_outBufs = (double *) calloc(m_bufferSize*m_numOutChnls, sizeof(double));
	// Now pre-read buffers
//	FIXME set these buffers!!
	m_numBuffers = 6;
	for (int i = 0; i < m_numBuffers; i++) {
		int ret;
		ret = m_reader->processInputBuffer(m_bufferSize);
	}
}

void FileSynth::setNumBuffers(int num)
{
	m_numBuffers = num;
	std::cerr << "FileSynth::setNumBuffers() m_numBuffers " << m_numBuffers << std::endl;
}

int FileSynth::syntheziseFile()
{
	clock_t startTime = clock();
	int ret = 0;

	// winsize + 2*hopsize / buffer size (rounded upwards)

	while (ret == 0) {
		ret = processBuffer();
	}
	std::cout << "FileSynth::syntheziseFile() " << m_outputName
			  << " process time:" << (clock() - startTime)/(double) CLOCKS_PER_SEC
			  << " secs." << std::endl;
	return 0;
}

void FileSynth::setResolution(double resolution)
{
	static_cast<FileReader *>(m_reader)->setResolution(resolution);

//	setNumBuffers(1+ (m_loris->windowSize()
//					  + (2*m_loris->hop()*m_sampleRate))/m_bufferSize);
}

void FileSynth::setHop(double hop)
{
	if (hop == -1) {
		return;
	}
	static_cast<FileReader *>(m_reader)->setHop(hop/1000.0);
//	setNumBuffers(1+ (m_loris->windowSize()
//					  + (2*m_loris->hop()*m_sampleRate))/m_bufferSize);
}


int FileSynth::processBuffer()
{
	int ret;
	double *inbufs;
	fillOutputBufferInterleaved(m_outBufs);
	inbufs = static_cast<FileReader *>(m_reader)->getInterleavedInputBuffers();
	// Now mix in original signal
	for (int i = 0; i < m_bufferSize * m_numOutChnls; i++) {
		/// \todo allow multiple input channels
		m_outBufs[i] += inbufs[i%m_bufferSize] * (1 - m_mix);
		m_outBufs[i] *= m_gain;
	}
	m_outfile->writef(m_outBufs,m_bufferSize);
	ret = m_reader->processInputBuffer(m_bufferSize);
	return ret;
}

int FileSynth::percentageDone()
{
	int pc = (m_elapsedSamples *100)/ static_cast<FileReader *>(m_reader)->getFileLengthSamples();
	return pc;
}
