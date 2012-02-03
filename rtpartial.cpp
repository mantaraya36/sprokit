

#include "rtpartial.h"
#include <cassert>
#include <iostream>
#include <math.h>

RtPartial::RtPartial(int sampleRate, int bpBufferSize)
{
	m_oscillators = 0;
	configure(sampleRate, bpBufferSize, 0.01, 0.01);

	m_current.setBreakpoint(0,0,
							0,
							0,0,
							0);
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
	int cur = m_bpNextIndex;
	int prev = m_bpNextIndex - 1;
	if (prev == -1) {
		prev = m_bp.size() - 1;
	}
	m_bp[cur].setBreakpoint(newOffset, timeSamples,
							frequency, amplitude, phase, bw);
	m_bpCount++;
	m_bpNextIndex++;
	if (m_bpNextIndex == (int) m_bp.size()) {
		m_bpNextIndex = 0;
	}

	while (m_bp[prev].totalTimeSamples() > m_bp[cur].totalTimeSamples()) { // Newer partials can have an earlier time, so swap their contents but not their timeSamples
		RtBreakPoint bpprev = m_bp[prev];
		RtBreakPoint bpcur = m_bp[cur];
		assert(bpprev.frequency() != -1);
		// switch the breakpoint data.
		long separation =  bpcur.timeSamples() - bpprev.timeSamples();
		assert(separation > 0);
		m_bp[prev].setBreakpoint(separation + bpcur.offsetSamples(),
								 bpprev.timeSamples(),
								 bpcur.frequency(), bpcur.amplitude(),
								 bpcur.phase(), bpcur.bw());
		m_bp[cur].setBreakpoint(bpprev.offsetSamples() - separation,
								bpcur.timeSamples(),
								bpprev.frequency(), bpprev.amplitude(),
								bpprev.phase(), bpprev.bw());
		cur--; prev--;
		if (cur == -1) {
			cur = m_bp.size() - 1;
		}
		if (prev == -1) {
			prev = m_bp.size() - 1;
		}
		if (m_bp[prev].amplitude() == 0.0) { // Must move attack to before this new breakpoint
			// Should the starting phase be adjusted, or can we keep the phase for the earlier partial?
			m_bp[prev].setBreakpoint(m_bp[cur].offsetSamples() - (m_attTime *m_sampleRate),
									 m_bp[cur].timeSamples(),
									 m_bp[cur].frequency(), 0,0,0);
			break;
		}
	}
}

void RtPartial::startTrack(int timeOffsetSamples, long timeSamples,
						   double frequency, double amplitude,
						   double phase, double bw)
{
	double prevphase = phase - (2 * M_PI * frequency * m_attTime);
	while (prevphase < 0) {
		prevphase += 2 * M_PI;
	}
	newBreakpoint(timeOffsetSamples - (m_attTime*m_sampleRate), timeSamples,
				  frequency, 0.0, prevphase, bw); // Dummy needed for reading since first read index is discarded
	newBreakpoint(timeOffsetSamples - (m_attTime*m_sampleRate), timeSamples,
				  frequency, 0.0, prevphase, bw);
	newBreakpoint(timeOffsetSamples, timeSamples,
				  frequency, amplitude, phase, bw);
	m_bpCount -= 2; // remove "not-real" breakpoints
//	m_current.setBreakpoint(0,0,frequency,0,0,0);
	m_ampHeight = m_freqHeight = m_phsHeight = m_bwHeight = 0.0;
}

void RtPartial::closeTrack()
{
	int lastIndex = m_bpNextIndex - 1;
	if (lastIndex == -1) {
		lastIndex = m_bp.size() - 1;
	}
	double lastFreq = m_bp[lastIndex].frequency();
	if (lastFreq == -1) { // Partial has already been closed
		return;
	}
	//  int checkIndex = lastIndex - 2; // TO check if partial is too short
	//  while (checkIndex < 0) {
	//    checkIndex = m_bp.size() + checkIndex;
	//  }
	/// \todo these values (10000, 20000) are designed to fill two buffers, and made intentionally large but it might be good to relate them to buffer sizes just to be clean
	newBreakpoint(m_bp[lastIndex].offsetSamples() + (m_closeTime*m_sampleRate),
				  m_bp[lastIndex].timeSamples(),
				  m_bp[lastIndex].frequency(),0,0,0); // Must retain frequency while fading out
	newBreakpoint(m_bp[lastIndex].offsetSamples() + (m_closeTime*m_sampleRate) + 10000,
				  m_bp[lastIndex].timeSamples(),
				  m_bp[lastIndex].frequency(),0,0,0); // Must retain frequency while fading out
	newBreakpoint(m_bp[lastIndex].offsetSamples() + (m_closeTime*m_sampleRate) + 20000,
				  m_bp[lastIndex].timeSamples(),
				  -1,0,0,0); // Mark end
}

