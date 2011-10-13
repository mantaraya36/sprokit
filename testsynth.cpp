#include "testsynth.h"
#include <iostream>
#include <stdlib.h>

TestSynth::TestSynth(int numOutChnls, int numOscillators,
					 double sampleRate, int numPartialBreakpoints) :
	Synth(numOutChnls, numOscillators, sampleRate, numPartialBreakpoints)
{
	m_outBufs = (double **) calloc (numOutChnls, sizeof(double *));
	for (int i = 0; i < numOutChnls; i++) {
		m_outBufs[i] = (double *) calloc (1024, sizeof(double));
	}
}

int TestSynth::getBuffer()
{
}

void TestSynth::putBuffers(int samples)
{
}

void TestSynth::putBufferInterleaved(int samples)
{
}

void TestSynth::processSynthBuffer(int nsamps)
{
	synthesizeBuffer(nsamps);
}

double ** TestSynth::getInterleavedBuffers()
{
	return m_outBufs;
}
