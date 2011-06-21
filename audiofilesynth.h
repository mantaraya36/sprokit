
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
    
    /// Set the frequency resolution for Loris analysis. Determines size of window and shape
    void setResolution(double resolution);
    /// Set hop time in milliseconds. A value of -1 uses default hop time depending on resolution
    void setHop(double hop);

protected:
//    virtual int fillPathsFrame(int channel);
    virtual int processInputBuffer();

private:
    /** \brief Set properties of input and output files
    */
    void setFileProperties(double sampleRate,
                           int numInChnls, int numOutChnls,
                           std::string inputName, std::string outputName,
                           int outBitDepth, int numOscillators, int bufferSize);
    /// Input file name
    std::string m_inputName;
    /// Pre allocated buffer to hold interleaved data from the audio file reading
    double *m_inbuf;
    /// Input file struct
    SNDFILE *m_inputFile;

    /// Loris analyser
    LorisAnalysis *m_loris;
    /// Additional samples of latency to accomodate partial tracking.
    long m_extraLatency;

    /** \brief De-interleave channels from m_inbuf to m_chanbufs, used after reading samples from file
    */
    void deInterleaveChannels();
};

#endif // AUDIOFILESYNTH_H
