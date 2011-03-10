/**
\author Andres Cabrera
\todo How to optimize oscillator when bw = 0 (no modulation). Loris can do this because the oscillator knows the bw.
*/

#define _USE_MATH_DEFINES
#include <cmath>
#include <cassert>
#include <cstdlib>

#include "oscillator.h"

Oscillator::Oscillator(double sampleRate, double initialFreq, double initialAmp)
{
  m_samplePeriod = 1.0/sampleRate;
  m_currentPhase = 0;
  m_phaseOffset = 0;
  m_phaseSkip = 2 * M_PI * m_samplePeriod * initialFreq;
  m_amplitude = initialAmp;
  m_out = 0;
  m_tableSize = 4096;
  m_table = (double *) calloc(m_tableSize + 1, sizeof(double));
  for (int i = 0; i < m_tableSize + 1; i++) {
    m_table[i] = sin(2 * M_PI * i / m_tableSize);
  }
}

Oscillator::~Oscillator()
{
//  free(m_table);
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

/// \todo Finish implementing table lookup oscillator
double Oscillator::next(double frequency, double phaseOffset, double amplitude)
{
  assert(frequency > 0 && m_currentPhase >= 0);
  m_amplitude = amplitude;
  m_phaseOffset = phaseOffset;
  m_phaseSkip = 2 * M_PI * m_samplePeriod * frequency;
//  m_phaseSkip = frequency / m_tableSize;
  if (m_phaseSkip > 0.0) {
    m_currentPhase += m_phaseSkip;
    m_out = m_amplitude * sin(m_currentPhase + m_phaseOffset);
//    while (m_currentPhase > m_tableSize) {
//      m_currentPhase = m_currentPhase - m_tableSize;
//    }
//    m_out = m_table[(int) (m_currentPhase * m_tableSize)];
  }
  return m_out;
}
