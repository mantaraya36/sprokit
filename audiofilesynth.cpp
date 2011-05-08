/**
\author Andres Cabrera
*/

#include "audiofilesynth.h"
#include <iostream>
#include <cstdlib>
#include <cassert>
#include "sndfile.h"

AudioFileSynth::AudioFileSynth(double sampleRate,
                               int numInChnls, int numOutChnls,
                               std::string inputName,  std::string outputName,
                               int numOscillators , int outBitDepth , int bufferSize,
                               int numControlBands)
  : FileSynth(sampleRate, numInChnls, numOutChnls, outputName,
              numOscillators, outBitDepth, bufferSize,
              numControlBands)
{
  m_inputName = inputName;
  m_inbuf = 0;
  m_chanbufs = 0;
  m_inputFile = 0;
  m_bufferPosition = bufferSize; // Force read from file on first run
  setFileProperties(sampleRate, numInChnls, numOutChnls,
                                   inputName, outputName,
                                   outBitDepth, numOscillators, bufferSize);
  m_loris = new LorisAnalysis(sampleRate);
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
  if (sfinfo.channels < numInChnls) {
    numInChnls = sfinfo.channels;
    std::cerr <<  "AudioFileSynth::setFileProperties not enough channels, set to channels in file"<<  std::endl;
  }
  else if (numInChnls == -1 ) {
    numInChnls = sfinfo.channels;
  }
  if (m_chanbufs != 0) {
    for (int i = 0; i < sfinfo.channels; i++) {
      free (m_chanbufs[i]);
    }
    free(m_chanbufs);
  }
  m_chanbufs = (double **) calloc(numInChnls, sizeof(double *));
  for (int i = 0; i < numInChnls; i++) {
    m_chanbufs[i] = (double *) calloc(bufferSize, sizeof(double));
  }
  m_inbuf = (double *) realloc(m_inbuf, numInChnls * bufferSize * sizeof(double));
  FileSynth::setFileProperties(sampleRate, numInChnls, numOutChnls,
                                           outputName, outBitDepth, numOscillators, bufferSize);
}

/// \todo Implement mutichannel processing
int AudioFileSynth::fillPathsFrame(int channel)
{
//  assert(channel == 0); // Multichannel not supported yet!
  sf_count_t framesRead = 0;
  if (m_bufferPosition == m_bufferSize) {
    if ((framesRead = sf_readf_double(m_inputFile, m_inbuf, m_bufferSize)) < m_bufferSize) {
      // Discard last incomplete buffer maybe should be fixed...
//      std::cerr << "AudioFileSynth::fillPathsFrame read " << framesRead  << " at " << m_elapsedSamples << std::endl;
      return -1;
    }
    m_bufferPosition = 0;
    deInterleaveChannels();
    m_loris->processBuffer(m_chanbufs[channel], m_bufferSize);
  }

#ifdef SP_INTERNAL_ANALYSIS
  for (unsigned int i = 0; i < m_loris->m_numBreakPoints; i++) {
    for (unsigned int j = 0; j < m_numOscillators; j++) {
      //        printf("freq %i:%f\t\tamp %i:%f\n", j, m_loris->m_breakPoints->freq[j], j, m_loris->m_breakPoints->amp[j]);
      m_amps[j] = m_loris->m_breakPoints[i].amp[j];
      //        m_freqs[j] = m_loris->m_breakPoints[i].freq[j]*m_sampleRate*0.5/ m_windowSize;
      m_freqs[j] = m_loris->m_breakPoints[i].freq[j];
      m_bws[j] = m_loris->m_breakPoints[i].bw[j];
    }
    m_freqs[m_numOscillators - 1] = -1;
  }
  m_loris->m_numBreakPoints = 0;
#else
  int j = 0;
  std::list<RtPartial>::iterator it = m_loris->partials().begin();
  while ( !((*it).isLast()) && it != m_loris->partials().end() && j < m_numOscillators  ) {
    RtBreakPoint bp = (*it).next(m_elapsedSamples - m_extraLatency);
    m_amps[j] = bp.amplitude();
    m_freqs[j] = bp.frequency();
    m_phs[j] = bp.phase();
    m_bws[j] = bp.bw();
    if ( (*it).lastFrequency() == -1) {
      break;
    }
    it++; j++;
  }
  m_freqs[j] = -1;
#endif
  m_bufferPosition++;
  return 0;
}

void AudioFileSynth::deInterleaveChannels()
{
  for (int i = 0; i < m_numInChnls; i ++) {
    double *buf = m_chanbufs[i];
    for (int j = 0; j < m_bufferSize; j++) {
      *buf++ = m_inbuf[(j*m_numInChnls) + i];
//      std::cerr << "deInterleaveChannels " << i << " value " << j << ":" << m_chanbufs[i][j] << std::endl;
    }
  }
}
