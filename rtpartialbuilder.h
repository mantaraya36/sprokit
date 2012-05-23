
#ifndef RTPARTIALBUILDER_H
#define RTPARTIALBUILDER_H

#include "Loris/SpectralPeaks.h"
#include "rtpartial.h"
#include <list>
#include <cassert>

class RtPartialBuilder
{
public:
	RtPartialBuilder(double driftFactor);

	void buildPartials(Loris::Peaks & peaks, PartialCollection *partialCollection,
					   unsigned long frameTime );

	void setDriftFactor(double driftFactor) {
		assert(driftFactor > 0 && driftFactor < 1); m_driftFactor = driftFactor; }
	void setMaxAmpChange(double maxAmpChange) {
		assert(maxAmpChange > 0); m_maxAmpChange = maxAmpChange; }

	void setUseVectorDistance(bool use) {m_useVectorDistance = use;}
	void setTrackMemory(double bias) {m_trackMemory = bias;}
	void setTransientThreshold(int numSamps) {m_transThreshold = numSamps;}

#ifdef SP_STORE_INTERNAL_DATA
	int getNumRejected() {return m_numRejected;}
	int getNumUnavailable() {return m_unavailable;}
#endif

private:
	/// Find a match for SpectralPeak peak which is part of the original list peaks, in the current partials list for frameTime
	/// If no match is found, the list of partials is scanned again to find an inactive partial. If no inactive partials are found,
	/// a new unused partial is taken from the tail fo the partials list if it is long enough.
	/// However if vector distance is being used (m_vectorDistance), all the list is scanned once
	/// to find the existing partial track with the shortest distance to the current peak.
	PartialNode *findMatch(Loris::SpectralPeak *peak,
						   Loris::Peaks & peaks,
						   PartialCollection *partialCollection,
						   PartialNode *partialHead,
						   unsigned long frameTime);
	/// Once all peaks have been matched either with existing, free or new partials, the whole list is scanned again
	void finishBuild(PartialCollection *partialCollection, unsigned long frameTime);
	/// Check whether the peakFrequency has a better match to partialFrequency within the peaks list.
	bool hasBetterMatch(double peakFrequency, double partialFrequency, Loris::Peaks & peaks);
	/// Calculate vector distance from amplitude in dB and frequency in Hz, taking bias into account
	double getVectorDistance(double freqDistance,double ampDistance,double freqMemory,double ampMemory);

	/// Maximum frequency deviation factor between breakpoints (factor of the partial's frequency)
	double m_driftFactor;
	/// Maximum change in amplitude (dB) allowed between breakpoints in a track
	double m_maxAmpChange;
	/// Amount of bias from previous analysis frame for partial tracking
	double m_trackMemory;
	/// Minimum number of windows where a peak must be present to qualify as a partial
	int m_minNumWindows;
	/// Use vector distance calculation to match partials, otherwise use closest frequency
	double m_useVectorDistance;
	/** number of samples for transient threshold. This determines the time reassignment beyond which a
 peak is not matched, but considered a new one.
 */
	int m_transThreshold;

#ifdef SP_STORE_INTERNAL_DATA
	/// Number of partials in the group which were rejected
	int m_numRejected;
	/// Number of peaks which couldn't be assigned because all available partials are already being used
	int m_unavailable;
#endif

};

#endif // RTPARTIALBUILDER_H
