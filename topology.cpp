#include "topology.h"

#include <cassert>

Topology::Topology(int numSpeakers)
{
  m_speakers.resize(numSpeakers);
  if (numSpeakers == 1) {
    setSpeakerProperties(0, 2, 0, 0, std::vector<int>(), "Center");
  }
  if (numSpeakers == 2) {
    setSpeakerProperties(0, 2, -30, 0, std::vector<int>(), "Left");
    setSpeakerProperties(1, 2, 30, 0, std::vector<int>(), "Right");
  }
}

void Topology::setSpeakerProperties(int index,
                                    double distance,double azimuth,double elevation,
                                    std::vector<int> neighborIndeces,
                                    std::string name)
{
  assert(index >= 0 && index < (int) m_speakers.size());
  m_speakers[index].index = index;
  m_speakers[index].distance = distance;
  m_speakers[index].azimuth = azimuth;
  m_speakers[index].elevation = elevation;
  m_speakers[index].neighbors.clear();
  for (int i = 0; i < (int) neighborIndeces.size(); i++) {
    m_speakers[index].neighbors.insert(m_speakers[index].neighbors.begin(),&(m_speakers[neighborIndeces[i]])) ;
  }
  m_speakers[index].name = name;
  setSpeakerActive(index, true);
}

int Topology::setSpeakerActive(int index, bool active)
{
  assert(index >= 0 && index < (int) m_speakers.size());
  m_speakers[index].active = active;
  return 0;
}
