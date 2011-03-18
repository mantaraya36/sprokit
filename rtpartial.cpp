

#include "rtpartial.h"
#include <cassert>
#include <iostream>

RtPartial::RtPartial(int sampleRate, int bpBufferSize, int hopSize)
{
  configure(sampleRate, bpBufferSize, hopSize);
  reset();
}

void RtPartial::configure(int sampleRate, int bpBufferSize, int hopSize)
{
  assert(bpBufferSize > 2);
  m_bp.resize(bpBufferSize);
  m_sampleRate = sampleRate;
  m_hopSize = hopSize;
}

void RtPartial::newBreakpoint(double timeOffset, unsigned long timeSamples,
                              double frequency, double amplitude, double phase, double bw)
{
  if (m_bpLastIndex + 1 == m_bpReadIndex) {
    std::cerr << "RtPartial::newBreakpoint Error: write breakpoint before finishing read!" << std::endl;
  }
  m_bpLastIndex++;
  if (m_bpLastIndex == m_bp.size()) {
    m_bpLastIndex = 0;
  }
  m_bp[m_bpLastIndex].setBreakpoint(timeOffset, timeSamples,
                                   frequency, amplitude, phase, bw);
  m_lastIndexSamples = timeSamples;
}

double RtPartial::next()
{
  double value;
  double width = m_hopSize; // Eventually use the time offsets when issues with breakpoint precedence conflicts are sorted
  // Must first check if there are enough breakpoints accumulated
  m_counter++;
  if (m_counter == m_hopSize) {
    m_counter = 0;
    m_bpReadIndex++;
    if (m_bpReadIndex == m_bp.size()) {
      m_bpReadIndex = 0;
    }
    m_bpNextReadIndex++;
    if (m_bpNextReadIndex == m_bp.size()) {
      m_bpNextReadIndex = 0;
    }
   m_ampHeight = m_bp[m_bpNextReadIndex].amplitude()
                       - m_bp[m_bpReadIndex].amplitude();
   m_freqHeight = m_bp[m_bpNextReadIndex].frequency()
                       - m_bp[m_bpReadIndex].frequency();
   m_phsHeight = m_bp[m_bpNextReadIndex].phase()
                       - m_bp[m_bpReadIndex].phase();
   m_bwHeight = m_bp[m_bpNextReadIndex].bw()
                       - m_bp[m_bpReadIndex].bw();
  }
  return value;
}

void RtPartial::reset()
{
  m_lastIndexSamples = 0;
  m_bpLastIndex = m_bp.size() - 1;
  m_bpReadIndex = 0;
  m_bpNextReadIndex = m_bpReadIndex + 1;
  m_counter = 0;
}

void RtPartial::fillBuffer(double *buf, int nsamps)
{
  while (nsamps-- > 0) {
    *buf++ = next();
  }
}

bool RtPartial::hasBreakpointAt(unsigned long samples)
{
  return samples < m_lastIndexSamples;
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
