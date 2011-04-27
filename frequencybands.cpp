
#include "frequencybands.h"

#include <cassert>

//template <class T>
//std::vector<T>& operator<<(std::vector<T>& vec, const T& x) {
//    vec.push_back(x);
//    return vec;
//}

FrequencyBands::FrequencyBands()
{
}

/// \todo Some frequencies are coming here above Nyquist.Why???!!
Ratios FrequencyBands::getRatios(double frequency)
{
  assert(frequency > 0 && frequency < 22050);
  Ratios r;
  int i = 0;
  while (i < (int) m_bands.size()) {
    i++;
    if (frequency < m_bands[i]) { break;}
  }
  r.lowerIndex = i-2;
  if (m_mode == BAND_LINEAR) {
    double separation = m_bands[r.lowerIndex + 1] - m_bands[r.lowerIndex];
    r.upperCoefficient = (frequency - m_bands[r.lowerIndex])/separation;
    r.lowerCoefficient = 1 - r.upperCoefficient;
  }
  else if (m_mode == BAND_EXPONENTIAL) {
    /** \todo Implement BAND_EXPONENTIAL mode
          */
  }
  else if (m_mode == BAND_GAUSSIAN) {
    /** \todo Implement BAND_GAUSSIAN mode
          */
  }
  return r;
}
