
#ifndef RTPARTIAL_H
#define RTPARTIAL_H

#include <vector>

#include "oscillator.h"

class RtPartial;

class PartialNode {
public:
  RtPartial *partial;
  int number;
  PartialNode *next;
};

/// \todo a PartialNode set could be included here to avoid having to do dynamic allocation when a new partial is created
class PartialCollection
{
public:
  int partialCount;
  PartialNode *partialsHead;
  PartialNode *freeNodes;
};

class RtBreakPoint
{
public:
  RtBreakPoint(long  offsetSamples = 0, long time = - 999999,
               double frequency = -1.0, double amplitude = 0.0,
               double phase = 0.0, double bw = 0.0)
  {setBreakpoint(offsetSamples, time, frequency, amplitude, phase, bw);}

  long offsetSamples() {return m_offsetSamples;}
  long timeSamples() {return m_timeSamples;}
  long totalTimeSamples() {return m_timeSamples + m_offsetSamples;}
  double frequency() {return m_frequency;}
  double amplitude() {return m_amplitude;}
  double phase() {return m_phase;}
  double bw() {return m_bw;}
  void reset() {setBreakpoint(0,-999999,-1, 0, 0, 0);}

  void setBreakpoint(long offsetSamples, long time,
                     double frequency, double amplitude, double phase, double bw) {
    m_offsetSamples = offsetSamples; m_timeSamples = time;
    m_frequency = frequency; m_amplitude = amplitude; m_phase = phase; m_bw = bw; }

private:
  /// Offset in samples for break point
  long m_offsetSamples;
  /// time in samples for break point frame (without time reassignment offset)
  long m_timeSamples;
  double m_frequency;
  double m_amplitude;
  double m_phase;
  double m_bw;
};

/// \todo take time offset in samples instead of seconds. This needs deeper modification of Loris
class RtPartial
{
public:
    RtPartial(int sampleRate = -1, int bpBufferSize = 64);
    ~RtPartial();

    /// Configure the partial
    void configure(int sampleRate, int bpBufferSize, double attTime,
                   double closeTime);
    /// The caller must ensure it is consuming breakpoints at the same speed as it is writing them
    /// timeOffset is in seconds while timeSamples is in samples (to avoid deeper changes in Loris for now
    void newBreakpoint(int timeOffsetSamples, long timeSamples,
                       double frequency, double amplitude, double phase, double bw);
    /// Start a partial, making a breakpoint for its attack and compensating for the small phase deviation
    void startTrack(int timeOffsetSamples, long timeSamples,
                    double frequency, double amplitude, double phase, double bw);
    /// Partial has ended at last break point.
    void closeTrack();
    /// True if partial has closed and it has reached an amplitude of 0 for the current value.
    bool hasFinished();
    /// Get next value in breakpoint envelope. Must be called every sample when partial is active, like a ticker.
    RtBreakPoint next(long timeSamples);
    /// Mark partial as free and reset internal state
    void reset();

    /// Returns whether partial's last breakpoint occured at samples, without considering the offset.
    bool lastBreakpointAt(long samples);
    /// Returns most recent breakpoint written.
    RtBreakPoint getLastBreakPoint();
    /// Whether partial has any breakpoints which are not 0 frequency, and partial is not last one
    bool isActive();
	/// Number of breakpoints written to the partial (not counting breakpoints created for fade in and pade out)
	long numBreakpoints();

    void printDebug();
    /// C Array containing the oscillators associated with this partial. Must be allocated and initialized externally
    Oscillator *m_oscillators;

private:

    int m_sampleRate;
    std::vector<RtBreakPoint> m_bp;
    /// Holds the current interpolated values between current breakpoints
    RtBreakPoint m_current;
    /// Index of last breakpoint written
	int m_bpNextIndex;
    /// Index of current starting breakpoint. Interpolation is done towards the next index in the array
    int m_bpReadIndex;
	/// Number of "true" breakpoints written to partial track
	long m_bpCount;

	// Deltas for interpolation
    double m_ampHeight;
    double m_freqHeight;
    double m_phsHeight;
    double m_bwHeight;

    /// Attack time for new partials. Currently used for ramp time when a new break point has an earlier time than a previous one.
    double m_attTime;
    /// Closing time for partials
    double m_closeTime;

    void updateDeltas();
};

#endif // RTPARTIAL_H
