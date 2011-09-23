#include "reader.h"

Reader::Reader(int sampleRate, int numPartialBreakpoints)
{
	m_partialCollection = new PartialCollection;
	m_partialCollection->partialsHead = NULL;  // Should move this to the PartialCollection constructor
	m_partialCollection->partialCount = 0;

	double attTime = 0.001;
	double closeTime = 0.001;

	m_maxPartials = 1024;

	m_partialCollection->freeNodes = new PartialNode;
	PartialNode * node = m_partialCollection->freeNodes;
	node->partial = new RtPartial;
	node->partial->configure(sampleRate,
							 numPartialBreakpoints,
							 attTime,
							 closeTime);
	for (int i = 0; i < m_maxPartials - 1; i++) {
		node->next = new PartialNode;
		node = node->next;
		node->partial = new RtPartial;
		node->partial->configure(sampleRate,
								 numPartialBreakpoints,
								 attTime,
								 closeTime);
	}
	node->next = NULL;
}

Reader::~Reader()
{
	delete m_partialCollection;
}

PartialCollection * Reader::getPartialCollection()
{
	return m_partialCollection;
}
