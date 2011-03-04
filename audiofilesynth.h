
#ifndef AUDIOFILESYNTH_H
#define AUDIOFILESYNTH_H

#include <string>
#include "filesynth.h"
#include "lorisanalysis.h"
#include "sndfile.h"


class AudioFileSynth: public FileSynth
{
public:
    AudioFileSynth(double sampleRate, int numInChnls, int numOutChnls,
                   std::string inputName,  std::string outputName,
                   int numOscillators = 1024, int outBitDepth = 1, int bufferSize = 1024,
                   int numControlBands = 24);
    ~AudioFileSynth();

    void setFileProperties(double sampleRate,
                           int numInChnls, int numOutChnls,
                           std::string inputName, std::string outputName,
                           int outBitDepth, int numOscillators, int bufferSize);

protected:
    virtual int fillPathsFrame(int channel);

private:
    std::string m_inputName;
    double *m_inbuf;
    int m_bufferPosition;
    /// Pre-allocated buffers to hold de-interleaved data from the soundfiles.
    double **m_chanbufs;
    SNDFILE *m_inputFile;

    LorisAnalysis *m_loris;
    /// Number of points for the Loris analysis windo
    int m_windowSize;

    void deInterleaveChannels();
};

#endif // AUDIOFILESYNTH_H
