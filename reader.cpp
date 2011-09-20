#include "reader.h"

Reader::Reader(int sampleRate, int numPartialBreakpoints)
{
	m_partialCollection = new PartialCollection;
	m_partialCollection->partialsHead = NULL;  // Should move this to the PartialCollection constructor
	m_partialCollection->partialCount = 0;

	m_chanbufs = (double **) calloc(SP_MAX_IN, sizeof(double *));
	for (int i = 0; i < SP_MAX_IN; i++) {
		m_chanbufs[i] = (double *) calloc(bufferSize, sizeof(double));
	}
	double attTime = 0.001;
	double closeTime = 0.001;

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
}

Reader::~Reader()
{
	delete m_partialCollection;
	for (int i = 0; i < SP_MAX_IN; i++) {
		free (m_chanbufs[i]);
	}
	free(m_chanbufs);
}

double * Reader::getBuffer(int channel)
{
	if (channel < 0 || channel > SP_MAX_IN) {
		qDebug() << "Reader::getBuffer channel out of range " << channel;
		return NULL;
	}
	return m_chanbufs[channel];
}

void Reader::setBufferSize(int bufferSize)
{
	m_bufferSize = bufferSize;
}

PartialCollection * Reader::getPartialCollection()
{
	return m_partialCollection;
}
