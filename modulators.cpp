/**
\author Andres Cabrera
*/

#include <cassert>
#include <iostream>
#include "modulators.h"

Modulators::Modulators(int numChannels,int numBands,int bufferSize)
{
  m_numChannels = numChannels;
  m_numBands = numBands;
  m_bufferSize = bufferSize;
  m_counter = m_bufferSize; // to force filling of random buffers on first actual audio buffer

  // Plus one to allow for the global stream which is used
  // to control global CC
  m_pmsplines.resize(m_numChannels + 1);
  m_amsplines.resize(m_numChannels + 1);
  m_noiseStreams.resize(m_numChannels + 1);
  for (int i = 0; i < m_numChannels + 1; i++) {
    m_amsplines[i].resize(numBands);
    m_pmsplines[i].resize(numBands);
    m_noiseStreams[i].resize(numBands);
  }

  m_PhaseModulationBlocks.resize(m_numChannels + 1);
  m_AmpModulationBlocks.resize(m_numChannels + 1);
  m_BwModulationBlocks.resize(m_numChannels + 1);
  m_bwfilters.resize(m_numChannels + 1);
  for (int i = 0; i < m_numChannels + 1; i++) {
    m_PhaseModulationBlocks[i].resize(m_numBands);
    m_AmpModulationBlocks[i].resize(m_numBands);
    m_BwModulationBlocks[i].resize(m_numBands);
    m_bwfilters[i].resize(m_numBands);
    for (int j = 0; j < m_numBands; j++) {
      m_AmpModulationBlocks[i][j] = (double *) calloc(m_bufferSize, sizeof(double));
      m_PhaseModulationBlocks[i][j] = (double *) calloc(m_bufferSize, sizeof(double));
      m_BwModulationBlocks[i][j] = (double *) calloc(m_bufferSize, sizeof(double));
      m_bwfilters[i][j] = new LPFilter();
    }
  }
}

Modulators::~Modulators()
{
  for (int i = 0; i < m_numChannels + 1; i++) {
    for (int j = 0; j < m_numBands; j++) {
     free(m_AmpModulationBlocks[i][j]);
     free(m_PhaseModulationBlocks[i][j]);
     free(m_BwModulationBlocks[i][j]);
     delete m_bwfilters[i][j];
    }
  }
}

int Modulators::fillModulationFrame(int channel, double *pmframe, double *amframe, double *bwframe,
                                    double *frequencies, int skip)
{
  double *pm = pmframe;
  double *am = amframe;
//  double *bw = bwframe;
  double *freq = frequencies;
  if (m_counter >= m_bufferSize) {
    m_counter = m_counter % m_bufferSize;
    fillBuffer(channel, frequencies);
  }
  MODSAMPLE mod;
  for (int j = 0; j < m_numBands; j++) {
    if (*freq == -1) {
      break;
    }
    else if (*freq > 0) {  // Should the getModulation function be called even if the channel is currently disbaled (e.g. to maintain some kind of coherence or incoherence between the random streams?)
      mod = getModulation(channel, *freq);
      *pm = mod.pm;
      *am = mod.am;
//      *bw = mod.bw;
    }
    pm++;
    am++;
//    bw++;
    freq++;
  }
  m_counter += skip;
  return 0;
}

MODSAMPLE Modulators::getModulation(int channel, double frequency)
{
  Ratios r = m_frequencyBands.getRatios(frequency);
  assert(r.lowerIndex < m_numBands);
  MODSAMPLE modul;
  modul.pm = m_PhaseModulationBlocks[channel][r.lowerIndex][m_counter] * r.lowerCoefficient;
  modul.pm += m_PhaseModulationBlocks[channel][r.lowerIndex + 1][m_counter] * r.upperCoefficient;
  modul.am = m_AmpModulationBlocks[channel][r.lowerIndex][m_counter] * r.lowerCoefficient;
  modul.am += m_AmpModulationBlocks[channel][r.lowerIndex + 1][m_counter] * r.upperCoefficient;
//  mod.bw = m_BwModulationBlocks[channel][r.lowerIndex][m_counter] * r.lowerCoefficient;
//  mod.bw += m_BwModulationBlocks[channel][r.lowerIndex + 1][m_counter] * r.upperCoefficient;
  return modul;
}

/**
  \todo implement moving to next modulator block
  */
int Modulators::fillBuffer(int channel, double *frequencies)
{
  m_counter = 0;
  for (int chan = 0; chan < m_numChannels + 1; chan++) {
    for (int band = 0; band < m_numBands; band++) {
      double *pm = m_PhaseModulationBlocks[chan][band];
      double *am = m_AmpModulationBlocks[chan][band];
//      double *bw = m_BwModulationBlocks[chan][band];
      for (int i = 0; i < m_bufferSize; i++) {
//        *pm++ = m_pmsplines[chan][band].next();  // This pointer arithmetic's not working!
//        *am++ = m_amsplines[chan][band].next();
        pm[i] = m_pmsplines[chan][band].next();
        am[i] = m_amsplines[chan][band].next();
//        std::cerr << "Modulators::fillBuffer " << this << " ch " << chan << " band " << band << " pm " << i << "-" << pm[i] << std::endl;
//        *bw++ = m_bwfilters[chan][band]->next(m_noiseStreams[chan][band].next());
      }
    }
  }
  return 0;
}

double Modulators::calculateMod(int channel, double frequency)
{
  return 0.1;
}
