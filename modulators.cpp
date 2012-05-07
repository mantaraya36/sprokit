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

	m_frequencyBands.setBands(bands);
	m_numBands = bands.size();

	// Plus one to allow for the global stream which is used
	// to control global CC
	m_fmsplines.resize(m_numChannels + 1);
	m_amsplines.resize(m_numChannels + 1);
	m_bwsplines.resize(m_numChannels + 1);
	for (int i = 0; i < m_numChannels + 1; i++) {
		m_amsplines[i].resize(m_numBands);
		m_fmsplines[i].resize(m_numBands);
		m_bwsplines[i].resize(m_numBands);
		for (int j = 0; j < m_numBands; j++) {
			m_amsplines[i][j].setNumPoints(512);
			m_amsplines[i][j].setMaxJump(1);
			m_amsplines[i][j].randomizeStart();
			m_fmsplines[i][j].setNumPoints(512);
			m_fmsplines[i][j].setMaxJump(1);
			m_fmsplines[i][j].randomizeStart();
			m_bwsplines[i][j].setNumPoints(512);
			m_bwsplines[i][j].setMaxJump(1);
			m_bwsplines[i][j].randomizeStart();
		}
	}
	// Number of streams is number of channels + 1
	m_FreqModulationBlocks.resize(m_numChannels + 1);
	m_AmpModulationBlocks.resize(m_numChannels + 1);
	m_BwModulationBlocks.resize(m_numChannels + 1);
	for (int i = 0; i < m_numChannels + 1; i++) {
		m_FreqModulationBlocks[i].resize(m_numBands);
		m_AmpModulationBlocks[i].resize(m_numBands);
		m_BwModulationBlocks[i].resize(m_numBands);
		for (int j = 0; j < m_numBands; j++) {
			m_AmpModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
			m_FreqModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
			m_BwModulationBlocks[i][j] = (double *) calloc(SP_MAX_MOD_BUFFER, sizeof(double));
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

#ifdef USE_NOISE_FOR_BW
	static const double Gain = 4.663939184e+04;
	static const double ExtraScaling = 6.;
	static const double MaCoefs[] = { 1., 3., 3., 1. };
	static const double ArCoefs[] = { 1., -2.9258684252, 2.8580608586, -0.9320209046 };
	m_filters.resize(m_numChannels + 1);
	for (int i = 0; i < m_numChannels + 1; i++) {
		m_filters.push_back(Loris::Filter(MaCoefs, MaCoefs + 4, ArCoefs, ArCoefs + 4, ExtraScaling/Gain ));
	}
	int seed = 0;
//	m_mt = new std::tr1::variate_generator< std::tr1::mt19937, std::tr1::normal_distribution<> >
//			( std::tr1::mt19937(seed), std::tr1::normal_distribution<>(0) );
	m_mt = new std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> >
			( std::tr1::mt19937(seed), std::tr1::uniform_real<>(-1,1) );
#endif

	fillModBuffer(10); // Just to make sure all modulators start out at a different point than 0!
}

Modulators::~Modulators()
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			free(m_AmpModulationBlocks[i][j]);
			free(m_FreqModulationBlocks[i][j]);
			free(m_BwModulationBlocks[i][j]);
		}
	}
#ifdef USE_NOISE_FOR_BW
	delete m_mt;
#endif
}

void Modulators::setDecorrelation(double decorrelation)
{
	m_decorrelation = decorrelation;
}

