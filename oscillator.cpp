/**
\author Andres Cabrera
\todo How to optimize oscillator when bw = 0 (no modulation). Loris can do this because the oscillator knows the bw. Maybe check two consecutive values of phase offset and if they are the same it means no bw?
*/

#define _USE_MATH_DEFINES
#include <cmath>
#include <cassert>
#include <cstdlib>

#include "oscillator.h"
#define OSC_SINE_FUNC

#ifndef OSC_SINE_FUNC
/// Table for oscillator. Static to have the oscillators share the table
extern double *m_table = 0;
#endif

Oscillator::Oscillator(double sampleRate, double initialFreq)
{
  m_samplePeriod = 1.0/sampleRate;
  m_currentPhase = 0.0;
  m_phaseSkip = 2 * M_PI * m_samplePeriod * initialFreq;
#ifndef OSC_SINE_FUNC
  if (m_table == 0) {
    m_table = (double *) calloc(OSCILLATOR_TABLE_SIZE + 1, sizeof(double));
    for (int i = 0; i < OSCILLATOR_TABLE_SIZE + 1; i++) {
      m_table[i] = sin(2.0 * M_PI * i / (double) OSCILLATOR_TABLE_SIZE);
    }
  }
#endif
}

Oscillator::~Oscillator()
{
#ifndef OSC_SINE_FUNC
  if (m_table != 0) {
    free(m_table);
    m_table = 0;
  }
#endif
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

double Oscillator::next(double frequency, double phaseOffset, double amplitude)
{
  assert(frequency > 0 && frequency < 1.0/(m_samplePeriod *2.0) && m_currentPhase >= 0);
  double out;
#ifdef OSC_SINE_FUNC
  out = amplitude * sin(m_currentPhase + phaseOffset);
  m_phaseSkip = 2 * M_PI * m_samplePeriod * frequency;
#else
  double frac, delta, offset;
  int ibase,inext;
  if (frequency != m_lastFrequency) {  // Maybe this occurs too often to make this check inefficient?
    m_phaseSkip = m_tableSize * frequency * m_samplePeriod;
    m_lastFrequency = frequency;
  }
  offset = phaseOffset * OSCILLATOR_TABLE_SIZE / (2.0 * M_PI);
  ibase = (int) (m_currentPhase + offset);
  inext = ibase + 1;
  if (inext > OSCILLATOR_TABLE_SIZE) {  // No need to use while because the frequency is garanteed not to exceed Nyquist
    inext -= OSCILLATOR_TABLE_SIZE;
  }
  frac = m_currentPhase + offset - ibase;
  delta = m_table[inext] - m_table[ibase];
  out = amplitude * (m_table[ibase] + (frac * delta));
#endif
  m_currentPhase += m_phaseSkip;
  if (m_currentPhase > OSCILLATOR_TABLE_SIZE) {  // No need to use while because the frequency is garanteed not to exceed Nyquist
    m_currentPhase -= OSCILLATOR_TABLE_SIZE;
  }
  return out;
}
