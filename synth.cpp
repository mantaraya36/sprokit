
#include "synth.h"
#include "modulators.h"
#include "rtpartial.h"
#include "topology.h"
#include <cstring>
#include <iostream>


Synth::Synth(int numOutChnls, int numOscillators, int bufferSize,
             double sampleRate) :
    /*m_amps(0), m_freqs(0), m_phs(0), m_bws(0),*/ m_modulators(0), m_topology(0)
{
  m_elapsedSamples = 0;
  m_chanbufs = 0;
  m_numPartialBreakpoints = 64;
  //  m_numPartials = numOscillators;
  m_partialCollection = new PartialCollection;
  m_partialCollection->partialsHead = NULL;  // Should move this to the PartialCollection constructor
  m_partialCollection->partialCount = 0;
  setProperties(numOutChnls, numOscillators, bufferSize, sampleRate);
  m_table = (double *) calloc(OSCILLATOR_TABLE_SIZE + 1, sizeof(double));
  for (int i = 0; i < OSCILLATOR_TABLE_SIZE + 1; i++) {
    m_table[i] = sin(2.0 * M_PI * i / (double) OSCILLATOR_TABLE_SIZE);
  }
}

Synth::~Synth()
{
  delete m_partialCollection;
  delete m_modulators;
  delete m_topology;
  free(m_table);
  for (int i = 0; i < SP_MAX_IN; i++) {
    free (m_chanbufs[i]);
  }
  free(m_chanbufs);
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
  double attTime = 0.001; // This is the default for Loris
  double closeTime = 0.001; // This is the default for Loris
  if (m_chanbufs != 0) {
    for (int i = 0; i < SP_MAX_IN; i++) {
      free (m_chanbufs[i]);
    }
    free(m_chanbufs);
  }
  m_chanbufs = (double **) calloc(SP_MAX_IN, sizeof(double *));
  for (int i = 0; i < SP_MAX_IN; i++) {
    m_chanbufs[i] = (double *) calloc(bufferSize, sizeof(double));
  }
  m_partialCollection->freeNodes = new PartialNode;
  PartialNode * node = m_partialCollection->freeNodes;
  node->partial = new RtPartial;
  node->partial->configure(m_sampleRate,
                          m_numPartialBreakpoints,
                          attTime,
                          closeTime);
  for (int i = 0; i < m_maxPartials - 1; i++) {
    node->next = new PartialNode;
    node = node->next;
    node->partial = new RtPartial;
    node->partial->configure(m_sampleRate,
                            m_numPartialBreakpoints,
                            attTime,
                            closeTime);
  }
  node->next = NULL;
  node = m_partialCollection->freeNodes;
  // Shouldn't numOscillators and numPartials be one single variable?
  for (int i = 0; i < m_numOscillators; i++) {
    Oscillator *oscils = (Oscillator *) calloc(m_numOutChnls,
                                              sizeof(Oscillator));
    for (int j = 0; j < m_numOutChnls; j++) {
      oscils[j] = Oscillator(sampleRate);
      oscils[j].setTable(m_table);
    }
    node->partial->m_oscillators = oscils;
    node = node->next;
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
    int tempSamples = m_elapsedSamples;
    for (int j = 0; j < m_bufferSize; j++) {
      RtBreakPoint bp = p->partial->next(tempSamples);
      m_modulators->nextPosition();
      for (int i = 0; i < m_numOutChnls; i++) {
        if (j == 0) { // Clear the buffers on first pass
          memset(outBufs[i], 0, m_bufferSize * sizeof(double));
        }
        MODSAMPLE mod = m_modulators->getModulation(i, bp.frequency());
        double value = p->partial->m_oscillators[i].next(bp.frequency() + mod.pm,
                                                         bp.phase(), bp.amplitude());
        outBufs[i][j] += (value * m_mix);
      }
      tempSamples++;
    }
    p = p->next;
  }
  // Now mix in original signal and scale gain
  for (int j = 0; j < m_bufferSize; j++) {
    for (int i = 0; i < m_numOutChnls; i++) {
      /// \todo allow multiple channels
      outBufs[i][j] += m_chanbufs[0][j] * (1 - m_mix);
      outBufs[i][j] *= m_gain;
    }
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
  PartialNode *oldp = NULL;
  memset(outBuf, 0, m_numOutChnls * m_bufferSize * sizeof(double));
  while (p != 0) {

//    p->partial->printDebug();
    m_modulators->resetPosition();
    for (int j = 0; j < m_bufferSize; j++) {
      RtBreakPoint bp = p->partial->next(m_elapsedSamples + j);
      if (bp.amplitude() == 0) {
        m_modulators->nextPosition();
        continue;
      }
      for (int i = 0; i < m_numOutChnls; i++) {
        MODSAMPLE mod = m_modulators->getModulation(i, bp.frequency());
        double value = p->partial->m_oscillators[i].next(bp.frequency(),
                                                         mod.pm * m_pmDepth,
                                                         bp.amplitude() * (1 + (mod.am * m_amDepth)));
        outBuf[(j*m_numOutChnls) + i ] += (value * m_mix);
      }
      m_modulators->nextPosition();
    }
	if ( p->partial->hasFinished() ) {
		p->partial->reset();
		if (p == m_partialCollection->partialsHead) {
			PartialNode *node = m_partialCollection->freeNodes;
			m_partialCollection->freeNodes = p;
			m_partialCollection->partialsHead = p->next;
			p = p->next;
			m_partialCollection->freeNodes->next = node;
		}
		else {
			oldp->next = p->next;
			PartialNode *node = m_partialCollection->freeNodes;
			m_partialCollection->freeNodes = p;
			p = oldp->next;
			m_partialCollection->freeNodes->next = node;
		}
		continue;
	}
	oldp = p;
    p = p->next;
  }
  // Now mix in original signal
  for (int j = 0; j < m_bufferSize; j++) {
    for (int i = 0; i < m_numOutChnls; i++) {
      /// \todo allow multiple channels
      outBuf[(j*m_numOutChnls) + i ] += m_chanbufs[0][j] * (1 - m_mix);
      outBuf[(j*m_numOutChnls) + i ] *= m_gain;
    }
  }
  m_elapsedSamples += m_bufferSize;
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

void Synth::setGain(double gain)
{
	m_gain = gain;
}

void Synth::setMaxJump(double max)
{
	m_modulators->setMaxJump(max);
}

void Synth::setMinJump(double min)
{
	m_modulators->setMinJump(min);
}

void Synth::setRandomFrequency(double freq)
{
	m_modulators->setNumPoints(m_sampleRate/freq);
	std::cout << "Synth::setRandomFrequency set to" << std::endl;
}
