/**
\todo Add Low pass filter to noise signal
*/

#include "randomstream.h"
#include <ctime>

RandomStream::RandomStream(int seed)
{
  
  if (seed < 0) {
    seed = time(NULL);
  }
  // variate_generator template is a handy wrapper class that combines
  // an engine and a distribution into a single function object
  // The range for the uniform real distribution default to between 0 and 1
  // the class generates values from a half-open interval
  m_mt = new std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> >
         ( std::tr1::mt19937(seed), std::tr1::uniform_real<>() );
}

double RandomStream::next()
{
  double val = (*m_mt)();
  return val;
}

