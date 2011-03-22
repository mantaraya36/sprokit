
#include "randomspline.h"

RandomSpline::RandomSpline(int seed)
{
  m_counter = 0;
  m_value = 0;
  m_limit = 1;
  m_mode = REDUCE;
  setNumPoints(64);
  if (seed < 0) {
    seed = time(NULL);
  }
  // variate_generator template is a handy wrapper class that combines
  // an engine and a distribution into a single function object
  // The range for the uniform real distribution default to between 0 and 1
  // the class generates values from a half-open interval
  m_mt = new std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> >
         ( std::tr1::mt19937(seed), std::tr1::uniform_real<>() );
  newBreakpoint();
  newBreakpoint();
  newBreakpoint();
  newBreakpoint(); // Pre-fill breakpoint history
}

/// \todo Use spline or quadratic interpolation instead of linear.
double RandomSpline::next()
{
  if (m_counter >= m_numPoints) { // Time to generate a new value
    newBreakpoint();
    m_counter = 0;
  }
  else {  // No new value, just continue interpolating between available values
    m_value = m_startBreakpoint + ( (m_endBreakpoint - m_startBreakpoint)
                                    * (m_counter / m_numPoints) );
    m_counter++;
  }
  return 0.0;
}

void RandomSpline::newBreakpoint()
{
  double base;
  double rangedivtwo = m_range * 0.5;
  if (m_mode == CLAMP) {
    if (m_value > 0) { // positive
      base = (m_value < 1 - rangedivtwo ? m_value - rangedivtwo : 1 - rangedivtwo);
    }
    else { // negative
      base = (m_value > -1 + rangedivtwo ? m_value - rangedivtwo : -1 + rangedivtwo);
    }
  }
  else if (m_mode == SLIDE) {
    double rangedivtwo = m_range * 0.5;
    double centre = m_value * (1 - rangedivtwo);
    base = centre - rangedivtwo;
  }
  else if (m_mode == REDUCE) {
    if (m_value > 0) { // positive
      base = m_value - rangedivtwo;
      m_range = (m_value < 1 - rangedivtwo ? m_range : 1 - m_value + rangedivtwo);
    }
    else { // negative
      base = (m_value > -1 + rangedivtwo ? m_value - rangedivtwo : -1);
      m_range = (m_value > -1 + rangedivtwo ? m_range : 1 + m_value + rangedivtwo);
    }
  }
  m_previousBreakpoint = m_startBreakpoint;
  m_startBreakpoint = m_endBreakpoint;
  m_endBreakpoint = m_nextBreakpoint;
  m_nextBreakpoint = base + ( (*m_mt)() * m_range);
}
