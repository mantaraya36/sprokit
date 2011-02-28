
#include "rtsynth.h"
#include <cstdlib>
#include <iostream>
#include <string.h>
#include "oscillatorbank.h"

#define MAX_OUTPUTS 64

RtSynth::RtSynth(int numInChnls, int numOutChnls,
                 int numOscillators, int numControlBands)
                   : Synth(numOutChnls, numOscillators)
{
  std::cerr << "RtSynth::RtSynth" << std::endl;
  m_loris = new LorisAnalysis();
  m_numInChnls = numInChnls;
  m_jackClient = 0;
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
  jack_status_t status;
  jack_set_error_function(RtSynth::jack_error);
  m_jackClient = jack_client_open("SpatialProcessor",
                  JackNoStartServer, &status);

  if (!status & JackServerStarted) {
    return -1;
  }
  m_sampleRate = jack_get_sample_rate (m_jackClient);
  m_bufferSize = (unsigned int) jack_get_buffer_size (m_jackClient);
  jack_set_process_callback (m_jackClient, RtSynth::jack_process, (void *) this);
  jack_set_sample_rate_callback (m_jackClient, RtSynth::jack_srate, (void *) this);
  jack_on_shutdown (m_jackClient, RtSynth::jack_shutdown, 0);

  m_inputPorts = (jack_port_t **) calloc(m_numInChnls, sizeof(jack_port_t *));
  for (int i = 0; i < m_numInChnls; i++) {
    char name[64];
    sprintf(name, "input-%i", i + 1);
    m_inputPorts[i] = jack_port_register (m_jackClient, name,
                                          JACK_DEFAULT_AUDIO_TYPE, JackPortIsInput, 0);
  }
  m_outputPorts = (jack_port_t **) calloc(m_numOutChnls, sizeof(jack_port_t *));
  for (unsigned int i = 0; i < m_numOutChnls; i++) {
    char name[64];
    sprintf(name, "output-%i", i + 1);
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
  if (m_jackClient == 0) {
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

int RtSynth::fillPathsFrame(int /*channel*/)
{
  std::cerr << "RtSynth::fillPathsFrame not implemented for RtSynth" << std::endl;
  return 0;
}

int RtSynth::jack_srate (jack_nframes_t nframes, void *arg)
{
  printf ("the sample rate is now %i/sec\n", nframes);
  RtSynth *s = (RtSynth *) arg;
  s->m_sampleRate = nframes;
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
int RtSynth::jack_process (jack_nframes_t nframes, void *arg)
{
  RtSynth *s = (RtSynth *) arg;
  jack_default_audio_sample_t *in =
      (jack_default_audio_sample_t *) jack_port_get_buffer(s->m_inputPorts[0], nframes);
  jack_default_audio_sample_t *outs[MAX_OUTPUTS];
  jack_default_audio_sample_t *out;
  for (unsigned int i = 0; i < s->m_numOutChnls; i++) {
    out = (jack_default_audio_sample_t *) jack_port_get_buffer(s->m_outputPorts[i], nframes);
    outs[i] = out;
  }
  s->m_loris->processBuffer(in, (unsigned int) nframes);
//  s->fillFloatOutputBuffer(outs);
  memcpy(out, in, sizeof (jack_default_audio_sample_t) * nframes);
  return 0;
}

int RtSynth::fillFloatOutputBuffers(jack_default_audio_sample_t **outBufs)
{
  float *curBufPos;
  int ret = 0;
  for (unsigned int i = 0; i < m_numOutChnls; i++) {
    curBufPos = outBufs[i];
    for (unsigned int j = 0; j < m_bufferSize; j++) {
      fillPathsFrame(0);
      *curBufPos = m_oscBanks[i]->next(m_freqs, m_amps, m_bws);
      curBufPos++;
      if (i == m_numOutChnls - 1) {
        m_elapsedSamples += 1;
      }
    }
  }
  return ret;
}
