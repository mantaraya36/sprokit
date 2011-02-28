/**
\author Andres Cabrera
*/

#include "lpfilter.h"
#include <math.h>
#include <cassert>
#include <cstdlib>

LPFilter::LPFilter(double cutFreq)
{
  m_order = 4;
  m_a = (double *) calloc(m_order, sizeof(double));
  m_b = (double *) calloc(m_order, sizeof(double));
  m_xz = (double *) calloc(m_order, sizeof(double));
  m_yz = (double *) calloc(m_order, sizeof(double));
  //  Chebychev order 3, cutoff 500, ripple -1.
  //
  //  Coefficients obtained from http://www.cs.york.ac.uk/~fisher/mkfilter/
  //  Digital filter designed by mkfilter/mkshape/gencode   A.J. Fisher
  //
  m_gain = 6. / 4.663939184e+04;
  m_a[0] = (double) 1.0 ;
  m_a[1] = (double) 3.0;
  m_a[2] = (double) 3.0;
  m_a[3] = (double) 1.0;
  m_b[0] = (double) 1.0;
  m_b[1] = (double) -2.9258684252;
  m_b[2] = (double) 2.8580608586;
  m_b[3] = (double) -0.9320209046;

//  assert(fmod(npol,2.0) != 0.0); // Number of poles must be even
//  double nsec = (int)(npol*0.5);
//  double eps = sqrt(1.0/(pow(10.0,-(sbr/10.0))-1.0));
//  double alpha = 0.5/nsec*log(1.0/eps + sqrt(1.0/eps/eps +1.0));
//  double zeta = PI*(0.5)/(2.0);
//  double beta = PI*(0.5)/(2.0) + 0.5;
//  double alpha0 = sinh(alpha)*cos(beta);
//  double beta0 = cosh(alpha)*sin(beta);
//  double delta2_0 = cos(zeta)*cos(zeta);
//  m_a0 = (alpha0)*(alpha0) + (beta0)*(beta0)
//         + tanfpi*(tanfpi - 2.0*alpha0);
//  m_a1 = 2.0*tanfpi2 - (alpha0*alpha0)
//         + (beta0*beta0);
//  m_a2 = alpha0*alpha0 + beta0*beta0 +
//      tanfpi*(tanfpi + 2.0*alpha0);
//  m_b0 = delta2_0 + tanfpi2;
//  m_b1 = 2.0*(tanfpi2 - delta2_0);
//  m_b2 = odelta2_0 + tanfpi2;
}

LPFilter::~LPFilter()
{
  free(m_a);
  free(m_b);
  free(m_xz);
  free(m_yz);
}

double LPFilter::next(double in)
{
  int n = m_order;
  double output = 0;
  while (--n > 0 ) {
    output += m_a[n] * m_xz[n] - m_b[n] * m_yz[n];
    m_xz[n] = m_xz[n - 1];
    m_yz[n] = m_yz[n - 1];
  }
  output += m_a[0] * in;
  m_xz[0] = in;
  m_yz[0] = output;
  return output * m_gain;
}