std::vector<std::vector<double> > Modulators::getStreamMatrix()
{
	return m_streamMatrix;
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
	modul.fm = 0.0;
	modul.am = 0.0;
	modul.bw = 0.0;
	if (m_decorrelation < 0) { // Use full matrix
		for (int stream = 0; stream < m_numChannels + 1; stream++) {
			double amount = m_streamMatrix[channel][stream];
			if (amount != 0) {
				// FIXME this consumes a lot, so change the data structures!
				double fmod = (m_FreqModulationBlocks[stream][r.lowerIndex][m_position] * r.lowerCoefficient)
						+ (m_FreqModulationBlocks[stream][r.lowerIndex + 1][m_position] * r.upperCoefficient);
				double amod = (m_AmpModulationBlocks[channel][r.lowerIndex][m_position] * r.lowerCoefficient)
						+ (m_AmpModulationBlocks[channel][r.lowerIndex + 1][m_position] * r.upperCoefficient);
				double bmod = (m_BwModulationBlocks[channel][r.lowerIndex][m_position] * r.lowerCoefficient)
						+ (m_BwModulationBlocks[channel][r.lowerIndex + 1][m_position] * r.upperCoefficient);

				modul.fm += fmod * amount;
				modul.am += amod * amount;
				modul.bw += bmod * amount;
			}
		}
	} else {  // Only mix one stream with global stream
		double fmod =  (m_FreqModulationBlocks[channel][r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_FreqModulationBlocks[channel][r.lowerIndex + 1][m_position] * r.upperCoefficient);
		double fmod2 =  (m_FreqModulationBlocks.back()[r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_FreqModulationBlocks.back()[r.lowerIndex + 1][m_position] * r.upperCoefficient);
		modul.fm = fmod*m_decorrelation + fmod2 * (1-m_decorrelation);

		double amod = (m_AmpModulationBlocks[channel][r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_AmpModulationBlocks[channel][r.lowerIndex + 1][m_position] * r.upperCoefficient);
		double amod2 = (m_AmpModulationBlocks.back()[r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_AmpModulationBlocks.back()[r.lowerIndex + 1][m_position] * r.upperCoefficient);
		modul.am = amod*m_decorrelation + amod2 * (1-m_decorrelation);

		double bmod = (m_BwModulationBlocks[channel][r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_BwModulationBlocks[channel][r.lowerIndex + 1][m_position] * r.upperCoefficient);
		double bmod2 = (m_BwModulationBlocks.back()[r.lowerIndex][m_position] * r.lowerCoefficient)
				+ (m_BwModulationBlocks.back()[r.lowerIndex + 1][m_position] * r.upperCoefficient);
		modul.bw = bmod*m_decorrelation + bmod2*(1-m_decorrelation);

	}
	return modul;
}

int Modulators::fillModBuffer(int bufferSize)
{
	m_position = 0;
	for (int stream = 0; stream < m_numChannels + 1; stream++) {
		for (int band = 0; band < m_numBands; band++) {
			double *pm = m_FreqModulationBlocks[stream][band];
			double *am = m_AmpModulationBlocks[stream][band];
			double *bw = m_BwModulationBlocks[stream][band];
			for (int i = 0; i < bufferSize; i++) {
				double nextPmMod = m_fmsplines[stream][band].next();
				pm[i] = nextPmMod;
				am[i] = m_amsplines[stream][band].next();
#ifndef USE_NOISE_FOR_BW
				bw[i] = m_bwsplines[stream][band].next();
#endif
			}
		}
	}
#ifdef USE_NOISE_FOR_BW
	for (int stream = 0; stream < m_numChannels + 1; stream++) {
		for (int i = 0; i < bufferSize; i++) {
			double value = m_filters[stream].apply((*m_mt)());
			for (int band = 0; band < m_numBands; band++) {
				double *bw = m_BwModulationBlocks[stream][band];
				bw[i] = value; // The same for all bands!
			}
		}
	}
#endif
	return 0;
}

void Modulators::setFmMaxJump(double max)
{
	if (max < 0) {
		std::cerr << "Modulators::setMaxJump invalid value" << std::endl;
		return;
	}
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_fmsplines[i][j].setMaxJump(max);
		}
	}
}

void Modulators::setFmNumPoints(int points)
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_fmsplines[i][j].setNumPoints(points);
		}
	}
}

void Modulators::setAmMaxJump(double max)
{
	if (max < 0) {
		std::cerr << "Modulators::setMaxJump invalid value" << std::endl;
		return;
	}
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_amsplines[i][j].setMaxJump(max);
		}
	}
}

void Modulators::setAmNumPoints(int points)
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			m_amsplines[i][j].setNumPoints(points);
		}
	}
}

void Modulators::setNoiseBandwidthHz(double bwhz, double sampleRate)
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands; j++) {
			double bw = bwhz;
			int points = (int) (sampleRate/bw);
			if (points <= 0) {
				points = 1;
			}
			m_bwsplines[i][j].setNumPoints(points);
		}
	}
}

void Modulators::setNoiseBandwidth(double bwfactor, double sampleRate)
{
	for (int i = 0; i < m_numChannels + 1; i++) {
		for (int j = 0; j < m_numBands - 1; j++) {
			double bw = m_frequencyBands.getFrequency(j + 1);
			int points = (int) (2*bwfactor*sampleRate/bw);
			if (points <= 0) {
				points = 1;
			}
			m_bwsplines[i][j].setNumPoints(points);
		}
		double bw = m_frequencyBands.getFrequency(m_numBands - 1);
		int points = (int) (2*bwfactor*sampleRate/bw);
		if (points <= 0) {
			points = 1;
		}
		m_bwsplines[i][m_numBands - 1].setNumPoints(points);
	}
}

