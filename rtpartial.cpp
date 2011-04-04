

#include "rtpartial.h"
#include <cassert>
#include <iostream>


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

void RtPartial::newBreakpoint(double timeOffsetSamples, unsigned long timeSamples,
                              double frequency, double amplitude, double phase, double bw)
{
//  if ( (m_bpLastIndex + 2) % m_bp.size() == m_bpReadIndex) {
//    std::cerr << "RtPartial::newBreakpoint buffer overflow at " << timeSamples << std::endl;
//  }
  m_bpLastIndex++;
  if (m_bpLastIndex == m_bp.size()) {
    m_bpLastIndex = 0;
  }
  m_bp[m_bpLastIndex].setBreakpoint(timeOffsetSamples, timeSamples,
                                   frequency, amplitude, phase, bw);
  m_lastIndexSamples = timeSamples;
}

void RtPartial::closePartial(unsigned long timeSamples)
{
  newBreakpoint(0,timeSamples,0,0,0,0);
}

RtBreakPoint RtPartial::next()
{
//  assert((m_bpReadIndex + 1) % m_bp.size() != m_bpLastIndex);
  // Must first check if there are enough breakpoints accumulated
  m_counter++;
  int oldIndex = m_bpReadIndex;
  if (m_counter == m_hopSize) {
    m_counter = 0;
    m_bpReadIndex++;
    if (m_bpReadIndex == m_bp.size()) {
      m_bpReadIndex = 0;
    }
    updateDeltas();
    if (m_bp[oldIndex].frequency() == 0.0
        && m_bp[m_bpReadIndex].frequency() != 0.0) { // Partial is starting
      // Or... partial has not died, so bear in mind for hysteresis
      int nextReadIndex = m_bpReadIndex + 1;
      if (nextReadIndex == m_bp.size()) {
        nextReadIndex = 0;
      }
      m_current.setBreakpoint(0,0, m_bp[nextReadIndex].frequency(),
                              m_bp[m_bpReadIndex].amplitude(),
                              m_bp[m_bpReadIndex].phase(),
                              m_bp[m_bpReadIndex].bw());
    }
    else {
      m_current.setBreakpoint(0,0, m_bp[m_bpReadIndex].frequency(),
                              m_bp[m_bpReadIndex].amplitude(),
                              m_bp[m_bpReadIndex].phase(),
                              m_bp[m_bpReadIndex].bw());
    }
  }
  else {
    m_current.setBreakpoint(0,0,
                     m_current.frequency() + m_freqHeight,
                     m_current.amplitude() + m_ampHeight,
                     m_current.phase() + m_phsHeight,
                     m_current.bw() + m_bwHeight);
  }
  return m_current;
}

void RtPartial::reset()
{
  m_lastIndexSamples = 0;
  m_bpLastIndex = 0;
  m_bpReadIndex = 2;
  m_counter = 0;
}

bool RtPartial::hasBreakpointAt(unsigned long samples)
{
  return samples <= m_lastIndexSamples && m_lastIndexSamples != 0;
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
  for (int i = 0; i < m_bp.size(); i++) {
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
  assert(m_bpReadIndex < m_bp.size());
  double width = m_hopSize;
  int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  m_ampHeight = (m_bp[nextReadIndex].amplitude()
                 - m_bp[m_bpReadIndex].amplitude())
                /width;
  m_freqHeight = (m_bp[nextReadIndex].frequency()
                  - m_bp[m_bpReadIndex].frequency())
                 /width;
  m_phsHeight = (m_bp[nextReadIndex].phase()
                 - m_bp[m_bpReadIndex].phase())
                /width;
  m_bwHeight = (m_bp[nextReadIndex].bw()
                - m_bp[m_bpReadIndex].bw())
               /width;
}
