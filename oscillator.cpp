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

#ifdef OSC_SINE_FUNC
	m_currentPhase = 2 * M_PI * rand()/(double)RAND_MAX;
	m_phaseSkip = 2 * M_PI * m_samplePeriod * initialFreq;
#else
	m_table = 0;
	m_old = 0.0;
#endif
}

Oscillator::~Oscillator()
{
}

void Oscillator::setTable(double *table)
{
	m_table = table;
}

void Oscillator::setCurrentPhase(double phase)
{
	assert(phase >= 0 && phase <= 2.0 *M_PI);
#ifdef OSC_SINE_FUNC
	m_currentPhase = phase + (2 * M_PI * rand()/(double)RAND_MAX);
	if (m_currentPhase > 2 * M_PI) {
		m_currentPhase -= 2 * M_PI;
	}
#else
	m_currentPhase = phase * OSCILLATOR_TABLE_SIZE / (2.0 * M_PI);
	double a = rand()/(double) RAND_MAX;
	m_currentPhase += OSCILLATOR_TABLE_SIZE * (rand()/(double)RAND_MAX);
	if (m_currentPhase >= OSCILLATOR_TABLE_SIZE) {
		m_currentPhase -= OSCILLATOR_TABLE_SIZE;
	}
	else if (m_currentPhase < 0) {
		m_currentPhase += OSCILLATOR_TABLE_SIZE;
	}
#endif
}

double Oscillator::next(double frequency, double amplitude)
{
//	assert(frequency >= 0 && frequency < 1.0/(m_samplePeriod * 2.0) && m_currentPhase >= 0);
	assert(m_currentPhase >= 0);
	if (frequency > 20000) {
		frequency =  20000;
	} else if (frequency < 30) {
		frequency = 30;
	}
	//  assert(phaseOffset == 0);
	double out;
#ifdef OSC_SINE_FUNC
	out = amplitude * sin(m_currentPhase + phaseOffset);
	m_phaseSkip = 2 * M_PI * m_samplePeriod * frequency;
#else
	assert(m_table != 0);
	double frac, delta;
	int ibase,inext;
	m_phaseSkip = OSCILLATOR_TABLE_SIZE * frequency * m_samplePeriod;
	//  std::cerr << "Oscillator::next " << frequency << "--" << offset << std::endl;
	ibase = (int) (m_currentPhase);  // Integer index
	frac = m_currentPhase - ibase; // Fraction for interpolation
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
	//  assert (fabs(m_old-out) < 0.1);
	m_old = out;
	return out;
}
