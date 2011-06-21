/**
\file filesynth.cpp
\author Andres Cabrera
*/

#include "filesynth.h"
#include "sndfile.hh"
#include "modulators.h"
#include <ctime>
#include <iostream>

FileSynth::FileSynth(double sampleRate, int numInChnls,
                     int numOutChnls, std::string outputName,
                     int numOscillators, int outBitDepth, int bufferSize,
                     int numControlBands)
                       : Synth(numOutChnls, numOscillators, bufferSize, sampleRate)
{
  m_numControlBands = numControlBands;
  setFileProperties(sampleRate, numInChnls, numOutChnls, outputName,
                    outBitDepth, numOscillators, bufferSize);
}

FileSynth::~FileSynth()
{
}

void FileSynth::setFileProperties(double sampleRate, int numInChnls, int numOutChnls,
                                  std::string outputName, int outBitDepth, int numOscillators, int bufferSize)
{
  m_numInChnls = numInChnls;
  m_outputName = outputName;
  m_outBitDepth = outBitDepth;
  Synth::setProperties(numOutChnls, numOscillators, bufferSize, m_sampleRate);
  setNumBuffers(1+ (2174 + (2*275))/m_bufferSize);
}

void FileSynth::setNumBuffers(int num)
{
  m_numBuffers = num;
  std::cerr << "FileSynth::setNumBuffers() m_numBuffers " << m_numBuffers << std::endl;
}

int FileSynth::syntheziseFile()
{
  clock_t startTime = clock();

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

  SndfileHandle outfile(m_outputName, SFM_WRITE,
                        SF_FORMAT_WAV | bitFormat, m_numOutChnls, m_sampleRate);
  outfile.command(SFC_SET_CLIPPING, NULL, SF_TRUE); // Do clipping instead of wrapping
  double * outBufs;  // Interleaved multichannel buffer
  outBufs = (double *) calloc(m_bufferSize*m_numOutChnls, sizeof(double));
  int ret;
  // winsize + 2*hopsize / buffer size (rounded upwards)

  for (int i = 0; i < m_numBuffers; i++) {
    ret = processInputBuffer();
  }
  while (ret == 0) {
    fillOutputBufferInterleaved(outBufs);
    outfile.writef(outBufs,m_bufferSize);
    ret = processInputBuffer();
  }
  free(outBufs);
  std::cout << "FileSynth::syntheziseFile() " << m_outputName
      << " process time:" << (clock() - startTime)/(double) CLOCKS_PER_SEC
       << " secs." << std::endl;
  return 0;
}
