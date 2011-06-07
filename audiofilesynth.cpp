/**
\author Andres Cabrera
*/

#include "audiofilesynth.h"
#include <iostream>
#include <cstdlib>
#include <cassert>
#include "sndfile.h"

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

void AudioFileSynth::setFileProperties(double sampleRate,
                                       int numInChnls, int numOutChnls,
                                       std::string inputName, std::string outputName,
                                       int outBitDepth, int numOscillators, int bufferSize)
{
  m_inputName = inputName;
  SF_INFO sfinfo;
  if (!(m_inputFile = sf_open(m_inputName.c_str(), SFM_READ, &sfinfo))) {
    std::cerr << "AudioFileSynth::setFileProperties failed to open audio file"<<  std::endl;
  }
  if (sfinfo.samplerate != sampleRate) {
    std::cerr <<  "AudioFileSynth::setFileProperties input sample rate does not match"<<  std::endl;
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
  FileSynth::setFileProperties(sampleRate, numInChnls, numOutChnls,
                                           outputName, outBitDepth, numOscillators, bufferSize);
}

/// \todo implement reading multiple channels
int AudioFileSynth::processInputBuffer()
{
  sf_count_t framesRead = 0;
  if ((framesRead = sf_readf_double(m_inputFile, m_inbuf, m_bufferSize)) < m_bufferSize) {
    // Discard last incomplete buffer maybe should be fixed...
    //      std::cerr << "AudioFileSynth::fillPathsFrame read " << framesRead  << " at " << m_elapsedSamples << std::endl;
    return -1;
  }
  deInterleaveChannels(); // Copy from m_inbuf to m_chanbufs
  m_loris->processBuffer(m_chanbufs[0], m_bufferSize);
  return 0;
}

void AudioFileSynth::deInterleaveChannels()
{
  for (int i = 0; i < m_numInChnls; i ++) {
    double *buf = m_chanbufs[i];
    for (int j = 0; j < m_bufferSize; j++) {
      buf[j] = m_inbuf[(j*m_numInChnls) + i];
//      std::cerr << "deInterleaveChannels " << i << " value " << j << ":" << m_chanbufs[i][j] << std::endl;
    }
  }
}
