
/**
\file randomstream.h
\brief Random Number Generator

Random Number Generator (Mersenne Twister).

\author Andres Cabrera
*/

#ifndef RANDOMSTREAM_H
#define RANDOMSTREAM_H

#include <vector>
#include <tr1/random>

/** \brief Random number generator
  \ingroup Generators
*/
class RandomStream
{
  public:
  /** \brief Constructor
  * \param seed random number initial seed
  */
    RandomStream(int seed = -1);

    /** \brief Calculate next random number
    * \return random number
    */
    double next();
  private:
    std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> > *m_mt; // Mersenne Twister generator
};

#endif // RANDOMSTREAM_H
