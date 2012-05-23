
#include "rtpartialbuilder.h"
#include <cassert>
#include <iostream>
#include <cmath>
#include <cstdlib> // For malloc

RtPartialBuilder::RtPartialBuilder(double driftFactor)
{
	assert(driftFactor > 0 && driftFactor < 1);
	m_driftFactor = driftFactor;
	m_minNumWindows = 1;
	m_trackMemory = 0.;
	m_transThreshold = 1000;
}

void RtPartialBuilder::buildPartials(Loris::Peaks & peaks, PartialCollection *partialCollection,
									 unsigned long frameTime)
{
	// Scan all peaks
	//  PartialNode *lowPartial = partialCollection->partialsHead;
#ifdef SP_STORE_INTERNAL_DATA
	m_numRejected = 0;
	m_unavailable = 0;
#endif
	for (unsigned int p = 0; p < peaks.size(); p++) {
		Loris::SpectralPeak *peak = &peaks[p];
		findMatch(peak, peaks, partialCollection,
				  partialCollection->partialsHead, frameTime);
	}
	finishBuild(partialCollection, frameTime);
}

PartialNode *RtPartialBuilder::findMatch(Loris::SpectralPeak *peak,
										 Loris::Peaks & peaks,
										 PartialCollection *partialCollection,
										 PartialNode *startPartial,
										 unsigned long frameTime)
{
//	assert(peak->frequency() < 22050);
	assert(peak->amplitude() > 0);
	PartialNode *p = startPartial;
	PartialNode *bestp = startPartial;
	PartialNode *lastp = NULL;
	double f2 = peak->frequency();
	double amp2 = peak->amplitude();
	bool isNewTrack = false;
	bool matched = false;
	double bestDistance = 1.0;
	if (fabs(peak->timeReassSamples()) <= m_transThreshold) {
		while (p != NULL) { // Find the closest match for peak from partial list.

			if (!(p->partial->lastBreakpointAt(frameTime)) ) { // Only check for match if partial doesn't already have a breakpoint
				double f1 = p->partial->getLastBreakPoint().frequency();
				double amp1 = p->partial->getLastBreakPoint().amplitude();
				if (m_useVectorDistance) {
					double freqDistance = (f2 - f1)/(f1*m_driftFactor);
					double ampDistance = 20 *log10(amp2/amp1)/m_maxAmpChange; // log10(amp2/amp1) is log10(amp2) -log10(amp1)
					double freqMemory = p->freqDistance * m_trackMemory;
					double ampMemory = p->ampDistance * m_trackMemory;
					double curDistance = getVectorDistance(freqDistance, ampDistance, freqMemory, ampMemory);
					if (fabs(curDistance) < bestDistance) { // Since bestDistance is initialized at 1, it automatically discards distances greater than 1
						bestDistance = fabs(curDistance);
						bestp = p;
						matched = true;
					}
				}
				else { // Match by closest frequency
					if ( f2 > f1*(1 - m_driftFactor)  && f2 < f1*(1 + m_driftFactor) && amp1 != 0  ) { // Peak falls within acceptable range
						if (!hasBetterMatch(f2, f1, peaks)) { // This peak is the best match
							matched = true;
							break;
						}
					}
				}
			}
			lastp = p;
			p = p->next;
		}
	} else { // Reassignment time too high
		lastp = p;
	}
	if (!matched) {  // Peak was not matched, must find a free partial from preallocated partial set
		isNewTrack = true;
		PartialNode *node = partialCollection->freeNodes;
		//    while (node != NULL) {
		//      if ( ! node->partial->isActive() ) { // If partial is the last one or inactive, it means it is available
		//        break;
		//      }
		//      node = node->next;
		//    }
		if (node != NULL) { // There is a free partial in the set
			if (p == NULL) {
				if (partialCollection->partialsHead == NULL) { // This partial will be the single currently active partial
					partialCollection->partialsHead = node;
					p = partialCollection->partialsHead;
				}
				else { // New partial is last one
					p = lastp;
					p->next = node;
					p = p->next;
				}
				partialCollection->freeNodes = node->next;
				p->next = NULL;
				p->number = ++partialCollection->partialCount;
			}
			else { // Insert partial
				PartialNode *nextPartial = lastp->next;
				p->next = node;
				p = p->next;
				partialCollection->freeNodes = node->next;
				p->next = nextPartial;
				p->number = ++partialCollection->partialCount;
			}
		}
		else  {  // No free partials
#ifdef SP_STORE_INTERNAL_DATA
			m_unavailable++;
#endif
//			std::cerr << "RtPartialBuilder::findMatch No available partials! At " << frameTime << std::endl;
			return NULL;
		}
	}  // If partial was the last active one on the list, the finishBuild function ensures the last partial is marked, as the marker (-1) will be overwritten here

	if (m_useVectorDistance) {
		if (matched) {
			p = bestp;
			// Can this recalculation be avoided?
			double f1 = p->partial->getLastBreakPoint().frequency();
			double amp1 = p->partial->getLastBreakPoint().amplitude();
			double freqDistance = (f2 - f1)/f1;
			double ampDistance = 20 *(log10(amp2/amp1) - log10(amp2)); // This is (amp2 -amp1)/ amp2 in log scale
			p->ampDistance = ampDistance;
			p->freqDistance = freqDistance;
		}
	}
	if (isNewTrack) {
		p->partial->startTrack(peak->timeReassSamples(),frameTime, fabs(peak->frequency()),
							   peak->amplitude(), peak->phase(), peak->bandwidth());
	}
	else {
		p->partial->newBreakpoint(peak->timeReassSamples(), frameTime, fabs(peak->frequency()),
								  peak->amplitude(), peak->phase(), peak->bandwidth());
	}
	return p;
}

void RtPartialBuilder::finishBuild(PartialCollection *partialCollection, unsigned long frameTime)
{
	// Now remove nodes from linked list if they are closing and close partial tracks without breakpoints this block
	PartialNode *p = partialCollection->partialsHead;
	PartialNode *oldp = NULL;
	PartialNode *next = p;
	while (next!= NULL) {
		p = next;
		next = next->next;
		if ( !p->partial->lastBreakpointAt(frameTime) ) { // Partial has not had a breakpoint for this analysis window
			if (p->partial->numBreakpoints() < m_minNumWindows) { // Partial is too short
				if (oldp == NULL) { // partial was first one
					partialCollection->partialsHead = p->next;
				} else {
					oldp->next = p->next;
				}
				next = p->next;
				p->next = partialCollection->freeNodes;
				partialCollection->freeNodes = p;
				p->partial->reset();
				p = oldp;
#ifdef SP_STORE_INTERNAL_DATA
				m_numRejected++;
#endif
			} else {
				p->partial->closeTrack();
			}
		}
		oldp = p;
	}
}

/// \todo It would be more efficient to resolve conflicts earlier rather than checking each time if a conflict exists.
bool RtPartialBuilder::hasBetterMatch(double peakFrequency, double partialFrequency, Loris::Peaks & peaks)
{
	for (unsigned int p = 0; p < peaks.size(); p++) {
		double otherFrequency = peaks[p].frequency();
		if (fabs(partialFrequency - otherFrequency) < fabs(partialFrequency - peakFrequency)) {
			return true;
		}
	}
	return false;
}

double RtPartialBuilder::getVectorDistance(double freqDistance, double ampDistance, double freqMemory, double ampMemory)
{
	double distance;
	distance = sqrt(pow(freqDistance + freqMemory, 2) + pow(ampDistance + ampMemory, 2));
	return distance;
}
