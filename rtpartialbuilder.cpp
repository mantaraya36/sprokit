
#include "rtpartialbuilder.h"
#include <cassert>
#include <iostream>
#include <cmath>
#include <cstdlib> // For malloc


/// \todo Should the partials be stored inside this class for better data encapsulation?
RtPartialBuilder::RtPartialBuilder(double driftFactor)
{
  assert(driftFactor > 0 && driftFactor < 1);
  m_driftFactor = driftFactor;
}

/// \todo is there a chance frameTime wraps around?
void RtPartialBuilder::buildPartials(Loris::Peaks & peaks, PartialCollection *partialCollection,
                                     unsigned long frameTime)
{
  // Scan all peaks
//  PartialNode *lowPartial = partialCollection->partialsHead;
  for (unsigned int p = 0; p < peaks.size(); p++) {
    Loris::SpectralPeak *peak = &peaks[p];
    findMatch(peak, peaks, partialCollection,
              partialCollection->partialsHead, frameTime);
  }
  finishBuild(partialCollection, frameTime);
}

/// \todo Set time offset and phase if necessary
PartialNode *RtPartialBuilder::findMatch(Loris::SpectralPeak *peak,
                                         Loris::Peaks & peaks,
                                         PartialCollection *partialCollection,
                                         PartialNode *startPartial,
                                         unsigned long frameTime)
{
  assert(peak->frequency() < 22050);
  PartialNode *p = startPartial;
  PartialNode *lastp = NULL;
  double f2 = peak->frequency();
  bool isNewTrack = false;
  bool matched = false;
  while (p != NULL) { // Find the closest match for peak from partial list.
    if (!(p->partial->lastBreakpointAt(frameTime)) ) { // Only check for match if partial doesn't already have a breakpoint
      double f1 = p->partial->getLastBreakPoint().frequency();
      if ( f2 > f1*(1 - m_driftFactor)  && f2 < f1*(1 + m_driftFactor)  ) { // Peak falls within acceptable range
        if (!hasBetterMatch(f2, f1, peaks)) { // This peak is the best match
          matched = true;
          break;
        }
      }
    }
    lastp = p;
    p = p->next;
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
      std::cerr << "RtPartialBuilder::findMatch No available partials! At " << frameTime << std::endl;
      return startPartial;
    }
  }  // If partial was the last active one on the list, the finishBuild function ensures the last partial is marked, as the marker (-1) will be overwritten here
  if (isNewTrack) {
    p->partial->startTrack(peak->timeSamples(),frameTime, peak->frequency(),
                           peak->amplitude(), 0.0, peak->bandwidth());
  }
  else {
    p->partial->newBreakpoint(peak->timeSamples(), frameTime, peak->frequency(),
                              peak->amplitude(), 0.0, peak->bandwidth());
  }
  return p;
}

void RtPartialBuilder::finishBuild(PartialCollection *partialCollection, unsigned long frameTime)
{
  // Now remove nodes from linked list if they are closing and close partial tracks without breakpoints this block
  PartialNode *oldp = NULL;
  PartialNode *p = partialCollection->partialsHead;
  while (p!= NULL) {
    if ( p->partial->hasFinished() ) {
      p->partial->reset();
      if (p == partialCollection->partialsHead) {
        PartialNode *node = partialCollection->freeNodes;
        partialCollection->freeNodes = p;
        partialCollection->partialsHead = p->next;
        p = p->next;
        partialCollection->freeNodes->next = node;
      }
      else {
        oldp->next = p->next;
        PartialNode *node = partialCollection->freeNodes;
        partialCollection->freeNodes = p;
        p = oldp->next;
        partialCollection->freeNodes->next = node;
      }
      continue;
    }
    if ( !p->partial->lastBreakpointAt(frameTime) ) { // Partial has not had a breakpoint for this analysis window
      p->partial->closeTrack();
    }
    oldp = p;
    p = p->next;
  }
}

/// \todo It would be more efficient to resolve conflicts rather than checking each time if a conflict exists.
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
