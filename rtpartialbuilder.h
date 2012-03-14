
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
		assert(driftFactor > 0 && driftFactor < 1); m_driftFactor = driftFactor;}

#ifdef SP_STORE_INTERNAL_DATA
	int getNumRejected() {return m_numRejected;}
	int getNumUnavailable() {return m_unavailable;}
#endif

private:
	/// Find a match for SpectralPeak peak which is part of the original list peaks, in the current partials list for frameTime
	/// If no match is found, the list of partials is scanned again to find an inactive partial. If no inactive partials are found,
	/// a new unused partial is taken from the tail fo the partials list if it is long enough.
	PartialNode *findMatch(Loris::SpectralPeak *peak,
						   Loris::Peaks & peaks,
						   PartialCollection *partialCollection,
						   PartialNode *partialHead,
						   unsigned long frameTime);
	/// Once all peaks have been matched either with existing, free or new partials, the whole list is scanned again
	void finishBuild(PartialCollection *partialCollection, unsigned long frameTime);
	/// Check whether the peakFrequency has a better match to partialFrequency within the peaks list.
	bool hasBetterMatch(double peakFrequency, double partialFrequency, Loris::Peaks & peaks);

	/// Maximum frequency deviation factor between breakpoints (factor of the partial's frequency)
	double m_driftFactor;
	/// Minimum number of windows where a peak must be present to qualify as a partial
	int m_minNumWindows;
#ifdef SP_STORE_INTERNAL_DATA
	/// Number of partials in the group which were rejected
	int m_numRejected;
	/// Number of peaks which couldn't be assigned because all available partials are already being used
	int m_unavailable;
#endif

};

#endif // RTPARTIALBUILDER_H
