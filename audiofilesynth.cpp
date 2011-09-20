/**
\author Andres Cabrera
*/

#include "audiofilesynth.h"
#include <iostream>
#include <cstdlib>
#include <cassert>

//AudioFileSynth::AudioFileSynth(double sampleRate, int numInChnls, int numOutChnls,
//							   std::string inputName,  std::string outputName,
//							   int numOscillators , int outBitDepth , int bufferSize,
//							   int numControlBands)
//	: FileSynth(sampleRate, numInChnls, numOutChnls, outputName,
//				numOscillators, outBitDepth, bufferSize,
//				numControlBands)
//{
//	m_inputName = inputName;
//	m_inbuf = 0;
//	m_inputFile = 0;
//	setFileProperties(m_sampleRate, numInChnls, numOutChnls,
//					  inputName, outputName,
//					  outBitDepth, numOscillators, bufferSize);
//}

//AudioFileSynth::~AudioFileSynth()
//{
//	free(m_inbuf);
//	if (m_inputFile != NULL) {
//		free(m_inputFile);
//	}
//	delete m_loris;
//}

//void AudioFileSynth::setFileProperties(double sampleRate,
//									   int numInChnls, int numOutChnls,
//									   std::string inputName, std::string outputName,
//									   int outBitDepth, int numOscillators, int bufferSize)
//{
//	FileSynth::setFileProperties(sampleRate, numInChnls, numOutChnls,
//								 outputName, outBitDepth, numOscillators, bufferSize);
//}

///// \todo implement reading multiple channels
//int AudioFileSynth::processBuffer()
//{
//	m_loris->processBuffer(m_chanbufs[0], m_bufferSize);
//	return 0;
//}
