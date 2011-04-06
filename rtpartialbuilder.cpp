
#include "rtpartialbuilder.h"
#include <cassert>
#include <iostream>
#include <cmath>


/// \todo Should the partials be stored inside this class for better data encapsulation?
RtPartialBuilder::RtPartialBuilder(double driftFactor)
{
  assert(driftFactor > 0 && driftFactor < 1);
  m_driftFactor = driftFactor;
}

/// \todo is there a chance frmaeTime wraps around?
void RtPartialBuilder::buildPartials(Loris::Peaks & peaks, std::list<RtPartial> &partials,
                                     unsigned long frameTime)
{
  // Scan all peaks
  for (int p = 0; p < peaks.size(); p++) {
    Loris::SpectralPeak *peak = &peaks[p];
    findMatch(peak, peaks, partials, frameTime);
  }
  finishBuild(partials, frameTime);
}

/// \todo Set time offset and phase if necessary
/// \todo Match partials to best match, not to first match
void RtPartialBuilder::findMatch(Loris::SpectralPeak *peak, Loris::Peaks & peaks,
                                 std::list<RtPartial> &partials, unsigned long frameTime)
{
  std::list<RtPartial>::iterator partialIterator = partials.begin();
  // We don't want to sort partials, as the order of the partials is the same order as the oscillators for resynthesis
  //std::sort( peaks.begin(), peaks.end(), SpectralPeak::sort_increasing_freq );
  double f2 = peak->frequency();
  bool isNewTrack = false;
  assert(f2 < 22050);
  while (partialIterator != partials.end()) { // Find the closest match for peak from partial list.
    if ((*partialIterator).isLast()) { // Last active partial
      partialIterator = partials.end(); // To mark partial as not matched
      break;
    }
    if (!((*partialIterator).hasBreakpointAt(frameTime)) ) { // Only check if partial doesn't already have a breakpoint
      double f1 = (*partialIterator).lastFrequency();
      if ( f2 > f1*(1 - m_driftFactor)  && f2 < f1*(1 + m_driftFactor) ) { // Peak falls within acceptable range
        if (!hasBetterMatch(f2, f1, peaks)) { // This peak is the best match
          break;
        }
      }
    }
    partialIterator++;
  }
  if (partialIterator == partials.end()) {  // Peak was not matched, must find a free partial
    isNewTrack = true;
    partialIterator = partials.begin();
    while (partialIterator != partials.end()) { // Find free partial
      if ((*partialIterator).isLast() ) { // If partial is the last one or inactive, it means it is available
        std::list<RtPartial>::iterator lastIterator = partialIterator;
        lastIterator++;
        if (lastIterator != partials.end()) { // Mark next one as last partial
          (*lastIterator).setLast();
        }
        break;
      }
      if (!((*partialIterator).isActive()) ) { // If partial is the last one or inactive, it means it is available
        break;
      }
      partialIterator++;
    }
  }
  if (partialIterator != partials.end()) { // If partial was the last active one on the list, the finishBuild function ensures the last partial is marked, as the marker (-1) will be overwritten here
    if (isNewTrack) {
      (*partialIterator).startTrack(peak->time(),frameTime, peak->frequency(),
                                    peak->amplitude(), 0.0, peak->bandwidth());
    }
    else {
      (*partialIterator).newBreakpoint(peak->time(),frameTime, peak->frequency(),
                                       peak->amplitude(), 0.0, peak->bandwidth());
    }
  }
  else  {  // No free partials
    std::cerr << "RtPartialBuilder::findMatch No available partials! At " << frameTime << std::endl;
  }
}

void RtPartialBuilder::finishBuild(std::list<RtPartial> &partials, unsigned long frameTime)
{
  // Make sure that no partials have a frequency of -1 if they occur before an active one and make sure the partial after the last one active does have a frequency of -1
  // This is done so that you have to scan the partial list only once here and save on the processing of inactive partials.
  // This can be inefficient. It might be better to keep a count of active partials.
  std::list<RtPartial>::iterator partialIterator = partials.begin();
  std::list<RtPartial>::iterator lastActive = partials.begin();
  while (partialIterator != partials.end()) { // Find the closest match for peak from partial list.
    if ( ! ((*partialIterator).isLast())) {
      if ((*partialIterator).isActive() ) {
        lastActive = partialIterator;
      }
    }
    else { // If last partial then break, there should be nothing beyond it
      break;
    }
    if ( !((*partialIterator).hasBreakpointAt(frameTime)) ) { // Partial has not had a breakpoint for this analysis window
      (*partialIterator).closeTrack(frameTime);
    }
    partialIterator++;
  }
  if (++lastActive != partials.end()) {
    (*lastActive).setLast();
  }
}

/// \todo It would be more efficient to resolve conflicts rather than checking each time if a conflict exists.
bool RtPartialBuilder::hasBetterMatch(double peakFrequency, double partialFrequency, Loris::Peaks & peaks)
{
  for (int p = 0; p < peaks.size(); p++) {
    double otherFrequency = peaks[p].frequency();
    if (fabs(partialFrequency - otherFrequency) < fabs(partialFrequency - peakFrequency)) {
      return true;
    }
  }
  return false;
}
