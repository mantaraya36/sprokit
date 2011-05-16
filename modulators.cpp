/**
\author Andres Cabrera
*/

#include <cassert>
#include <iostream>
#include "modulators.h"

Modulators::Modulators(int numChannels,std::vector<double> &bands,int bufferSize)
{
  m_numChannels = numChannels;
  m_bufferSize = bufferSize;
  m_position = 0;
  setBands(bands);

  // Plus one to allow for the global stream which is used
  // to control global CC
  m_pmsplines.resize(m_numChannels + 1);
  m_amsplines.resize(m_numChannels + 1);
//  m_noiseStreams.resize(m_numChannels + 1);
  for (int i = 0; i < m_numChannels + 1; i++) {
    m_amsplines[i].resize(m_numBands);
    m_pmsplines[i].resize(m_numBands);
    for (int j = 0; j < m_numBands; j++) {
      m_pmsplines[i][j].setNumPoints(512);
      m_pmsplines[i][j].setMaxJump(0.3);
      m_pmsplines[i][j].setMinJump(0.05);
    }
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
  m_channelMatrix.resize(m_numChannels);
  for (int i = 0; i < m_numChannels; i++) {
    m_channelMatrix[i].resize(m_numBands);
    for (int j = 0; j < m_numBands; j++) {
      if (i == j) {
        m_channelMatrix[i][j] = 1.0;
      }
      else {
        m_channelMatrix[i][j] = 0.0;
      }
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

int Modulators::fillModulationFrame(int channel, double *pmframe, double *amframe,
                                    double *frequencies/*, int skip*/)
{
  double *pm = pmframe;
  double *am = amframe;
//  double *bw = bwframe;
  double *freq = frequencies;
  MODSAMPLE mod;
  for (int j = 0; j < m_numBands; j++) {
    if (*freq == -1) {
      break;
    }
    else if (*freq > 0) {  // Should the getModulation function be called even if the channel is currently disbaled (e.g. to maintain some kind of coherence or incoherence between the random streams?)
      mod = getModulation(channel, *freq);
      pm[j] = mod.pm * m_pmAmount.getAmountAt(*freq);
      am[j] = mod.am * m_amAmount.getAmountAt(*freq);
//      *bw = mod.bw;
    }
//    pm++;
//    am++;
//    bw++;
    freq++;
  }
//  m_counter += skip;
  return 0;
}

void Modulators::setAmAmount(std::vector<ModBreakPoint> breakpoints)
{
  m_amAmount = ModAmount(breakpoints);
}

void Modulators::setPmAmount(std::vector<ModBreakPoint> breakpoints)
{
  m_pmAmount = ModAmount(breakpoints);
}

void Modulators::setChannelMatrix(std::vector<std::vector<double> > &matrix)
{
  m_channelMatrix = matrix;
}

void Modulators::nextPosition()
{
  m_position++;
  assert(m_position <= m_bufferSize);
}

MODSAMPLE Modulators::getModulation(int channel, double frequency)
{
  Ratios r = m_frequencyBands.getRatios(frequency);
  assert(r.lowerIndex < m_numBands);
  MODSAMPLE modul;
  modul.pm = 0.0;
  modul.am = 0.0;
  for (int i = 0; i < m_numBands; i++) {
    double amount = m_channelMatrix[channel][i];
    if (amount != 0) {
      modul.pm = m_PhaseModulationBlocks[i][r.lowerIndex][m_position] * r.lowerCoefficient;
      modul.pm += m_PhaseModulationBlocks[i][r.lowerIndex + 1][m_position] * r.upperCoefficient;
      modul.am = m_AmpModulationBlocks[i][r.lowerIndex][m_position] * r.lowerCoefficient;
      modul.am += m_AmpModulationBlocks[i][r.lowerIndex + 1][m_position] * r.upperCoefficient;
      //  mod.bw = m_BwModulationBlocks[channel][r.lowerIndex][m_counter] * r.lowerCoefficient;
      //  mod.bw += m_BwModulationBlocks[channel][r.lowerIndex + 1][m_counter] * r.upperCoefficient;
    }
  }
  return modul;
}

int Modulators::fillModBuffer()
{
  m_position = 0;
  for (int channel = 0; channel < m_numChannels; channel++) {
    for (int band = 0; band < m_numBands; band++) {
      double *pm = m_PhaseModulationBlocks[channel][band];
      double *am = m_AmpModulationBlocks[channel][band];
      //      double *bw = m_BwModulationBlocks[chan][band];
      for (int i = 0; i < m_bufferSize; i++) {
        //        *pm++ = m_pmsplines[chan][band].next();  // This pointer arithmetic's not working!
        //        *am++ = m_amsplines[chan][band].next();
        double nextPmMod = m_pmsplines[channel][band].next();
        pm[i] = nextPmMod;
        am[i] = m_amsplines[channel][band].next();
        //        std::cerr << "Modulators::fillBuffer " << this << " ch " << chan << " band " << band << " pm " << i << "-" << pm[i] << std::endl;
        //        *bw++ = m_bwfilters[chan][band]->next(m_noiseStreams[chan][band].next());
      }
    }
  }
  return 0;
}

