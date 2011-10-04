/**
\author Andres Cabrera
*/

#include <cassert>
#include <iostream>
#include "modulators.h"

Modulators::Modulators(int numChannels,std::vector<double> &bands)
{
	m_numChannels = numChannels;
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
			m_pmsplines[i][j].setMaxJump(1);
			m_pmsplines[i][j].setMinJump(0);
		}
	}
	// Number of streams is number of channels + 1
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
			m_AmpModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
			m_PhaseModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
			m_BwModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
			m_bwfilters[i][j] = new LPFilter();
		}
	}
	m_streamMatrix.resize(m_numChannels);
	for (int i = 0; i < m_numChannels; i++) {
		m_streamMatrix[i].resize(m_numChannels + 1);
		for (int j = 0; j < m_numChannels + 1; j++) {
			if (i == j) {
				m_streamMatrix[i][j] = 1.0;
			}
			else {
				m_streamMatrix[i][j] = 0.0;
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

void Modulators::setAmAmount(std::vector<ModBreakPoint> breakpoints)
{
	m_amAmount = ModAmount(breakpoints);
}

void Modulators::setPmAmount(std::vector<ModBreakPoint> breakpoints)
{
	m_pmAmount = ModAmount(breakpoints);
}

void Modulators::setStreamMatrix(std::vector<std::vector<double> > &matrix)
{
	m_streamMatrix = matrix;
}

void Modulators::resetPosition()
{
	m_position = 0;
}

void Modulators::nextPosition()
{
	m_position++;
	assert(m_position <= SP_MAX_MOD_BUFFER);
}

MODSAMPLE Modulators::getModulation(int channel, double frequency)
{
	Ratios r = m_frequencyBands.getRatios(frequency);
	assert(r.lowerIndex < m_numBands);
	MODSAMPLE modul;
	modul.pm = 0.0;
	modul.am = 0.0;
	for (int stream = 0; stream < m_numChannels + 1; stream++) {
		double amount = m_streamMatrix[channel][stream];
		if (amount != 0) {
			// FIXME this consumes a lot, so change the data structures!
			modul.pm = m_PhaseModulationBlocks[stream][r.lowerIndex][m_position] * r.lowerCoefficient;
			modul.pm += m_PhaseModulationBlocks[stream][r.lowerIndex + 1][m_position] * r.upperCoefficient;
			modul.am = m_AmpModulationBlocks[stream][r.lowerIndex][m_position] * r.lowerCoefficient;
			modul.am += m_AmpModulationBlocks[stream][r.lowerIndex + 1][m_position] * r.upperCoefficient;
			//  mod.bw = m_BwModulationBlocks[channel][r.lowerIndex][m_counter] * r.lowerCoefficient;
			//  mod.bw += m_BwModulationBlocks[channel][r.lowerIndex + 1][m_counter] * r.upperCoefficient;
			modul.pm *= amount;
			modul.am *= amount;
		}
	}
	return modul;
}

int Modulators::fillModBuffer(int bufferSize)
{
	m_position = 0;
	for (int stream = 0; stream < m_numChannels + 1; stream++) {
		for (int band = 0; band < m_numBands; band++) {
			double *pm = m_PhaseModulationBlocks[stream][band];
			double *am = m_AmpModulationBlocks[stream][band];
			//      double *bw = m_BwModulationBlocks[chan][band];
			for (int i = 0; i < bufferSize; i++) {
				double nextPmMod = m_pmsplines[stream][band].next();
				pm[i] = nextPmMod;
				am[i] = m_amsplines[stream][band].next();
				//        *bw++ = m_bwfilters[chan][band]->next(m_noiseStreams[chan][band].next());
			}
		}
	}
	return 0;
}

void Modulators::setMaxJump(double max)
{
	if (max < 0) {
		std::cerr << "Modulators::setMaxJump invalid value" << std::endl;
		return;
	}
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_pmsplines[i][j].setMaxJump(max);
			m_amsplines[i][j].setMaxJump(max);
		}
	}
}

void Modulators::setMinJump(double min)
{
	if (min < 0) {
		std::cerr << "Modulators::setMinJump invalid value" << std::endl;
		return;
	}
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_pmsplines[i][j].setMinJump(min);
			m_amsplines[i][j].setMinJump(min);
		}
	}
}

void Modulators::setNumPoints(int points)
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_pmsplines[i][j].setNumPoints(points);
			m_amsplines[i][j].setNumPoints(points);
		}
	}
}

