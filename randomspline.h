
/**
\file randomspline.h
\brief Random Spline Generator

Random Spline Generator

\author Andres Cabrera
*/

#ifndef RANDOMSPLINE_H
#define RANDOMSPLINE_H

#include <tr1/random>

typedef enum {
  CLAMP,
  SLIDE,
  REDUCE,
  NONE,
  NOCHANGE
}  ConstraintMode;

/** \brief Random spline generator
  \ingroup Generators
*/
class RandomSpline
{
  public:
    RandomSpline(int seed = 0);

    /** \brief Set number of points between random breakpoints
    * \param numPoints number of points
    */
    void setNumPoints(int numPoints) {m_numPoints = numPoints;}

    /** \brief Set randomness range
      \param Size of the range within which a new random value must lie
    */
    void setRange(double range) {m_range = range;}


    /** \brief Set the constraints for spline randomness
    * \param limit The bipolar limit for the curve value
    * \param mode Constraint mode (how the constraint value should be avoided)
    */
    void setConstraints(double limit, ConstraintMode mode = NOCHANGE) {
      m_limit = limit;
      if (mode != NOCHANGE) {
        m_mode = mode;
      }
    }

    /** \brief Calculate next sample for the spline
    * \return output sample, always in the bipolar range (-1, 1)
    */
    double next();

  private:
    /// Produce a new breakpoint moving previous ones in breakpoint history
    void newBreakpoint();

    /// Current interpolated value
    double m_value;
    /// Previous Breakpoint
    double m_previousBreakpoint;
    /// Current start Breakpoint
    double m_startBreakpoint;
    /// Current end Breakpoint
    double m_endBreakpoint;
    /// Next Breakpoint
    double m_nextBreakpoint;
    /// Limit value (bipolar)
    double m_limit;
    /// Random jump range
    double m_range;
    /// Constraint mode
    ConstraintMode m_mode;
    /// Number of points between new breakpoint
    int m_numPoints;
    /// Mersenne Twister generator
    std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> > *m_mt;

    /// Number of samples generated since last breakpoint
    int m_counter;
};

#endif // RANDOMSPLINE_H
