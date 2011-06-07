
/**
\file randomspline.h
\brief Random Spline Generator

Random Spline Generator

\author Andres Cabrera
*/

#ifndef RANDOMSPLINE_H
#define RANDOMSPLINE_H

#define USE_MERSENNE_TWISTER

#ifdef USE_MERSENNE_TWISTER
#include <tr1/random>
#endif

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
    RandomSpline(int seed = -1);

    /** \brief Set number of points between random breakpoints
    * \param numPoints number of points
    */
    void setNumPoints(int numPoints) {m_numPoints = numPoints;}

    /** \brief Set maximum jump
    */
    void setMaxJump(double jump) {m_maxJump = jump;}

    /** \brief Set minimum jump
    */
    void setMinJump(double jump) {m_minJump = jump;}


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
    /// Produce a new breakpoint for variable m_nextBreakpoint moving previous ones in breakpoint history
    void newBreakpoint();

    double cubicInterpolation(double fraction);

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
    /// Coefficients for cubic spline interpolation
    double m_P, m_Q, m_R, m_S;
    /// Limit value (bipolar)
    double m_limit;
    /// Maximum jump
    double m_maxJump;
    /// Minimum jump
    double m_minJump;
    /// Constraint mode
    ConstraintMode m_mode;
    /// Number of points between new breakpoint
    int m_numPoints;
#ifdef USE_MERSENNE_TWISTER
    /// Mersenne Twister generator
    std::tr1::variate_generator< std::tr1::mt19937, std::tr1::uniform_real<> > *m_mt;
#endif
    /// Number of samples generated since last breakpoint
    int m_counter;
};

#endif // RANDOMSPLINE_H
