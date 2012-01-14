/**
\author Andres Cabrera
*/

#ifndef LORISANALYSIS_H
#define LORISANALYSIS_H

#include <fftw3.h>
#include <cmath>
#include "Loris/ReassignedSpectrum.h"
#include "Loris/SpectralPeakSelector.h"
#include "Loris/SpectralPeaks.h"
#include "rtpartial.h"
#include "rtpartialbuilder.h"

#define SP_MAX_BREAKPOINTS 16

class SpectrumBuffer
{
public:

};

//#define SP_DIAGNOSTICS
//#define SP_DEEP_DIAGNOSTICS

#ifdef SP_STORE_INTERNAL_DATA
#include <QList>

class InternalData
{
public:
	QList<int> samples; // List of frame samples
	QList<int> winsize; // List of window sizes for each frame
	QList<int> numRejected; //Number of rejected peaks in frame
	QList<double> maxAbsReassignment; // Maximum absolute value for time reassignment
	QList<double> minAbsReassignment; // Number of peaks with high value for time reassignment
	QList<double> avgReassignment; // Number of peaks with high value for time reassignment
	QList<double> maxReassignment; // Maximum value for time reassignment
	QList<double> minReassignment; // Minimum value for time reassignment

	void newWindow(int samples_, int winsize_) {
		currentWindow++;
		samples << samples_;
		winsize << winsize_;
		numRejected << 0;
		maxAbsReassignment << 0;
		minAbsReassignment << 0;
		avgReassignment << 0;
		maxReassignment << 0;
		minReassignment << 0;
	}
	void addRejected(int num) {
		numRejected.back() += num;
	}
	void setMaxAbsReassignment(double max) {
		maxAbsReassignment.back() = max;
	}
	void setMinAbsReassignment(double min) {
		minAbsReassignment.back() = min;
	}
	void setMaxReassignment(double max) {
		maxReassignment.back() = max;
	}
	void setMinReassignment(double min) {
		minReassignment.back() = min;
	}
	void setAvgReassignment(double value) {
		avgReassignment.back() = value;
	}

	void clear() {
		samples.clear();
		winsize.clear();
		numRejected.clear();
		maxAbsReassignment.clear();

		currentWindow = -1;
	}

private:
	int currentWindow;
};

#endif

class LorisAnalysis
{
public:
	LorisAnalysis(PartialCollection *partialCollection,
				  double sampleRate = 44100.0, double minFrequency = 40,
				  double windowWidthHz = 160, unsigned int maxPartials = 512 );
	~LorisAnalysis();

	void reset();
	void setResolution(double resolution);
	void setSidelobeLevel(double level);
	void setHop(double hop);
	void setResolution2(double resolution);
	void setSidelobeLevel2(double level);
	void setHop2(double hop);
	void setDriftFactor(double factor) {m_maxFreqDev = factor;}
	void setCropTime(double time) { m_cropTimeSamples = time * m_srate;}
	void setCropTimeSamples(int samples) { m_cropTimeSamples = samples;}
	void setThreshold(double th) {m_threshold = th;}
	void setUseThreshold(bool ut) {m_useThreshold = ut;}
	void setMinPeak(double minPeak) {m_minPeakLin = pow(10, 0.05 * minPeak);}
	void setMaxFreqDev(double maxFreqDev) {m_maxFreqDev = maxFreqDev;}
	void setNbdThreshold(double nbdThreshold) {m_nbdThreshold = nbdThreshold;}
	void setNoisyness(double noisyness) {m_noisyness = noisyness;}

	/// Return a reference to the start of the sorted partials linked list
	PartialNode *partialsHead() {return m_partialCollection->partialsHead;}

	int windowSize() {return m_winsize;}
	int hop() {return m_hopsize;}
	double winShape() {return m_winshape;}
	int windowSize2() {return m_winsize2;}
	int hop2() {return m_hopsize2;}
	double winShape2() {return m_winshape2;}

