/**
\author Andres Cabrera
*/

#include "audiofilesynth.h"
#include <iostream>
#include <cstdlib>
#include <cassert>

AudioFileSynth::AudioFileSynth(double sampleRate, int numInChnls, int numOutChnls,
							   std::string inputName,  std::string outputName,
							   int numOscillators , int outBitDepth , int bufferSize,
							   int numControlBands)
	: FileSynth(sampleRate, numInChnls, numOutChnls, outputName,
				numOscillators, outBitDepth, bufferSize,
				numControlBands)
{
	m_inputName = inputName;
	m_inbuf = 0;
	m_inputFile = 0;
	setFileProperties(m_sampleRate, numInChnls, numOutChnls,
					  inputName, outputName,
					  outBitDepth, numOscillators, bufferSize);
	m_loris = new LorisAnalysis(m_partialCollection, sampleRate);
	m_extraLatency = m_loris->windowSize() * 2; // Probably should be winsize + hopsize
}

AudioFileSynth::~AudioFileSynth()
{
	free(m_inbuf);
	if (m_inputFile != NULL) {
		free(m_inputFile);
	}
	delete m_loris;
}

void AudioFileSynth::setResolution(double resolution)
{
	m_loris->setResolution(resolution);
	FileSynth::setNumBuffers(1+ (m_loris->windowSize()
								 + (2*m_loris->hop()*m_sampleRate))/m_bufferSize);
	std::cerr << "Kaiser window " << m_loris->windowSize() << " shape: " << m_loris->winShape() << " Hopsize: " << m_loris->hop() * m_sampleRate <<std::endl;
}

void AudioFileSynth::setHop(double hop)
{
	if (hop == -1) {
		return;
	}
	m_loris->setHop(hop/1000.0);
	FileSynth::setNumBuffers(1+ (m_loris->windowSize()
								 + (2*m_loris->hop()*m_sampleRate))/m_bufferSize);
	std::cerr << "Kaiser window " << m_loris->windowSize() << " shape: " << m_loris->winShape() << " Hopsize: " << m_loris->hop() * m_sampleRate <<std::endl;

}

void AudioFileSynth::setFileProperties(double sampleRate,
									   int numInChnls, int numOutChnls,
									   std::string inputName, std::string outputName,
									   int outBitDepth, int numOscillators, int bufferSize)
{
	FileSynth::setFileProperties(sampleRate, numInChnls, numOutChnls,
								 outputName, outBitDepth, numOscillators, bufferSize);
}

/// \todo implement reading multiple channels
int AudioFileSynth::processBuffer()
{
	m_loris->processBuffer(m_chanbufs[0], m_bufferSize);
	return 0;
}
