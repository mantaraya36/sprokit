
/**
\file topology.h
\brief Contains the definition of speaker characteristics and topology

\author Andres Cabrera
*/

#ifndef TOPOLOGY_H
#define TOPOLOGY_H

#include <string>
#include <vector>

/** \brief A loudspeaker definition to be part of a Topology
\ingroup Configuration
*/
class Speaker
{
  public:
  /** \brief Constructor
  */
    Speaker() {
      active = false;
    }
    /// Index of the speaker
    int index;
    /// Distance of speaker in meters
    double distance;
    /// Azimuth of speaker. Front is 0 degrees. Measured clock-wise.
    double azimuth;
    /// Elevation of speaker. Front is 0 degrees. A positive angle is above, negative below.
    double elevation;

    /// Is the speaker currently active?
    bool active;

    /// Human identifier name for the speaker
    std::string name;
    /// Vector containing pointers to the neighbor speakers
    std::vector<Speaker *> neighbors;
};

/** \brief Speaker layout and relationship topology
\ingroup Configuration
*/
class Topology
{
  public:
  /** \brief Constructor
    \param numSpeakers Number of available speakers.
  */
    Topology(int numSpeakers);

    /** \brief Gives properties to a speaker and activates it
      \param index Index of speaker to configure
      \param neighborIndeces indeces of the first neighbor speakers
      \param name Name of the speaker
    */
    void setSpeakerProperties(int index,
                         double distance,double azimuth,double elevation,
                         std::vector<int> neighborIndeces,
                         std::string name = std::string());
    /** \brief Set the speaker active flag
      \param index Index of the speaker to activate/deactivate
      \param active state to set the active flag
    */
    int setSpeakerActive(int index, bool active);
    /** \brief Return a pointer to the speaker
      \param index Index of the speaker to return
      \retval pointer to the speaker
    */
    Speaker *getSpeaker(int index) {return &(m_speakers[index]);}

  private:
    /// Vector that contains the speakers in the topology
    std::vector<Speaker> m_speakers;
};

#endif // TOPOLOGY_H
