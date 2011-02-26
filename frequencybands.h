/**
\file frequencybands.h
\brief Class to store information about frequency bands and to calculate interpolation values for any frequency

\author Andres Cabrera
*/

#ifndef FREQUENCYBANDS_H
#define FREQUENCYBANDS_H

#include <vector>

typedef enum {
  BAND_LINEAR,
  BAND_EXPONENTIAL,
  BAND_GAUSSIAN
} BandMode;

/** \brief Data structure to hold the data for modulator stream interpolation
  */
class Ratios {
  public:
  /// The interpolation coefficient for the lower band
    double lowerCoefficient;
    /// The interpolation coefficient for the upper band
    double upperCoefficient;
    /// The index of the lower band where the frequency falls into
    int lowerIndex;
};

class FrequencyBands
{
  public:
  /** \brief Constructor. Sets Bark Scale by default.
  */
    FrequencyBands();

    void setBands(std::vector<double> &bands) {m_bands = bands;}
    void setMode(BandMode mode) {m_mode = mode;}
    /** \brief Interpolate the phase modulation value from two pm streams according to the control band frequencies and the input frequency
      \param frequency Input frequency
      \retval The Ratio class containing the coefficients for the upper and lower bands where the frequency is contained, already normalized.
    */
    Ratios getRatios(double frequency);

  private:
    /// vector containing the central frequency of the bands.
    std::vector<double> m_bands;
    /// Mode for coefficient calculation
    BandMode m_mode;
};

#endif // FREQUENCYBANDS_H
