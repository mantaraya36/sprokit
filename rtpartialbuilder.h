
#ifndef RTPARTIALBUILDER_H
#define RTPARTIALBUILDER_H

#include "Loris/SpectralPeaks.h"
#include "rtpartial.h"
#include <list>

class RtPartialBuilder
{
public:
    RtPartialBuilder(double driftFactor);

    void buildPartials(Loris::Peaks & peaks, std::list<RtPartial> &partials, unsigned long frameTime );

private:
    /// Find a match for SpectralPeak peak which is part of the original list peaks, in the current partials list for frameTime
    /// If no match is found, the list of partials is scanned again to find an inactive partial. If no inactive partials are found,
    /// a new unused partial is taken from the tail fo the partials list if it is long enough.
    void findMatch(Loris::SpectralPeak *peak, Loris::Peaks & peaks,
                   std::list<RtPartial> &partials, unsigned long frameTime);
    /// Once all peaks have been matched either with existing, free or new partials, the whole list is scanned again
    /// to
    void finishBuild(std::list<RtPartial> &partials, unsigned long frameTime);
    /// Check whether the peakFrequency has a better match to partialFrequency within the peaks list.
    bool hasBetterMatch(double peakFrequency, double partialFrequency, Loris::Peaks & peaks);

    /// Maximum
    double m_driftFactor;

};

#endif // RTPARTIALBUILDER_H
