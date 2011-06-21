

#include "rtpartial.h"
#include <cassert>
#include <iostream>
#include <math.h>


/// \todo Need to sort out fade in for start of partials.
RtPartial::RtPartial(int sampleRate, int bpBufferSize)
{
  m_oscillators = 0;
  configure(sampleRate, bpBufferSize, 0.01, 0.01);
}

RtPartial::~RtPartial()
{

}

void RtPartial::newBreakpoint(int timeOffsetSamples, long timeSamples,
                              double frequency, double amplitude,
                              double phase, double bw)
{
//  if ( (m_bpLastIndex + 2) % m_bp.size() == m_bpReadIndex) {
//    std::cerr << "RtPartial::newBreakpoint buffer overflow at " << timeSamples << std::endl;
//  }
  assert(frequency >= -1);
  int newOffset = timeOffsetSamples;
  int cur = m_bpLastIndex;
  int next = m_bpLastIndex + 1;
  if (next == (int) m_bp.size()) {
    next = 0;
  }
  m_bpLastIndex = next;
  assert(m_bpLastIndex != m_bpReadIndex); // Buffer full
  assert(m_bp[next].frequency() == -1); // Shouldn't reach null breakpoint
  m_bp[next].setBreakpoint(newOffset, timeSamples,
                           frequency, amplitude, phase, bw);
  while (m_bp[cur].totalTimeSamples() > m_bp[next].totalTimeSamples()) { // Later partials can have an earlier time, so swap their contents but not their timeSamples
    RtBreakPoint bpcur = m_bp[cur];
    RtBreakPoint bpnext = m_bp[next];
    assert(m_bp[cur].frequency() != -1);
    if (m_bp[cur].amplitude() == 0.0) { // Must move attack to before this new breakpoint
      m_bp[cur].setBreakpoint(bpnext.offsetSamples() - (m_attTime *m_sampleRate),
                              bpnext.timeSamples(),
                              bpnext.frequency(), 0,0,0);
    }
    else { // Otherwise just switch the breakpoint data.
      long separation =  bpnext.timeSamples() - bpcur.timeSamples();
      assert(separation > 0);
      m_bp[cur].setBreakpoint(separation - bpnext.offsetSamples(),
                              bpcur.timeSamples(),
                              bpnext.frequency(), bpnext.amplitude(),
                              bpnext.phase(), bpnext.bw());
      m_bp[next].setBreakpoint(bpcur.offsetSamples() - separation,
                               bpnext.timeSamples(),
                               bpcur.frequency(), bpcur.amplitude(),
                               bpcur.phase(), bpcur.bw());
      cur--; next--;
      if (cur == -1) {
        cur = m_bp.size() - 1;
      }
      if (next == -1) {
        next = m_bp.size() - 1;
      }
    }
  }
  if (m_bp[cur].totalTimeSamples() == m_bp[next].totalTimeSamples()) { // This can actually happen anywhere!
    RtBreakPoint bpnext = m_bp[next];
    m_bp[next].setBreakpoint(bpnext.offsetSamples() + 1, bpnext.timeSamples(),
                             bpnext.frequency(), bpnext.amplitude(),
                             bpnext.phase(), bpnext.bw());
  }
}

void RtPartial::startTrack(int timeOffsetSamples, long timeSamples,
                           double frequency, double amplitude,
                           double phase, double bw)
{
  double prevphase = phase - (2 * M_PI * frequency * m_attTime);
  newBreakpoint(timeOffsetSamples - (m_attTime*m_sampleRate), timeSamples,
                frequency, 0.0, prevphase, bw);
  newBreakpoint(timeOffsetSamples, timeSamples,
                frequency, amplitude, phase, bw);
  m_current.setBreakpoint(0,0,0,0,0,0);
  m_ampHeight = m_freqHeight = m_phsHeight = m_bwHeight = 0.0;
}

