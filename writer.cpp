#include "writer.h"

Writer::Writer(int numOutChnls, int numOscillators)
{
	m_numOutChnls = numOutChnls;
	m_numOscillators = numOscillators;
}

void Writer::registerPartialCollection(PartialCollection *PartialCollection)
{
	m_partialCollection = PartialCollection;

	for (int i = 0; i < m_numOscillators; i++) {
		Oscillator *oscils = (Oscillator *) calloc(m_numOutChnls,
												   sizeof(Oscillator));
		for (int j = 0; j < m_numOutChnls; j++) {
			oscils[j] = Oscillator(sampleRate);
			oscils[j].setTable(m_table);
		}
		node->partial->m_oscillators = oscils;
		node = node->next;
	}
}
