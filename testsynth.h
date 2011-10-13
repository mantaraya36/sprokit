#ifndef TESTSYNTH_H
#define TESTSYNTH_H

#include "synth.h"

class TestSynth : public Synth
{
public:
	TestSynth(int numOutChnls, int numOscillators = 1024,
			  double sampleRate = 44100, int numPartialBreakpoints = 32);

	PartialCollection* partials() {return getPartialCollection();}

	virtual int getBuffer();
	virtual void putBuffers(int samples);
	virtual void putBufferInterleaved(int samples);

	void processSynthBuffer(int nsamps);
	double **getInterleavedBuffers();

};

#endif // TESTSYNTH_H
