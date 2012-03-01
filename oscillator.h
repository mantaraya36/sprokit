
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
	Oscillator(double sampleRate = 44100, double initialFreq = 1);
	~Oscillator();

	/** \brief Sets the table. This must be called before running the oscillator
	  \param table An array containing a table of size OSCILLATOR_TABLE_SIZE + 1
	  */
	void setTable(double *table);

	/** \brief Sets current oscillator phase
	  \param phase Phase value in radians. Must be between 0 -> 2pi. Unlike most other places, phase is given here in radians.
	  \param maxOffset Maximum normalized offset. 1 produces a random static offset between -2pi to 2pi. 0 produces no offset.
	  */
	void setCurrentPhase(double phase, double maxOffset = 0);
	/** \brief Produces next sample
	* \param frequency The frequency of the oscillator
	* \param phase The phase for the current breakpoint for the oscillator. Phase is in radians (0 -> 2pi)
	* \param amplitude The amplitude of the next sample
	* \return The oscillator sample
	*/
	double next(double frequency,double amplitude);

private:
	/// one over audio sampling rate
	double m_samplePeriod;

	/// Stores current accumulated phase in points from the oscillator table
	double m_currentPhase;
	/// Stores current phase skip per sample
	double m_phaseSkip;

	/// Array containing the oscillation table, must be allocated to contain OSCILLATOR_TABLE_SIZE + 1 points
	double *m_table;

	// Debug
	double m_old;
};

#endif // OSCILLATOR_H
