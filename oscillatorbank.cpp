/**
\todo For efficiency: Oscillators should read a table and then interpolat instead of using the sine function.
\todo For efficiency: How can control blocks be established to reduce computation
*/

#include <cmath>
#include <cassert>
#include <iostream>

#include "oscillatorbank.h"
#include "topology.h"

OscillatorBank::OscillatorBank(int numOscillators, Modulators *modulators,
                               int bufferSize,
                               Speaker *speaker, int numControlBands)
{
  m_modulators = modulators;
  m_speaker = speaker;
  m_bufferSize = bufferSize;
  m_bank.resize(numOscillators);
  m_pmAmount.resize(numOscillators);
  m_amAmount.resize(numOscillators);
  for (int i = 0; i < numOscillators; i++) {
    m_pmAmount[i].resize(numControlBands);
    m_amAmount[i].resize(numControlBands);
  }
  m_pmframe = (double *) calloc(numOscillators, sizeof(double));
  m_amframe = (double *) calloc(numOscillators, sizeof(double));
//  m_bwframe = (double *) calloc(numOscillators, sizeof(double));
  m_table = (double *) calloc(OSCILLATOR_TABLE_SIZE + 1, sizeof(double));
  for (int i = 0; i < OSCILLATOR_TABLE_SIZE + 1; i++) {
    m_table[i] = sin(2.0 * M_PI * i / (double) OSCILLATOR_TABLE_SIZE);
  }
  for (unsigned int i = 0; i < m_bank.size(); i++) {
    m_bank[i].setTable(m_table);
  }
}

OscillatorBank::~OscillatorBank()
{
  free(m_pmframe);
  free(m_amframe);
//  free(m_bwframe);
  free(m_table);
}

void OscillatorBank::setParameters(double &globalAmCC,
                   double &neighborAmCC,
                   double &globalPmCC,
                   double &neighborPmCC) {
  m_globalAmCc = globalAmCC;
  m_neighborAmCc = neighborAmCC;
  m_globalPmCc = globalPmCC;
  m_neighborPmCc = neighborPmCC;
}

/// \todo implement amplitude modulation
double OscillatorBank::next(double *freqs, double *amps, double *bws,
                            double pmDepth, double amDepth)
{
  if (!m_speaker->active) {
    return 0.0;
  }
  double out = 0.0;
  double amod = 1.0;
  double *freq = freqs;
  double *amp = amps;
  double *bw = bws;
  double *phmod = m_pmframe;  // This is where the frame will be stored
  double *ampmod = m_amframe;
//  double *bwmod = m_bwframe;
  m_modulators->fillModulationFrame(m_speaker->index, phmod, ampmod, freqs);
//  std::cerr << "OscillatorBank::next "<< std::endl;
  for (unsigned int i = 0; i < m_bank.size() ; i++) {
    if (*freq == -1) {
      break;
    }
    else if (*freq > 0) {
//      amod = sqrt( 1.0 - (*bw) ) + ( (*ampmod) * sqrt( 2.0 * (*bw ) ) );  // sqrt is very expensive!
//      amod = 1 + *ampmod + (*bw);
      out += m_bank[i].next(*freq, phmod[i]*pmDepth, (*amp)*amod);
//      out += m_bank[i].next(*freq, (*phmod)*pmDepth, (*amp)*amod);
    }
    ++freq;
    ++amp;
    ++bw;
//    ++phmod;
    ++ampmod;
  }
  return out;
}


//int OscillatorBank::fillBuffer(int channel, double *buffer, int nsamps, BreakPoint *breakPoints)
//{
//  double amod;
//  while (nsamps--  > 0) {
//    int numPartials = breakPoints->numPartials;
//    for (unsigned int i = 0; i < numPartials ; i++) {
//      double freq = breakPoints->freq[i];
//      double amp = breakPoints->amp[i];
//      double phmod = breakPoints->phs[i];
//      double bw = breakPoints->bw[i];
//      if (freq < 0) {
//        break;
//      }
//      else if (freq > 0) {
////        amod = sqrt( 1.0 - bw ) + ( (*ampmod) * sqrt( 2.0 * bw ) );  // sqrt is very expensive!
////              amod = 1 + *ampmod + (*bw);
//////        out += m_bank[i].next(freq, phmod, amp*amod);
//        *buffer += m_bank[i].next(freq, phmod, amp);
//      }
//    }
//    buffer++;
//  }
//  return 0;
//}
