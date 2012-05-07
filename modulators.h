/**
\file modulators.h
\brief Hold the random modulators and can produce different streams for usage in the OscillatorBank class.

\author Andres Cabrera
*/

#ifndef MODULATORS_H
#define MODULATORS_H


#include <vector>
#include <cassert>
#include "randomspline.h"
#include "frequencybands.h"

//#define USE_NOISE_FOR_BW

#ifdef USE_NOISE_FOR_BW
#include "Loris/Filter.h"
#include <tr1/random>
#endif

#define SP_MAX_MOD_BUFFER 4096

typedef struct {
	double am;
	double fm;
	double bw;
} MODSAMPLE;

class Modulators
{
public:
	/** \brief Constructor
	  \param numChannels Number of output channels
	  \param bands Vector containing the control band centre frequency
	  \param bufferSize Processing buffer size
	*/
	Modulators(int numChannels, std::vector<double> &bands);
	~Modulators();

	/** \brief Set amount of decorrelation. A decorrelation of -1 means use full stream matrix */
	void setDecorrelation(double decorrelation);
	/** \brief Get the channel matrix m_channelMatrix  */
	std::vector<std::vector<double> > getStreamMatrix();
	/** \brief Set maximum jump between random breakpoints (Normalized) for frequency modulation for all bands */
	void setFmMaxJump(double max);
	/** \brief Set number of samples between random modulator breakpoints for frequency modulation */
	void setFmNumPoints(int points);
	/** \brief Set maximum jump between random breakpoints (Normalized) for amplitude modulation for all bands */
	void setAmMaxJump(double max);
	/** \brief Set number of samples between random modulator breakpoints for amplitude modulation */
	void setAmNumPoints(int points);
	/** \brief Set the cutoff frequency for the modulators as a fixed Hz value */
	void setNoiseBandwidthHz(double bwhz, double sampleRate);
	/** \brief Set the cutoff frequency for the modulators as a function of band frequency */
	void setNoiseBandwidth(double bw, double sampleRate);


	/** \brief Fill the modulation buffers for all streams for all the frequency bands of each stream. These buffers hold the random curves for modulation for each frequency band.
	  \retval returns 0 on success
	*/
	int fillModBuffer(int bufferSize);
	/** \brief Set the channel matrix m_channelMatrix, which maps streams to output channels
	  */
	void setStreamMatrix(std::vector<std::vector<double> > &matrix);
	/** \brief Reset read position counter. TO go through the modulator buffer once more
	  */
	void resetPosition();
	/** \brief Increment read position counter. Must be called after processing all channels with thier modulators, before going into the next sample
	  */
	void nextPosition();
	/** \brief Interpolate the amp and phase modulation value from two streams according to the control band frequencies and the input frequency, for the current position in the stream buffer
	  \param channel channel to calculate block for
	  \param frequency Input frequency
	  \retval returns a MODSAMPLE structure which contains the phase modulation, the amplitude modulation and the bandwidth modulation value for the current sample
	*/
	MODSAMPLE getModulation(int channel, double frequency);

private:

	/// Number of output channels
	int m_numChannels;
	/// Number of noise bands. Should always be equal to m_frequencyBands.size()
	int m_numBands;
	/// Position to read in curves buffer
	int m_position;
	/// vector containing a random jitter splines for amplitude modulation for all control bands of all channels
	std::vector<std::vector<RandomSpline > > m_amsplines;
	/// vector containing a random jitter splines for phase modulation for all control bands of all channels
	std::vector<std::vector<RandomSpline > > m_fmsplines;
	/// vector containing random bandwidth modulation curves for all control bands of all channels
	std::vector<std::vector<RandomSpline > > m_bwsplines;

	/// Amount of decorrelation. If -1 use stream matrix
	double m_decorrelation;
	/// 2D Matrix to store coefficients to relate modulators to channels
	/// Each row of the vector corresponds to a channel and contains the amount of each modulator to add into the total channel modulation
	/// Is a unity matrix by default (except for the global modulator which is 0, the matrix is not symmetrical...)
	std::vector<std::vector<double> > m_streamMatrix;

	FrequencyBands m_frequencyBands;
	/// Vector containing the phase modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
	std::vector<std::vector<double *> > m_FreqModulationBlocks;
	/// Vector containing the amp modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
	std::vector<std::vector<double *> > m_AmpModulationBlocks;
	/// Vector containing the bw modulation block for all the channels and all of the bands within each, as an array of size m_bufferSize
	std::vector<std::vector<double *> > m_BwModulationBlocks;

#ifdef USE_NOISE_FOR_BW
	std::vector<Loris::Filter> m_filters;
//	std::tr1::variate_generator< std::tr1::mt19937, std::tr1::normal_distribution<> > *m_mt;
	std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> > *m_mt;

#endif
};


#endif // MODULATORS_H
