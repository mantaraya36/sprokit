
#include "synth.h"
#include "modulators.h"
#include "rtpartial.h"
#include "topology.h"
#include <cstring>


Synth::Synth(int numOutChnls, int numOscillators, int bufferSize,
             double sampleRate) :
    /*m_amps(0), m_freqs(0), m_phs(0), m_bws(0),*/ m_modulators(0), m_topology(0)
{
  m_elapsedSamples = 0;
  //  m_numPartials = numOscillators;
  m_partialCollection = new PartialCollection;
  m_partialCollection->partialsHead = NULL;  // Should move this to the PartialCollection constructor
  setProperties(numOutChnls, numOscillators, bufferSize, sampleRate);
  m_table = (double *) calloc(OSCILLATOR_TABLE_SIZE + 1, sizeof(double));
  for (int i = 0; i < OSCILLATOR_TABLE_SIZE + 1; i++) {
    m_table[i] = sin(2.0 * M_PI * i / (double) OSCILLATOR_TABLE_SIZE);
  }
}

Synth::~Synth()
{
//  free(m_amps);
//  free(m_freqs);
//  free(m_phs);
//  free(m_bws);
  delete m_partialCollection;
  delete m_modulators;
  delete m_topology;
  free(m_table);
}

void Synth::setProperties(int numOutChnls, int numOscillators, int bufferSize,
                          double sampleRate)
{
  m_sampleRate = sampleRate;
  m_numOutChnls = numOutChnls;
  m_numOscillators = numOscillators;
  m_bufferSize = bufferSize;
  m_numControlBands = 25;
  m_maxPartials = 1024;
  double attTime = 0.01;
  m_partialCollection->partialSet.resize(m_numOscillators);
  for (int i = 0; i < m_numOscillators; i++) {
    Oscillator *oscils = (Oscillator *) calloc(m_numOutChnls,
                                              sizeof(Oscillator));
    for (int j = 0; j < m_numOutChnls; j++) {
      oscils[j] = Oscillator(sampleRate);
      oscils[j].setTable(m_table);
    }
    m_partialCollection->partialSet[i].m_oscillators = oscils;
  }
  for (int i = 0; i < m_maxPartials; i++) {
    m_partialCollection->partialSet[i].configure(m_sampleRate, 16, attTime);
  }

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
}

int Synth::fillOutputBuffers(double **outBufs)
{
  int ret = 0;
  m_modulators->fillModBuffer();
  PartialNode *p = m_partialCollection->partialsHead;
  while (p != 0) {
    for (int j = 0; j < m_bufferSize; j++) {
      RtBreakPoint bp = p->partial->next(m_elapsedSamples);
      m_modulators->nextPosition();
      for (int i = 0; i < m_numOutChnls; i++) {
        if (j == 0) { // Clear the buffers on first pass
          memset(outBufs[i], 0, m_bufferSize * sizeof(double));
        }
        MODSAMPLE mod = m_modulators->getModulation(i, bp.frequency());
        outBufs[i][j] += p->partial->m_oscillators[i].next(bp.frequency() + mod.pm, bp.phase(), bp.amplitude());
      }
      m_elapsedSamples++;
    }
    p = p->next;
  }
  return ret;
}

/// \todo what to do with the phase value from the analysis?
/// \todo Implement multiple input channels
int Synth::fillOutputBufferInterleaved(double *outBuf)
{
  int ret = 0;
  m_modulators->fillModBuffer();
  PartialNode *p = m_partialCollection->partialsHead;
  memset(outBuf, 0, m_numOutChnls * m_bufferSize * sizeof(double));
  while (p != 0) {
    if (p->partial->hasFinished()) {
      p = p->next;
      continue;
    }
    m_modulators->resetPosition();
    for (int j = 0; j < m_bufferSize; j++) {
      RtBreakPoint bp = p->partial->next(m_elapsedSamples);
      for (int i = 0; i < m_numOutChnls; i++) {
        MODSAMPLE mod = m_modulators->getModulation(i, bp.frequency());
        outBuf[(j*m_numOutChnls) + i ]
            += p->partial->m_oscillators[i].next(bp.frequency(), mod.pm, bp.amplitude());
//        outBuf[(j*m_numOutChnls) + i ]
//            += p->partial->m_oscillators[i].next(bp.frequency(), bp.phase() + mod.pm, bp.amplitude());
      }
      m_modulators->nextPosition();
      m_elapsedSamples++;
    }
    m_elapsedSamples -= m_bufferSize;
    p = p->next;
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

void Synth::setMix(double mix)
{
  m_mix = mix;
}