void RtPartial::closeTrack()
{
  double lastFreq = m_bp[m_bpLastIndex].frequency();
  int checkIndex = m_bpLastIndex- 2;
  while (checkIndex < 0) { // TO check if partial is too short
    checkIndex = m_bp.size() + checkIndex;
  }
  if (m_bp[checkIndex].frequency() == -1) { // This means the partial started only in the previous frame time
    assert(m_bp[(checkIndex + 1)%m_bp.size()].amplitude() == 0); // Buffer underrun
    reset(); // Destroy the partial
    return;
  }
  if (lastFreq > 0) {
    newBreakpoint(m_bp[m_bpLastIndex].offsetSamples() + (m_closeTime*m_sampleRate),
                  m_bp[m_bpLastIndex].timeSamples(),
                  m_bp[m_bpLastIndex].frequency(),0,0,0); // Must retain frequency while fading out
    newBreakpoint(m_bp[m_bpLastIndex].offsetSamples() + (m_closeTime*m_sampleRate) + 44000,
                  m_bp[m_bpLastIndex].timeSamples(),
                  m_bp[m_bpLastIndex].frequency(),0,0,0); // Must retain frequency while fading out
    newBreakpoint(m_bp[m_bpLastIndex].offsetSamples() + (m_closeTime*m_sampleRate) + 88200,
                  m_bp[m_bpLastIndex].timeSamples(),
                  -1,0,0,0); // Mark end
  }
}

bool RtPartial::hasFinished()
{
  int index = m_bpReadIndex + 2;
  while (index >= (int) m_bp.size()) {
    index -= m_bp.size();
  }
//  if (m_bp[(m_bpReadIndex + 2)%m_bp.size()].frequency() == -1) {
  if (m_bp[index].frequency() == -1) {
    return true;
  }
  return false;
}

/// \todo phase is currently not being counted here, as it starts at 0 always
RtBreakPoint RtPartial::next(long timeSamples)
{
  assert(m_oscillators != 0);
  assert(m_bpReadIndex != m_bpLastIndex);
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  if (m_bp[nextReadIndex].frequency() == -1) { // Partial has ended
    return m_current;
  }
//  m_current.setBreakpoint(0,0,
//                          m_current.frequency() + m_freqHeight,
//                          m_current.amplitude() + m_ampHeight,
//                          m_current.phase() + m_phsHeight,
//                          m_current.bw() + m_bwHeight);
  // Lock phase to initial value
  m_current.setBreakpoint(0,0,
                          m_current.frequency() + m_freqHeight,
                          m_current.amplitude() + m_ampHeight,
                          m_current.phase(),
                          m_current.bw() + m_bwHeight);
  while (timeSamples >= m_bp[nextReadIndex].totalTimeSamples()) {  // Reached next breakpoint
    m_bp[m_bpReadIndex].reset(); // Clear used breakpoint
    m_bpReadIndex++;
    if (m_bpReadIndex == (int) m_bp.size()) {
      m_bpReadIndex = 0;
    }
    nextReadIndex = m_bpReadIndex + 1;
    if (nextReadIndex == m_bp.size()) {
      nextReadIndex = 0;
    }
//    std::cerr << "RtPartial::next " <<timeSamples << "-" << m_bp[m_bpReadIndex].frequency() << "  " <<m_bp[m_bpReadIndex].amplitude() << std::endl;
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
  for (unsigned int i = 0; i < m_bp.size(); i++) {
    m_bp[i].reset();
  }
}

bool RtPartial::lastBreakpointAt(long samples)
{
  return samples == m_bp[m_bpLastIndex].timeSamples();
}

RtBreakPoint RtPartial::getLastBreakPoint()
{
  return m_bp[m_bpLastIndex];
}

bool RtPartial::isActive()
{
  for (unsigned int i = 0; i < m_bp.size(); i++) {
    if (m_bp[i].frequency() != -1) {
      return true;
    }
  }
  return false;
}

void RtPartial::printDebug()
{
  int index = m_bpReadIndex;
  while ( index != m_bpLastIndex ) {
    RtBreakPoint bp = m_bp[index];
    std::cerr << "BP " << index  << ":" << m_bp[index].totalTimeSamples() << "-" << m_bp[index].frequency() << ".." << m_bp[index].amplitude() << std::endl;
    index++;
    while (index > (int) m_bp.size()) {
      index -= m_bp.size();
    }
  }
}

void RtPartial::updateDeltas()
{
  assert(m_bpReadIndex < (int) m_bp.size());
  unsigned int nextReadIndex = m_bpReadIndex + 1;
  if (nextReadIndex == m_bp.size()) {
    nextReadIndex = 0;
  }
  long width = m_bp[nextReadIndex].totalTimeSamples() - m_bp[m_bpReadIndex].totalTimeSamples();
  assert(width != 0);
  assert(m_bp[nextReadIndex].frequency() != -1);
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

void RtPartial::configure(int sampleRate, int bpBufferSize, double attTime,
                          double closeTime)
{
  assert(bpBufferSize > 2);
  m_bp.resize(bpBufferSize);
  m_sampleRate = sampleRate;
  m_attTime = attTime;
  m_closeTime = closeTime;
  reset();
}
