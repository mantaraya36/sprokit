
#ifndef RTSYNTH_H
#define RTSYNTH_H

#include "synth.h"

#include "lorisanalysis.h"
//#include "rtpartial.h"
#include "jack/jack.h"

class RtSynth: public Synth
{
public:
    RtSynth(int numInChnls = 1, int numOutChnls = 2,
            int numOscillators = 1024, int numControlBands = 24);
    ~RtSynth();

    int run();
    int stop();

    // Jack callback functions
    static int jack_srate (jack_nframes_t nframes, void *arg);
    static void jack_error (const char *desc);
    static void jack_shutdown (void *arg);
    static int jack_process (jack_nframes_t nframes, void *arg);

protected:
    virtual int fillPathsFrame(int channel);
private:
//#ifdef SP_INTERNAL_ANALYSIS
//    int fillFloatOutputBuffers(int channel, jack_default_audio_sample_t *outBuf, BreakPoint *breakPoints);
//#else
//    int fillFloatOutputBuffers(int channel, jack_default_audio_sample_t *outBuf, std::list<RtPartial> & partials);
//#endif
    int m_numInChnls;

    jack_client_t* m_jackClient;
    jack_nframes_t m_sampleRate;
    jack_port_t **m_inputPorts;
    jack_port_t **m_outputPorts;
    LorisAnalysis *m_loris;
};

#endif // RTSYNTH_H
