/**
\author Andres Cabrera
\todo How to optimize oscillator when bw = 0 (no modulation). Loris can do this because the oscillator knows the bw. Maybe check two consecutive values of phase offset and if they are the same it means no bw?
*/

#define _USE_MATH_DEFINES
#include <cmath>
#include <cassert>
#include <cstdlib>
#include <iostream>

#include "oscillator.h"

Oscillator::Oscillator(double sampleRate, double initialFreq)
{
  m_samplePeriod = 1.0/sampleRate;
  m_currentPhase = 0.0;
  m_phaseSkip = 2 * M_PI * m_samplePeriod * initialFreq;
  m_table = 0;
}

Oscillator::~Oscillator()
{
}

void Oscillator::setTable(double *table)
{
  m_table = table;
}

void Oscillator::setPhase(double phase)
{
  assert(phase >= 0 && phase <= 2.0 *M_PI);
#ifdef OSC_SINE_FUNC
  m_currentPhase = phase;
#else
  m_currentPhase = phase * OSCILLATOR_TABLE_SIZE / (2.0 * M_PI);
#endif
}

int Oscillator::fillBuffer(double *output, int size,
                           double frequency, double phaseOffset, double amplitude)
{
  while (size-- > 0) {
    *output = next(frequency, phaseOffset, amplitude);
    output++;
  }
  return 0;
}

/// \todo Some frequencies are appearing above Nyquist... Why???
double Oscillator::next(double frequency, double phaseOffset, double amplitude)
{
  assert(frequency > 0 && frequency < 1.0/(m_samplePeriod * 2.0) && m_currentPhase >= 0);
//  assert(phaseOffset == 0);
  double out;
#ifdef OSC_SINE_FUNC
  out = amplitude * sin(m_currentPhase + (phaseOffset * 2 * 3.14159);
  m_phaseSkip = 2 * M_PI * m_samplePeriod * frequency;
#else
  assert(m_table != 0);
  double frac, delta, offset;
  int ibase,inext;
  if (frequency != m_lastFrequency) {  // Maybe this occurs too often to make this check inefficient?
    m_phaseSkip = OSCILLATOR_TABLE_SIZE * frequency * m_samplePeriod;
    m_lastFrequency = frequency;
  }
  offset = phaseOffset * OSCILLATOR_TABLE_SIZE;
//  std::cerr << "Oscillator::next " << frequency << "--" << offset << std::endl;
  ibase = (int) (m_currentPhase + offset);
  frac = m_currentPhase + offset - ibase;
  while (ibase >= OSCILLATOR_TABLE_SIZE) {
    ibase -= OSCILLATOR_TABLE_SIZE;
  }
  while (ibase < 0) {
    ibase += OSCILLATOR_TABLE_SIZE;
  }
  inext = ibase + 1; // There should always be a guard point for the last value.
  delta = m_table[inext] - m_table[ibase];
  out = amplitude * (m_table[ibase] + (frac * delta));
#endif
  m_currentPhase += m_phaseSkip;
  while (m_currentPhase > OSCILLATOR_TABLE_SIZE) {
    m_currentPhase -= OSCILLATOR_TABLE_SIZE;
  }
  while (m_currentPhase < 0) {
    m_currentPhase += OSCILLATOR_TABLE_SIZE;
  }
  out = phaseOffset;
  return out;
}
