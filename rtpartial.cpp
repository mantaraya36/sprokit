

#include "rtpartial.h"
#include <cassert>
#include <iostream>
#include <math.h>


/// \todo Need to sort out fade in for start of partials.
RtPartial::RtPartial(int sampleRate, int bpBufferSize, int hopSize)
{
  configure(sampleRate, bpBufferSize, hopSize);
}

void RtPartial::configure(int sampleRate, int bpBufferSize, int hopSize)
{
  assert(bpBufferSize > 2);
  m_bp.resize(bpBufferSize);
  m_sampleRate = sampleRate;
  m_hopSize = hopSize;
  reset();
}

void RtPartial::newBreakpoint(double timeOffset, long timeSamples,
                              double frequency, double amplitude,
                              double phase, double bw)
{
//  if ( (m_bpLastIndex + 2) % m_bp.size() == m_bpReadIndex) {
//    std::cerr << "RtPartial::newBreakpoint buffer overflow at " << timeSamples << std::endl;
//  }
  assert(frequency >= 0);
  int index = m_bpLastIndex;
  long timeOffsetSamples = (long) (timeOffset * m_sampleRate);
  long newTotalTime = timeSamples + timeOffsetSamples;
  int prevIndex = index - 1;
  if (prevIndex == -1) {
    prevIndex = m_bp.size();
  }
  unsigned int nextIndex = index + 1;
  if (nextIndex == m_bp.size()) {
    nextIndex = 0;
  }
  while (m_bp[index].totalTime() > newTotalTime && prevIndex != m_bpLastIndex) {
    m_bp[nextIndex] = m_bp[index];
    index--;
    if (index == -1) {
      index = m_bp.size() - 1;
    }
    prevIndex = index - 1;
    if (prevIndex == -1) {
      prevIndex = 0;
    }
    nextIndex = index + 1;
    if (nextIndex == m_bp.size()) {
      nextIndex = 0;
    }
  }
  if (m_bp[index].totalTime() == newTotalTime) { // It can happen that offsets can cause breakpoints to be in the same sample
    timeOffsetSamples++; // Do it only once and hope that no two consecutive frames have the same problem!
  }
  m_bp[nextIndex].setBreakpoint(timeOffsetSamples, timeSamples,
                                   frequency, amplitude, phase, bw);
  m_bpLastIndex++;
  if (m_bpLastIndex == (int) m_bp.size()) {
    m_bpLastIndex = 0;
  }
}

/// \todo Partial attack time is currently half the hopsize. Is this a good choice?
void RtPartial::startTrack(double timeOffset, long timeSamples,
                           double frequency, double amplitude,
                           double phase, double bw)
{
  newBreakpoint(timeOffset-m_hopSize*0.5/(double)m_sampleRate, timeSamples,
                frequency, 0.0, phase, bw);
  newBreakpoint(timeOffset, timeSamples,
                frequency, amplitude, phase, bw);
}

/// \todo Scan for breakpoints that are too short and prune them
void RtPartial::closeTrack()
{
  double lastFreq = m_bp[m_bpLastIndex].frequency();
  if (lastFreq != 0) {
    newBreakpoint((m_bp[m_bpLastIndex].offset()+m_hopSize*0.5)/(double)m_sampleRate,
                  m_bp[m_bpLastIndex].time(),m_bp[m_bpLastIndex].frequency(),0,0,0); // Must retain frequency while fading out
  }
}

