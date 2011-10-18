
#include "rtsynth.h"
#include <cstdlib>
#include <iostream>
#include <string.h>

#define MAX_OUTPUTS 64

RtSynth::RtSynth(int numOutChnls, int numOscillators)
	: Synth(numOutChnls, numOscillators)
{
	std::cerr << "RtSynth::RtSynth" << std::endl;
	m_loris = NULL;
	m_jackClient = NULL;
	run();
}

RtSynth::~RtSynth()
{
	std::cerr << "RtSynth::~RtSynth" << std::endl;
	stop();
	delete m_loris;
}

int RtSynth::run()
{
//	jack_status_t status;
//	jack_set_error_function(RtSynth::jack_error);
//	if (m_jackClient) {
//		stop();
//	}
//	m_jackClient = jack_client_open("SpatialProcessor",
//									JackNoStartServer, &status);
	jack_status_t status;
	int sampleRate;
	jack_set_error_function(RtSynth::jack_error);
	if (m_jackClient) {
		stop();
	}
	m_jackClient = jack_client_open("SpatialProcessor",
									JackNoStartServer, &status);

//	if (!status & JackServerStarted) {
//		return -1;
//	}
//	m_sampleRate = jack_get_sample_rate (m_jackClient);
//	m_bufferSize = (unsigned int) jack_get_buffer_size (m_jackClient);
	if (!status & JackServerStarted) {
		return -1;
	}
	sampleRate = jack_get_sample_rate (m_jackClient);
	m_bufferSize = (unsigned int) jack_get_buffer_size (m_jackClient);

//	m_loris = new LorisAnalysis(PartialCollection *partialCollection,
//								m_sampleRate);
//	jack_set_process_callback (m_jackClient, RtSynth::jack_process, (void *) this);
//	jack_set_sample_rate_callback (m_jackClient, RtSynth::jack_srate, (void *) this);
//	jack_on_shutdown (m_jackClient, RtSynth::jack_shutdown, 0);
	jack_set_process_callback (m_jackClient, RtSynth::jack_process, (void *) this);
	jack_set_sample_rate_callback (m_jackClient, RtSynth::jack_srate, (void *) this);
	jack_on_shutdown (m_jackClient, RtSynth::jack_shutdown, 0);

	m_inputPorts = (jack_port_t **) calloc(1, sizeof(jack_port_t *));
	m_inBufs =  (double **) calloc(1, sizeof(double *));
	for (int i = 0; i < 1; i++) {
		char name[64];
		sprintf(name, "input-%i", i + 1);
		m_inBufs[i] = (double *) calloc(m_bufferSize, sizeof(double));
		m_inputPorts[i] = jack_port_register (m_jackClient, name,
											  JACK_DEFAULT_AUDIO_TYPE, JackPortIsInput, 0);
	}
	m_outputPorts = (jack_port_t **) calloc(m_numOutChnls, sizeof(jack_port_t *));
	m_outBufs = (double **) calloc(m_numOutChnls, sizeof(double *));
	for (unsigned int i = 0; i < m_numOutChnls; i++) {
		char name[64];
		sprintf(name, "output-%i", i + 1);
		m_outBufs[i] = (double *) calloc(m_bufferSize, sizeof(double));
		m_outputPorts[i] = jack_port_register (m_jackClient, name,
											   JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
	}
	if (jack_activate(m_jackClient) != 0) {
		stop();
		return -1;
	}
	return 0;
}

int RtSynth::stop()
{
	if (m_jackClient == NULL) {
		return 0;
	}
	if (jack_deactivate(m_jackClient) != 0) {
		return -1;
	}
	if (jack_client_close(m_jackClient) != 0) {
		return -1;
	}
	m_jackClient = 0;
	if (m_outputPorts != 0) {
		free(m_outputPorts);
	}
	if (m_inputPorts != 0) {
		free(m_inputPorts);
	}
	return 0;
}

int RtSynth::jack_srate (jack_nframes_t nframes, void *arg)
{
	printf ("the sample rate is now %i/sec\n", nframes);
	RtSynth *s = (RtSynth *) arg;
	if (nframes != s->m_sampleRate) {
		s->m_sampleRate = nframes;
		delete s->m_loris;
		// Can this be done some other way, to avoid having to move loris and partial collection to protected?
		s->m_loris = new LorisAnalysis(s->m_partialCollection,s->m_sampleRate);
	}
	return 0;
}

void RtSynth::jack_error (const char *desc)
{
	printf ("JACK error: %s\n", desc);
}

void RtSynth::jack_shutdown (void *arg)
{
	printf ("JACK shutdown.\n");
	RtSynth *s = (RtSynth *) arg;
	s->stop();
}

/// \todo implement multiple inputs
/// \todo Convert to doubles before sending to loris analysis
int RtSynth::jack_process (jack_nframes_t nframes, void *arg)
{
	RtSynth *s = (RtSynth *) arg;
	jack_default_audio_sample_t *in =
			(jack_default_audio_sample_t *) jack_port_get_buffer(s->m_inputPorts[0], nframes);
	for (int i = 0; i < s->m_bufferSize; i++) {
		s->m_inBufs[0][i] = (double) in[i];
	}
	s->analyseBuffer(nframes);
	s->synthesizeBuffer(nframes);
	// FIXME mix in original signal
	for (int chan = 0; chan < s->m_numOutChnls; chan++) {
		jack_default_audio_sample_t *out = (jack_default_audio_sample_t *) jack_port_get_buffer(s->m_outputPorts[chan], nframes);
		for (int i = 0; i < s->m_bufferSize; i++) {
			out[i] = (jack_default_audio_sample_t) s->m_outBufs[chan][i];
		}
	}
	return 0;
}

int RtSynth::getBuffer()
{
	return -1;
}

void RtSynth::putBuffers(int nsamps)
{
}

void RtSynth::putBufferInterleaved(int nsamps)
{
}
