

#include "rtpartial.h"
#include <cassert>
#include <iostream>
#include <math.h>


/// \todo Need to sort out fade in for start of partials.
RtPartial::RtPartial(int sampleRate, int bpBufferSize, int hopSize)
{
  m_oscillators = 0;
  configure(sampleRate, bpBufferSize, hopSize);
}

RtPartial::~RtPartial()
{

}

void RtPartial::newBreakpoint(double timeOffset, long timeSamples,
                              double frequency, double amplitude,
                              double phase, double bw)
{
//  if ( (m_bpLastIndex + 2) % m_bp.size() == m_bpReadIndex) {
//    std::cerr << "RtPartial::newBreakpoint buffer overflow at " << timeSamples << std::endl;
//  }
  assert(frequency >= -1);
  long newTotalTime = timeSamples + (timeOffset * m_sampleRate);
  unsigned int nextIndex = m_bpLastIndex + 1;
  if (nextIndex == m_bp.size()) {
    nextIndex = 0;
  }
  if (m_bp[m_bpLastIndex].frequency() == -1) {
    nextIndex = m_bpLastIndex;
  }
  if (m_bp[m_bpLastIndex].totalTime() > newTotalTime) { // Later partials can have an earlier time, so swap their contents but not their timeSamples
    RtBreakPoint bp = m_bp[m_bpLastIndex];
    long separation = timeSamples - bp.timeSamples();
    m_bp[m_bpLastIndex].setBreakpoint(separation - (timeOffset * m_sampleRate),
                                      bp.timeSamples(),
                                      frequency, amplitude, phase, bw);
    m_bp[nextIndex].setBreakpoint(bp.offsetSamples() - separation,
                                  timeSamples, bp.frequency(), bp.amplitude(),
                                  bp.phase(), bp.bw());
  }
  else {
    m_bp[nextIndex].setBreakpoint(timeOffset*m_sampleRate, timeSamples,
                                  frequency, amplitude, phase, bw);
  }
  m_bpLastIndex = nextIndex;
}

void RtPartial::startTrack(double timeOffset, long timeSamples,
                           double frequency, double amplitude,
                           double phase, double bw)
{
  newBreakpoint(timeOffset, timeSamples,
                frequency, 0.0, phase, bw);
  newBreakpoint(timeOffset + m_attTime, timeSamples,
                frequency, amplitude, phase, bw);
  updateDeltas();
  m_current.setBreakpoint(0,0, m_bp[m_bpReadIndex].frequency(),
                          m_bp[m_bpReadIndex].amplitude(),
                          m_bp[m_bpReadIndex].phase(),
                          m_bp[m_bpReadIndex].bw());
}

/// \todo Scan for breakpoints that are too short and prune them
void RtPartial::closeTrack()
{
  double lastFreq = m_bp[m_bpLastIndex].frequency();
  if (lastFreq > 0) {
    newBreakpoint(((double) m_bp[m_bpLastIndex].offsetSamples()/m_sampleRate) + m_attTime,
                  m_bp[m_bpLastIndex].timeSamples(),
                  m_bp[m_bpLastIndex].frequency(),0,0,0); // Must retain frequency while fading out
    newBreakpoint(((double) m_bp[m_bpLastIndex].offsetSamples()/m_sampleRate) + (2.0 *m_attTime),
                  m_bp[m_bpLastIndex].timeSamples(),
                  -1,0,0,0); // Mark end
  }
}

bool RtPartial::hasFinished()
{
  if (getLastBreakPoint().frequency() == -1) {
    return true;
  }
  return false;
}

/// \todo phase is currently not being counted here, as it starts at 0 always
RtBreakPoint RtPartial::next(long timeSamples)
{
  assert(m_oscillators != 0);
//  assert((m_bpReadIndex + 1) % m_bp.size() != m_bpLastIndex);
//  assert(m_bp[m_bpReadIndex].totalTime() <
//         m_bp[(m_bpReadIndex + 1) % m_bp.size()].totalTime() ||
//         m_bp[m_bpReadIndex].totalTime() < 0 ||
//         m_bp[(m_bpReadIndex + 1) % m_bp.size()].totalTime() < 0);
//  assert(m_bpReadIndex != m_bpLastIndex);
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  assert(m_bp[nextReadIndex].frequency() >= 0);
  m_current.setBreakpoint(0,0,
                          m_current.frequency() + m_freqHeight,
                          m_current.amplitude() + m_ampHeight,
                          m_current.phase() + m_phsHeight,
                          m_current.bw() + m_bwHeight);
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
    m_current.setBreakpoint(0,0,
                            m_bp[m_bpReadIndex].frequency(),
                            m_bp[m_bpReadIndex].amplitude(),
                            m_bp[m_bpReadIndex].phase(),
                            m_bp[m_bpReadIndex].bw() );
    updateDeltas();
  }
  assert(m_current.frequency() < 22050 && m_current.frequency() >= 0 && !isnan(m_current.amplitude()));
  return m_current;
}

void RtPartial::reset()
{
  m_bpLastIndex = 0;
  m_bpReadIndex = 0;
  int bpBufferSize = m_bp.size();
  // FIXME avoid allocation by clearing breakpoints manually
  m_bp.clear();
  m_bp.resize(bpBufferSize);  // To reset all breakpoint data
}

bool RtPartial::lastBreakpointAt(long samples)
{
  return samples == m_bp[m_bpLastIndex].timeSamples()
      && m_bp[m_bpLastIndex].frequency() != -1.0;
}

RtBreakPoint RtPartial::getLastBreakPoint()
{
  return m_bp[m_bpLastIndex];
}

bool RtPartial::isActive()
{
  if (m_bp[m_bpLastIndex].frequency() != -1) {
    return true;
  }
  return false;
}

void RtPartial::updateDeltas()
{
  assert(m_bpReadIndex < (int) m_bp.size());
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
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

void RtPartial::configure(int sampleRate, int bpBufferSize, double attTime)
{
  assert(bpBufferSize > 2);
  m_bp.resize(bpBufferSize);
  m_sampleRate = sampleRate;
  m_attTime = attTime;
  reset();
}
