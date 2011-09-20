#ifndef WRITER_H
#define WRITER_H

#include "rtpartial.h"

class Writer
{
public:
	Writer(int numOutChnls = 4, int numOscillators = 512);
	void setBufferSize(int bufferSize);
	void registerPartialCollection(PartialCollection *PartialCollection);

protected:
	int m_numOutChnls;
	int m_numOscillators;

private:
	PartialCollection *m_partialCollection;
};

#endif // WRITER_H
