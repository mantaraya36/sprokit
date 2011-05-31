
/**
\file oscillator.h
\brief simple oscillator

Phase is always expressed in radians (0-2pi).

\author Andres Cabrera
*/

#ifndef OSCILLATOR_H
#define OSCILLATOR_H

#define OSCILLATOR_TABLE_SIZE 4096

/** \brief A single Oscillator which can take instantaneous amplitude, frequency and phase offset
 @ingroup Generators
 */
class Oscillator
{
  public:
    /** \brief Constructor
    * \param sampleRate Audio sampling rate
    * \param initialFreq Oscillator initial frequency
    */
    Oscillator(double sampleRate = 44100, double initialFreq = 0);
    ~Oscillator();

    /** \brief Sets the table. This must be called before running the oscillator
      \param table An array containing a table of size OSCILLATOR_TABLE_SIZE + 1
      */
    void setTable(double *table);

    /** \brief Forces the oscillator to a certain phase value
      \param phase Phase value in radians. Must be between 0 -> 2pi
      */
    void setPhase(double phase);

    /** \brief Fills output buffer
      Currently unused as to enable interleaving, the oscillators need to run sample by sample.
      \param output Preallocated buffer where the output will be stored
      \param size Number of samples allocated in the buffer
    * \param frequency The frequency of the oscillator
    * \param phaseOffset The amount of phaseOffset for the oscillator. In radians.
    * \param amplitude The amplitude of the next sample
    * \return a negative number on error, 0 if all is well.
    */
    int fillBuffer(double *output, int size,
                   double frequency, double phaseOffset, double amplitude);
    /** \brief Produces next sample
    * \param frequency The frequency of the oscillator
    * \param phaseOffset The amount of phaseOffset for the oscillator. In the range -1 to 1.
    * \param amplitude The amplitude of the next sample
    * \return The oscillator sample
    */
    double next(double frequency, double phaseOffset, double amplitude);

  private:
    /// one over audio sampling rate
    double m_samplePeriod;

    /// Stores current accumulated phase.
    double m_currentPhase;
    /// Stores current phase skip per sample
    double m_phaseSkip;
    /// Stores frequency from previous sample to reduce calculation
    double m_lastFrequency;

    /// Array containing the oscillation table, must be allocated to contain OSCILLATOR_TABLE_SIZE + 1 points
    double *m_table;

    // Debug
    double m_old;
  };

#endif // OSCILLATOR_H
