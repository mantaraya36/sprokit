
#ifndef RTSYNTH_H
#define RTSYNTH_H

#include "synth.h"

#include "lorisanalysis.h"
//#include "rtpartial.h"
#include "jack/jack.h"


class RtSynth: public Synth
{
public:
	RtSynth(int numOutChnls = 2, int numOscillators = 1024);
	~RtSynth();

	int run();
	int stop();

	// Jack callback functions
	static int jack_srate (jack_nframes_t nframes, void *arg);
	static void jack_error (const char *desc);
	static void jack_shutdown (void *arg);
	static int jack_process (jack_nframes_t nframes, void *arg);

protected:
	// Implementation of functions from pure virtual parent class
	virtual int getBuffer();
	virtual void putBuffers(int nsamps);
	virtual void putBufferInterleaved(int nsamps);
private:

	int m_bufferSize;

	jack_client_t* m_jackClient;
	jack_nframes_t m_sampleRate;
	jack_port_t **m_inputPorts;
	jack_port_t **m_outputPorts;
	LorisAnalysis *m_loris;
};

#endif // RTSYNTH_H
