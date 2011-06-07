
#include "randomspline.h"
#include <iostream>
#include <cassert>
#include <sys/time.h>

RandomSpline::RandomSpline(int seed)
{
  m_counter = 0;
  m_value = 0.0;
  m_limit = 1.0;
  m_maxJump = 0.3;
  m_minJump = 0.05;
  m_mode = REDUCE;
//  assert(m_limit > m_range);
  setNumPoints(64);
  if (seed < 0) {
    timeval tim;
    gettimeofday(&tim, NULL);
    seed = tim.tv_usec;
    std::cerr << "RandomSpline seed = " << seed << std::endl;
  }
  // variate_generator template is a handy wrapper class that combines
  // an engine and a distribution into a single function object
  // The range for the uniform real distribution default to between 0 and 1
  // the class generates values from a half-open interval
#ifdef USE_MERSENNE_TWISTER
  m_mt = new std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> >
         ( std::tr1::mt19937(seed), std::tr1::uniform_real<>() );
#else
  srand(seed);
#endif
  m_previousBreakpoint = m_startBreakpoint
                         = m_endBreakpoint = m_nextBreakpoint = 0.0;
//  newBreakpoint(); // Pre-fill breakpoint history
//  newBreakpoint(); // Pre-fill breakpoint history
  newBreakpoint(); // Pre-fill breakpoint history
  newBreakpoint(); // Pre-fill breakpoint history
}

double RandomSpline::next()
{
//  double oldvalue = m_value;
  if (m_counter >= m_numPoints) { // Time to generate a new value
    newBreakpoint();
    m_counter = 0;
  }
//  m_value = m_startBreakpoint + ( (m_endBreakpoint - m_startBreakpoint)
//                 * (m_counter / (double) m_numPoints) );
  m_value = cubicInterpolation(m_counter / (double) m_numPoints);
  m_counter++;
//  assert(fabs(m_value - oldvalue) < 0.01);
  return m_value;
}

void RandomSpline::newBreakpoint()
{
  double base, temprange;
  double newValue = m_nextBreakpoint;
  temprange = m_maxJump * 2;
  if (m_mode == CLAMP) {
    if (m_nextBreakpoint > 0) { // positive
      base = (m_nextBreakpoint < m_limit - m_maxJump ? m_nextBreakpoint - m_maxJump : m_limit - temprange);
    }
    else { // negative
      base = (m_nextBreakpoint > -m_limit + m_maxJump ? m_nextBreakpoint - m_maxJump : -m_limit);
    }
  }
  else if (m_mode == SLIDE) {
//    double centre = m_nextBreakpoint * (m_limit - m_maxJump);
//    base = centre - m_maxJump;
  }
  else if (m_mode == REDUCE) {
    if (m_nextBreakpoint >= 0) { // positive
      base = m_nextBreakpoint - m_maxJump;
      temprange = (m_nextBreakpoint + m_maxJump < m_limit ? temprange : m_limit - m_nextBreakpoint + m_maxJump);
    }
    else { // negative
      base = (m_nextBreakpoint > -m_limit + m_maxJump ? m_nextBreakpoint - m_maxJump : -m_limit);
      temprange = (m_nextBreakpoint > -m_limit + m_maxJump ? temprange : m_limit + m_nextBreakpoint + m_maxJump);
    }
  }
  m_previousBreakpoint = m_startBreakpoint;  // Old history
  m_startBreakpoint = m_endBreakpoint;
  m_endBreakpoint = m_nextBreakpoint;
  while (fabs(newValue - m_nextBreakpoint) < m_minJump) {
#ifdef USE_MERSENNE_TWISTER
    newValue = base + ( (*m_mt)() * temprange); // Upcoming value
#else
    newValue = base + (temprange * rand()/(double)RAND_MAX);
#endif
  }
  m_nextBreakpoint = newValue;
  assert(m_nextBreakpoint <= m_limit && m_nextBreakpoint >= -m_limit);
  // Calculate new coefficients for interpolation
  m_P = (m_nextBreakpoint - m_endBreakpoint) - (m_previousBreakpoint - m_startBreakpoint);
  m_Q = (m_previousBreakpoint - m_startBreakpoint) -m_P;
  m_R = m_endBreakpoint - m_previousBreakpoint;
  m_S = m_startBreakpoint;
}

double RandomSpline::cubicInterpolation(double fraction)
{
  return m_P * fraction *fraction*fraction
      + m_Q * fraction * fraction + m_R* fraction + m_S;
}