/// \todo phase is currently not being counted here, as it starts at 0 always
RtBreakPoint RtPartial::next(long timeSamples)
{
//  assert((m_bpReadIndex + 1) % m_bp.size() != m_bpLastIndex);
  assert(m_bp[m_bpReadIndex].totalTime() <
         m_bp[(m_bpReadIndex + 1) % m_bp.size()].totalTime() ||
         m_bp[m_bpReadIndex].totalTime() < 0 ||
         m_bp[(m_bpReadIndex + 1) % m_bp.size()].totalTime() < 0);
  bool needsUpdate = false;
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  while (timeSamples >= m_bp[nextReadIndex].totalTime()
    && nextReadIndex != (unsigned int) m_bpLastIndex) {
    m_bpReadIndex++;
    if (m_bpReadIndex == (int) m_bp.size()) {
      m_bpReadIndex = 0;
    }
    nextReadIndex = m_bpReadIndex + 1;
    if (nextReadIndex == m_bp.size()) {
      nextReadIndex = 0;
    }
    needsUpdate = true;
  }
  if (needsUpdate) {
    updateDeltas();
    if (m_bp[m_bpReadIndex].amplitude() == 0.0
        && m_bp[nextReadIndex].amplitude() > 0.0) { // Partial is starting
      // Or... partial is silent but may not have died, so bear in mind for hysteresis
      m_current.setBreakpoint(0,0, m_bp[nextReadIndex].frequency(),
                              m_bp[m_bpReadIndex].amplitude(),
                              m_bp[m_bpReadIndex].phase(),
                              m_bp[m_bpReadIndex].bw());
      m_freqHeight = 0.0;
      assert(m_current.frequency() < 22050 && m_current.frequency() > -2 && !isnan(m_current.amplitude()));
      return m_current;
    }
  }
  m_current.setBreakpoint(0,0,
                          m_current.frequency() + m_freqHeight,
                          m_current.amplitude() + m_ampHeight,
                          m_current.phase() + m_phsHeight,
                          m_current.bw() + m_bwHeight);
  assert(m_current.frequency() < 22050 && m_current.frequency() > -2 && !isnan(m_current.amplitude()));
  return m_current;
}

void RtPartial::reset()
{
  m_bpLastIndex = 2;
  m_bpReadIndex = 0;
  int bpBufferSize = m_bp.size();
  m_bp.clear();
  m_bp.resize(bpBufferSize);  // To reset all breakpoint data
}

bool RtPartial::lastBreakpointAt(long samples)
{
  return samples == m_bp[m_bpLastIndex].time() && m_bp[m_bpLastIndex].frequency() != -1.0;
}

RtBreakPoint RtPartial::getLastBreakPoint()
{
  return m_bp[m_bpLastIndex];
}

double RtPartial::lastFrequency()
{
  return m_bp[m_bpLastIndex].frequency();
}

bool RtPartial::isActive()
{
  for (unsigned int i = 0; i < m_bp.size(); i++) {
    if (m_bp[i].frequency() > 0.0) {
      return true;
    }
  }
  return false;
}

bool RtPartial::isLast()
{
  return m_bp[m_bpLastIndex].frequency() == -1;
}

void RtPartial::setLast(bool last)
{
  if (last) {
    m_bp[m_bpLastIndex].setBreakpoint(0.0, m_bp[m_bpLastIndex].time(),
                                      -1.0, 0.0, 0.0, 0.0);
  }
  else if (m_bp[m_bpLastIndex].frequency() == -1){ // unset last
    m_bp[m_bpLastIndex].setBreakpoint(0.0, m_bp[m_bpLastIndex].time(),
                                      0.0, 0.0, 0.0, 0.0);
  }
}

void RtPartial::updateDeltas()
{
  assert(m_bpReadIndex < (int) m_bp.size());
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  if (m_bp[m_bpReadIndex].frequency() == -1) {
    m_ampHeight = 0.0;
    m_freqHeight = 0.0;
  }
  else {
    long width = m_bp[nextReadIndex].totalTime() - m_bp[m_bpReadIndex].totalTime();
    assert(width != 0);
    m_ampHeight = (m_bp[nextReadIndex].amplitude()
                   - m_bp[m_bpReadIndex].amplitude())
                  /(double) width;
    m_freqHeight = (m_bp[nextReadIndex].frequency()
                    - m_bp[m_bpReadIndex].frequency())
                   /(double) width;
    m_phsHeight = (m_bp[nextReadIndex].phase()
                   - m_bp[m_bpReadIndex].phase())
                  /(double) width;
    m_bwHeight = (m_bp[nextReadIndex].bw()
                  - m_bp[m_bpReadIndex].bw())
                 /(double) width;
  }
}