	/// Process a sample buffer. All windowing, overlapping an analysis is taken care of here.
	void processBuffer(double *inbuf, unsigned int nsamps);

#ifdef SP_INTERNAL_ANALYSIS
	BreakPoint *m_breakPoints;
	int m_numBreakPoints;
#endif
#ifdef SP_STORE_INTERNAL_DATA
	InternalData m_internalData;
#endif

private:
	/// Sample Rate
	double m_srate;
	/// Size of the FFT window
	int m_winsize;
	/// Shape of Kaiser window function (alpha)
	double m_winshape;
	/// Number of samples to hop between FFT windows
	int m_hopsize;
	/// Size 2 of the FFT window
	int m_winsize2;
	/// Shape 2 of Kaiser window function (alpha)
	double m_winshape2;
	/// Number of samples to hop between FFT windows
	int m_hopsize2;
	/// Maximum number of partials to generate
	int m_maxPartials;
	/// Buffer for processing, must accomodate old tail and new buffer
	double *m_winBuffer;
	/// Ring buffer to store input samples
	double *m_inputBuffer;
	/// Index to ring buffer write position
	int m_inBufferWrite;
	/// Index to ring buffer read position
	int m_inBufferRead;
	/// Total number of samples processed
	long m_processedSamples;
	/// It appears that sidelobes tend to have high bw from the time-frequency reassignment, so check for high bw in this range above m_ampFloor to discard harmonics
	double m_sideLobeHysteresis;
	/// NBD threshold (The range should be around 0.13 to 0.17)
	double m_nbdThreshold;
	/// Sinusoidality/Noisyness selector selects threshold between loudest noisy peak and softest sinusoid. From 0 to 1
	double m_noisyness;

	// Loris-specific parameters
	/// Maximum drift factor in frequency when associating peaks
	double m_maxFreqDev;
	double m_sideLobeLevel;
	double m_windowWidth;
	double m_sideLobeLevel2;
	double m_windowWidth2;
	/// Threshold for peaks from highest peak
	double m_threshold;
	/// Whether to use threshold
	bool m_useThreshold;
	/// Minimum peak to use (in linear amplitude value)
	double m_minPeakLin;
	/// Minimum frequency to process for partial extraction
	double m_freqFloor;
	//!  in seconds, maximum time correction for a spectral
	//!  component to be considered reliable, and to be eligible
	//!  for extraction and for Breakpoint formation
	double m_cropTimeSamples;
	//!  dB, relative to full amplitude sine wave, absolute
	//!  amplitude threshold (negative)
	double m_ampFloor;

#ifdef SP_INTERNAL_ANALYSIS
	/// Window function (Kaiser) used for internal code
	double *m_windowfn;
	/// Time derivative Window function (Kaiser) used for internal code
	double *m_derivwinfn;
	/// Pre-allocated buffer to store the complex fft analysis data
	fftw_complex* m_fftnew;
	fftw_plan m_plan;

	/// Fill m_windowfn array with Kaiser window
	void fillWindowFn(unsigned short size, double alpha);
	/// Fill m_derivwinfn array with Kaiser window time derivative
	void fillTimeDerivativeFn(unsigned short size, double alpha);
	double zerothInvBessel(double x);
	double firstInvBessel(double x);
#else
	/// Window function for Loris Kaiser class
	std::vector<double> m_window;
	/// Time derivative Window function for Loris Kaiser class
	std::vector<double> m_windowDerivative;
	/// Window function for Loris Kaiser class
	std::vector<double> m_window2;
	/// Time derivative Window function for Loris Kaiser class
	std::vector<double> m_windowDerivative2;
	Loris::ReassignedSpectrum *m_spectrum;
	/// Buffer to hold past transforms. Used as a circular buffer, using m_specIndex as next write index
	std::vector<Loris::FourierTransform> m_ftBuffer;
	/// Buffer to hold past reassigned transforms. Used as a circular buffer, using m_specIndex as next write index
	std::vector<Loris::FourierTransform> m_reassignedBuffer;
	/// Size of the buffers holding past transforms
	int m_specBufferSize;
	/// Index for next write to transform buffers m_ftBuffer and m_reassingnedBuffer
	int m_specIndex;

	Loris::SpectralPeakSelector *m_selector;
	RtPartialBuilder *m_builder;

	PartialCollection *m_partialCollection;

	Loris::Peaks::iterator thinPeaks(Loris::Peaks & peaks, double frameTime, Loris::ReassignedSpectrum *spectrum);
	double calculateNBD(int start, int end, Loris::ReassignedSpectrum *spectrum);

#endif
};

#endif // LORISANALYSIS_H
