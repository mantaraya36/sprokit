
#include "randomspline.h"


/// \todo Make range configurable
RandomSpline::RandomSpline(int seed)
{
  m_counter = 0;
  m_value = 0.0;
  m_limit = 1.0;
  m_range = 0.3;
  m_mode = CLAMP;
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
  newBreakpoint(); // Pre-fill breakpoint history
}

/// \todo Use spline or quadratic interpolation instead of linear.
double RandomSpline::next()
{
  if (m_counter >= m_numPoints) { // Time to generate a new value
    newBreakpoint();
    m_counter = 0;
  }
  m_value = m_startBreakpoint + ( (m_endBreakpoint - m_startBreakpoint)
                 * (m_counter / m_numPoints) );
  m_counter++;
  return m_value;
}

void RandomSpline::newBreakpoint()
{
  double base, temprange;
  double rangedivtwo = m_range * 0.5;
  temprange = m_range;
  if (m_mode == CLAMP) {
    if (m_value > 0) { // positive
      base = (m_value < m_limit - rangedivtwo ? m_value - rangedivtwo : m_limit - rangedivtwo);
    }
    else { // negative
      base = (m_value > -m_limit + rangedivtwo ? m_value - rangedivtwo : -m_limit + rangedivtwo);
    }
  }
  else if (m_mode == SLIDE) {
    double rangedivtwo = m_range * 0.5;
    double centre = m_value * (m_limit - rangedivtwo);
    base = centre - rangedivtwo;
  }
  else if (m_mode == REDUCE) {
    if (m_value >= 0) { // positive
      base = m_value - rangedivtwo;
      temprange = (m_value < m_limit - rangedivtwo ? m_range : m_limit - m_value + rangedivtwo);
    }
    else { // negative
      base = (m_value > -m_limit + rangedivtwo ? m_value - rangedivtwo : -m_limit);
      temprange = (m_value > -m_limit + rangedivtwo ? m_range : m_limit + m_value + rangedivtwo);
    }
  }
  m_previousBreakpoint = m_startBreakpoint;  // Old history
  m_startBreakpoint = m_endBreakpoint;
  m_endBreakpoint = m_nextBreakpoint;
  m_nextBreakpoint = base + ( (*m_mt)() * temprange); // Upcoming value
}