bool RtPartial::hasFinished()
{
	int nextReadIndex = m_bpReadIndex + 1;
	if (nextReadIndex == (int) m_bp.size()) {
		nextReadIndex = 0;
	}
	if (m_bp[nextReadIndex].frequency() == -1 && m_bp[m_bpReadIndex].frequency() != -1) {
		return true;
	}
	return false;
}

/// \todo phase is currently not being counted here, as it starts at 0 always
RtBreakPoint RtPartial::next(long timeSamples)
{
	assert(m_oscillators != 0);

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
	int nextReadIndex = m_bpReadIndex + 1;
	if (nextReadIndex == (int) m_bp.size()) {
		nextReadIndex = 0;
	}
	while (timeSamples >= m_bp[nextReadIndex].totalTimeSamples()) {  // Reached next breakpoint
		m_bp[m_bpReadIndex].reset(); // Clear used breakpoint
		m_bpReadIndex = nextReadIndex;
		nextReadIndex = m_bpReadIndex + 1;
		if (nextReadIndex == (int) m_bp.size()) {
			nextReadIndex = 0;
		}
		if (m_bp[nextReadIndex].frequency() == -1) { // Partial has ended
			assert(m_current.amplitude() == 0);
			return m_current;
		} else {
			assert(m_bp[m_bpReadIndex].frequency() != -1);
			//    std::cerr << "RtPartial::next " <<timeSamples << "-" << m_bp[m_bpReadIndex].frequency() << "  " <<m_bp[m_bpReadIndex].amplitude() << std::endl;
			if (m_bp[m_bpReadIndex].amplitude() == 0) { // Partial is starting
				m_current.setBreakpoint(0,0,
										m_bp[m_bpReadIndex].frequency(),
										m_bp[m_bpReadIndex].amplitude(),
										m_bp[m_bpReadIndex].phase(),
										m_bp[m_bpReadIndex].bw() );
			} else { // Lock phase to start phase if continuing
				m_current.setBreakpoint(0,0,
										m_bp[m_bpReadIndex].frequency(),
										m_bp[m_bpReadIndex].amplitude(),
										m_current.phase(),
										m_bp[m_bpReadIndex].bw() );
			}
			updateDeltas();
		}
	}
	// \todo frequencies here can actually be greater than 22050!
	assert(m_current.frequency() < 22050 && m_current.frequency() >= 0 && !isnan(m_current.amplitude()));
	return m_current;
}

void RtPartial::reset()
{
	m_bpNextIndex = 0;
	m_bpReadIndex = 0;
	m_bpCount = 0;
	for (unsigned int i = 0; i < m_bp.size(); i++) {
		m_bp[i].reset();
	}
}

bool RtPartial::lastBreakpointAt(long samples)
{
	int lastIndex = m_bpNextIndex - 1;
	if (lastIndex == -1) {
		lastIndex = m_bp.size() - 1;
	}
	return samples == m_bp[lastIndex].timeSamples();
}

RtBreakPoint RtPartial::getLastBreakPoint()
{
	int lastIndex = m_bpNextIndex - 1;
	if (lastIndex == -1) {
		lastIndex = m_bp.size() - 1;
	}
	return m_bp[lastIndex];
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
	int lastIndex = m_bpNextIndex - 1;
	if (lastIndex == -1) {
		lastIndex = m_bp.size() - 1;
	}
	int index = m_bpReadIndex;
	while ( index != lastIndex ) {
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
	assert(width >= 0);
	assert(m_bp[nextReadIndex].frequency() != -1);
	if (width == 0) {
		width = 1; /* this will cause a slight skew of one sample in respect to the next value, but it shouldn't matter much */
	}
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
	setAttackTime(attTime);
	setReleaseTime(closeTime);
	reset();
}

long RtPartial::numBreakpoints()
{
	return m_bpCount;
}

void RtPartial::setAttackTime(double attTime)
{
	m_attTime = attTime;
}

void RtPartial::setReleaseTime(double relTime)
{
	m_closeTime = relTime;
}
