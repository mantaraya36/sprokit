
#ifndef RTPARTIAL_H
#define RTPARTIAL_H

#include <vector>

class RtBreakPoint
{
public:
  RtBreakPoint() {m_offset = 0; m_time = 0;
    m_frequency = -1.0; m_amplitude = 0; m_phase = 0; m_bw = 0;}
  RtBreakPoint(unsigned long  offset, unsigned long time,
               double frequency, double amplitude, double phase, double bw)
  {setBreakpoint(offset, time, frequency, amplitude, phase, bw);}

  unsigned long offset() {return m_offset;}
  unsigned long time() {return m_time;}
  double frequency() {return m_frequency;}
  double amplitude() {return m_amplitude;}
  double phase() {return m_phase;}
  double bw() {return m_bw;}

  void setBreakpoint(unsigned long offset, unsigned long time,
                     double frequency, double amplitude, double phase, double bw) {
    m_offset = offset; m_time = time;
    m_frequency = frequency; m_amplitude = amplitude; m_phase = phase; m_bw = bw; }

private:
  /// Offset in samples for break point
  unsigned long m_offset;
  /// time in samples for break point frame (without time reassignment offset)
  unsigned long m_time;
  double m_frequency;
  double m_amplitude;
  double m_phase;
  double m_bw;
};

class RtPartial
{
public:
    RtPartial(int sampleRate = -1, int bpBufferSize = 6, int hopSize = 256);

    void configure(int sampleRate, int bpBufferSize, int hopSize);
    /// The caller must ensure it is consuming breakpoints at the same speed as it is writing them
    void newBreakpoint(double timeOffsetSamples, unsigned long timeSamples,
                       double frequency, double amplitude, double phase, double bw);
    /// Partial has ended at previous break point. This function also scans for partials that are too short and prunes them
    void closePartial(unsigned long timeSamples);
    /// Get next value in breakpoint envelope
    RtBreakPoint next();
    /// Mark partial as free and reset internal state
    void reset();

    /// Returns whether partial has a breakpoint at time samples or later.
    bool hasBreakpointAt(unsigned long samples);
    /// Returns most recent breakpoint written. Should be used for debugging and testing only
    RtBreakPoint getLastBreakPoint();
    /// Frequency value for last written breakpoint
    double lastFrequency();
    /// Whether partial has any breakpoints which are not 0 frequency, and partial is not last one
    bool isActive();
    /// Whether partial is the last partial
    bool isLast();
    /// Mark this partial as the last partial on a list. The previous should be the last active partial.
    void setLast(bool last = true);

private:
    int m_sampleRate;
    std::vector<RtBreakPoint> m_bp;
    /// Holds the current interpolated values between current breakpoints
    RtBreakPoint m_current;
    /// Index of last breakpoint written
    int m_bpLastIndex;
    /// Index of current starting breakpoint. Interpolation is done towards the next index in the array
    int m_bpReadIndex;
    double m_ampHeight;
    double m_freqHeight;
    double m_phsHeight;
    double m_bwHeight;
    int m_hopSize;
    /// Time stamp in samples for last breakpoint written
    unsigned long m_lastIndexSamples;
    /// Counts ticks to jump to next breakpoint when hopsize is reached
    int m_counter;

    void updateDeltas();
};

#endif // RTPARTIAL_H
