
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
//  assert(frequency > 0 && frequency < 22050);
  Ratios r;
  for (int i = 1; i < (int) m_bands.size(); i++) {
    if (frequency < m_bands[i]) {
      r.lowerIndex = i-1;
      if (m_mode == BAND_LINEAR) {
        double separation = m_bands[i] - m_bands[i-1];
        r.upperCoefficient = (frequency - m_bands[i-1])/separation;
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
      break;
    }
  }
  return r;
}
