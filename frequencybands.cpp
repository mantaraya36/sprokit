
#include "frequencybands.h"

#include <cassert>

FrequencyBands::FrequencyBands()
{
}

Ratios FrequencyBands::getRatios(double frequency)
{
	assert(frequency >= 0 && frequency < 22050);
	Ratios rat;
	int i = 0;
	int sizeBands = (int) m_bands.size();
	while (i < sizeBands) {
		i++;
		if (frequency < m_bands[i]) { break;}
	}
	rat.lowerIndex = i-1;
	if (m_mode == BAND_LINEAR) {
		double separation = m_bands[rat.lowerIndex + 1] - m_bands[rat.lowerIndex];
		rat.upperCoefficient = (frequency - m_bands[rat.lowerIndex])/separation;
		rat.lowerCoefficient = 1 - rat.upperCoefficient;
	}
	else if (m_mode == BAND_EXPONENTIAL) {
		assert(false);
		/** \todo Implement BAND_EXPONENTIAL mode
		  */
	}
	else if (m_mode == BAND_GAUSSIAN) {
		assert(false);
		/** \todo Implement BAND_GAUSSIAN mode
		  */
	}
	return rat;
}

int FrequencyBands::getFrequency(int index)
{
	assert(index >= 0 && index < (int) m_bands.size());
	return m_bands[index];
}
