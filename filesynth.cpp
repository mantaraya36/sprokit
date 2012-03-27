/**
\file filesynth.cpp
\author Andres Cabrera
*/

#include "filesynth.h"
#include "sndfile.hh"
#include "modulators.h"

#include <ctime>
#include <iostream>

FileSynth::FileSynth(double sampleRate, int inChannel, int numOutChnls,
					 std::string inputName,   std::string outputName,
					 int numOscillators, int outBitDepth, int bufferSize,
					 bool multipleFiles)
	: Synth(numOutChnls, numOscillators, sampleRate)
{
//	m_outfile = NULL;
	m_outBufs = NULL;

	m_inChannel = inChannel;
	m_outputName = outputName;
	m_outBitDepth = outBitDepth;
	m_bufferSize = bufferSize;

	// Open input file
	m_infile = new SndfileHandle(inputName, SFM_READ);
	if (!m_infile) {
		std::cerr << "FileSynth::FileSynth failed to open audio file" << std::endl;
		m_error = "Failed to open file '" + inputName + "'";
	}
	std::cerr <<  "FileSynth::FileSynth input sample rate " << m_infile->samplerate() <<  std::endl;
	m_numInFileChnls = m_infile->channels();
	m_intBuf = (double *) malloc(m_numInFileChnls * bufferSize * sizeof(double));
	m_inBufs = (double **) calloc (m_numInFileChnls, sizeof(double *));
	for (int i = 0; i < m_numInFileChnls; i++) {
		m_inBufs[i] = (double *) calloc (bufferSize, sizeof(double));
	}
	m_lenSamples = m_infile->frames() /m_numInFileChnls;

	// Open output file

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

	m_outBufs = (double **) calloc (numOutChnls, sizeof(double *));
	for (int i = 0; i < numOutChnls; i++) {
		m_outBufs[i] = (double *) calloc (bufferSize, sizeof(double));
	}
	assert(numOutChnls > 0);

	if (multipleFiles) {
		m_outfiles.resize(numOutChnls);
		for (int i = 0 ; i < numOutChnls; i++) {
			std::string outName = m_outputName;
			std::stringstream ss;
			ss << "-" << i;
			outName.insert(outName.rfind("."), ss.str());
			m_outfiles[i] = new SndfileHandle(outName, SFM_WRITE,
										  SF_FORMAT_WAV | bitFormat,
										  1, m_sampleRate);
			m_outfiles[i]->command(SFC_SET_CLIPPING, NULL, SF_TRUE); // Do clipping instead of wrapping
		}
	} else {
		m_outfiles.resize(1);
		m_outfiles[0] = new SndfileHandle(m_outputName, SFM_WRITE,
									  SF_FORMAT_WAV | bitFormat,
									  m_numOutChnls, m_sampleRate);
		m_outfiles[0]->command(SFC_SET_CLIPPING, NULL, SF_TRUE); // Do clipping instead of wrapping

	}

	m_outBuf = (double *) malloc(bufferSize*m_numOutChnls*sizeof(double));
}

FileSynth::~FileSynth()
{
	if (m_infile) {
		delete m_infile;
	}
	while (m_outfiles.size() > 0) {
		SndfileHandle *sf = m_outfiles.back();
		delete sf;
		m_outfiles.pop_back();
	}
	free(m_intBuf);
	for (int i = 0; i < m_numInFileChnls; i++) {
		free(m_inBufs[i]);
	}
	free (m_inBufs);
	free(m_outBuf);
	for (int i = 0; i < m_numOutChnls; i++) {
		free(m_outBufs[i]);
	}
	free (m_outBufs);
}

int FileSynth::percentageDone()
{
	int pc = (m_elapsedSamples *100)/ m_lenSamples;
	return pc;
}

int FileSynth::getNumChannels(std::string fileName)
{
	SndfileHandle f(fileName, SFM_READ);
	return f.channels();
}

int FileSynth::getBuffer()
{
	sf_count_t framesRead = 0;
	framesRead = m_infile->readf(m_intBuf, m_bufferSize);
	deinterleaveBuffer(m_numInFileChnls, framesRead, m_intBuf, m_inBufs);
	m_inBuf = m_inBufs[m_inChannel];
	for (int i = 0; i < m_bufferSize; i++) {
		m_intRingBuf[m_ringBufWrite++] = m_inBuf[i];
		if (m_ringBufWrite == m_ringBufSize) {
			m_ringBufWrite = 0;
		}
	}
	return framesRead;
}

void FileSynth::putBuffers(int nsamps)
{
	int numOutfiles = (int) m_outfiles.size();
	for(int i = 0; i < numOutfiles; i++) {
		m_outfiles[i]->writef(m_outBufs[i], nsamps/numOutfiles);
	}
}

void FileSynth::putBufferInterleaved(int nsamps)
{
	m_outfiles[0]->writef(m_outBuf, nsamps);
}
