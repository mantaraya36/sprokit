#ifndef READER_H
#define READER_H

#define SP_MAX_IN 8 // Maximum number of input channels

#include "rtpartial.h"

class Reader
{
public:
	Reader(int sampleRate = 44100, int numPartialBreakpoints = 64);
	~Reader();

	/** \brief Fill partial data from a buffer of samples
	  This pure virtual method is reimplemented in child classes and will fill
	  the partial list in m_partialCollection
	  \retval int Returns a negative error code on failure, a positive number to indicate the end of processing and a zero otherwise
	  */
	virtual int processInputBuffer(int bufferSize) = 0;


	PartialCollection *getPartialCollection();

protected:
	PartialCollection *m_partialCollection;
	int m_maxPartials;
};

#endif // READER_H
