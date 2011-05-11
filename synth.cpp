
#include "synth.h"
#include "modulators.h"
#include "oscillatorbank.h"
#include "topology.h"
#include <cstring>

Synth::Synth(int numOutChnls, int numOscillators, int bufferSize) :
    m_amps(0), m_freqs(0), m_phs(0), m_bws(0), m_modulators(0), m_topology(0)
{
  m_elapsedSamples = 0;
  setProperties(numOutChnls, numOscillators, bufferSize);
  m_numPartials = numOscillators;
}

Synth::~Synth()
{
  free(m_amps);
  free(m_freqs);
  free(m_phs);
  free(m_bws);
  delete m_modulators;
  delete m_topology;
  for (int i = 0; i < (int) m_oscBanks.size(); i++) {
    if (m_oscBanks[i] != 0) {
      delete m_oscBanks[i];
    }
  }
}

void Synth::setProperties(int numOutChnls, int numOscillators, int bufferSize)
{
  m_numOutChnls = numOutChnls;
  m_numOscillators = numOscillators;
  m_bufferSize = bufferSize;
  m_numControlBands = 25;

  if (m_amps != 0) {
    free(m_amps);
  }
  m_amps = (double *) calloc(m_numOscillators, sizeof(double));
  if (m_freqs != 0) {
    free(m_freqs);
  }
  m_freqs = (double *) calloc(m_numOscillators, sizeof(double));
  if (m_phs != 0) {
    free(m_phs);
  }
  m_phs = (double *) calloc(m_numOscillators, sizeof(double));
  if (m_bws != 0) {
    free(m_bws);
  }
  m_bws = (double *) calloc(m_numOscillators, sizeof(double));

  if (m_modulators != 0) {
    delete m_modulators;
  }
  std::vector<double> bands;
  // By default use Bark Scale
  // Values from:  https://ccrma.stanford.edu/~jos/bbt/Bark_Frequency_Scale.html
  double bandFrequencies[] = {0,50,150,250,350,450,570,700,840,1000,
                           1170,1370,1600,1850,2150,2500,2900,3400,4000,
                           4800,5800,7000,8500,10500,13500, 22050};
  bands.assign(bandFrequencies,bandFrequencies+26);   // assigning from array.
  m_modulators = new Modulators(m_numOutChnls, bands,
                                bufferSize);
  m_modulators->setMode(BAND_LINEAR);

  if (m_topology != 0) {
    delete m_topology;
  }
  m_topology = new Topology(m_numOutChnls);
  for (int i = 0; i < (int) m_oscBanks.size(); i++) {
    delete m_oscBanks[i];
  }
  m_oscBanks.resize(m_numOutChnls);
  for (int i = 0; i < m_numOutChnls; i++) {
    m_oscBanks[i] = new OscillatorBank(numOscillators, m_modulators,
                                       bufferSize, m_topology->getSpeaker(i),
                                       m_numControlBands);
  }
  memset(m_amps, 0, m_numOscillators * sizeof(double));
  *m_freqs = -1; // All tracks off by default
}

int Synth::fillOutputBuffer(double *outBufs)
{
  double *curBufPos = outBufs;
  int ret = 0;
  m_modulators->fillModBuffer();
  for (int i = 0; i < m_numOutChnls; i++) {
    for (int j = 0; j < m_bufferSize; j++) {
      if (i == 0) {
        ret = fillPathsFrame(0); // Paths from input channel 0 only once per buffer
      }
      curBufPos[j*m_numOutChnls + i] = m_oscBanks[i]->next(m_freqs, m_amps, m_bws,
                                                           m_pmDepth, m_amDepth);
      if (i == m_numOutChnls - 1) { // Only after last channel
        m_modulators->nextPosition();
      }
      m_elapsedSamples++;
    }
    if (i != m_numOutChnls - 1) { // Reset elapsed samples for each channel except the last one
      m_elapsedSamples -= m_bufferSize;
    }
  }
  return ret;
}

/// \todo Implement multiple input channels
int Synth::fillOutputBufferInterleaved(double *outBufs)
{
  int ret = 0;
  double *curBufPos = outBufs;
  m_modulators->fillModBuffer();
  for (int j = 0; j < m_bufferSize; j++) {
    ret = fillPathsFrame(0); // Paths from input channel 0
    for (int i = 0; i < m_numOutChnls; i++) {
      *curBufPos = m_oscBanks[i]->next(m_freqs, m_amps, m_bws,
                                       m_pmDepth, m_amDepth);
      curBufPos++;
    }
    m_modulators->nextPosition();
    m_elapsedSamples++;
  }
  return ret;
}

void Synth::setAmModulationDepth(double amDepth)
{
  m_amDepth = amDepth;
}

void Synth::setPmModulationDepth(double pmDepth)
{
  m_pmDepth = pmDepth;
}
