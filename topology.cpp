#include "topology.h"

#include <cassert>
#include <iostream>

Topology::Topology(int numSpeakers)
{
	m_speakers.resize(numSpeakers);
	if (numSpeakers == 1) {
		setSpeakerProperties(0, 1, 0, 0, "Center");
	}
	else if (numSpeakers == 2) {
		setSpeakerProperties(0, 1, -30, 0, "Left");
		setSpeakerProperties(1, 1, 30, 0, "Right");
	}
	else if (numSpeakers == 4) {
		setSpeakerProperties(0, 1, -45, 0, "Left Front");
		setSpeakerProperties(1, 1, 45, 0, "Right front");
		setSpeakerProperties(2, 1, -135, 0, "Left Back");
		setSpeakerProperties(3, 1, 135, 0, "Right Back");
	}
	else if (numSpeakers == 5) {
		setSpeakerProperties(0, 1, -30, 0, "Left Front");
		setSpeakerProperties(1, 1, 30, 0, "Right front");
		setSpeakerProperties(2, 1, -110, 0, "Left Back");
		setSpeakerProperties(3, 1, 110, 0, "Right Back");
		setSpeakerProperties(4, 1, 0, 0, "Center");
	}
	else if (numSpeakers == 8) {
		setSpeakerProperties(0, 1, 0, 0, "");
		setSpeakerProperties(1, 1, 45, 0, "");
		setSpeakerProperties(2, 1, 90, 0, "");
		setSpeakerProperties(3, 1, 135, 0, "");
		setSpeakerProperties(4, 1, 180, 0, "");
		setSpeakerProperties(5, 1, 225, 0, "");
		setSpeakerProperties(6, 1, 270, 0, "");
		setSpeakerProperties(7, 1, 315, 0, "");
	}
	else {
		std::cerr << "Topology::Topology no default speaker Topology!" << std::endl;
	}
}

void Topology::setSpeakerProperties(int index,
									double distance,double azimuth,double elevation,
									std::string name)
{
	assert(index >= 0 && index < (int) m_speakers.size());
	m_speakers[index].index = index;
	m_speakers[index].distance = distance;
	m_speakers[index].azimuth = azimuth;
	m_speakers[index].elevation = elevation;
	m_speakers[index].name = name;
	setSpeakerActive(index, true);
}

int Topology::setSpeakerActive(int index, bool active)
{
	assert(index >= 0 && index < (int) m_speakers.size());
	m_speakers[index].active = active;
	return 0;
}
