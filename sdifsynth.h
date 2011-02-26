
/**
\file sdifsynth.h
\brief Additive Synthesis from an SDIF file

\author Andres Cabrera
*/

#ifndef SDIFSYNTH_H
#define SDIFSYNTH_H

#include <string>
#include "filesynth.h"
#include "sdif.h"

/// \ingroup Synthesizer
class SdifSynth: public FileSynth
{
  public:
  /** \brief Constructor
  */
    SdifSynth(double sampleRate, int numInChnls,
              int numOutChnls, std::string inputName,
              std::string outputName = std::string() , int numOscillators = 1024,
              int outBitDepth = 1, int bufferSize = 1024);
    ~SdifSynth();


protected:
    virtual int fillPathsFrame(int channel);
    /// Read a new SDIF frame for the specified channel of the input SDIF file
    int readNewSdifFrame(int channel);

  private:
    SdifFileT *m_sdifFile;
    /// Index in the SDIF row of the track number. Track numbers can start at 0.
    unsigned int m_trackIndex;
    /// Index in the SDIF row of the amp value
    unsigned int m_ampIndex;
    /// Index in the SDIF row of the freq value
    unsigned int m_freqIndex;
    /// Index in the SDIF row of the phase value (can be -1 when not available)
    unsigned int m_phsIndex;
    /// Index in the SDIF row of the bw value (can be -1 when not available)
    unsigned int m_bwIndex;
    /// Index in the SDIF row of the time offset value (can be -1 when not available)
    unsigned int m_offsetIndex;
    /// Time in samples for the old SDIF frame
    std::vector<unsigned long> oldSdifFrameTimeSamples;
    /// Time in samples for the new SDIF frame
    std::vector<unsigned long> newSdifFrameTimeSamples;
    /// Stores whether a track is active in the previous old frame, to know when tracks turn on and off
    std::vector<bool *> m_trackActive;
    /// Stores the computed delta for each oscillator amp between breakpoints
    std::vector<double *> m_ampDelta;
    /// Stores the computed delta for each oscillator freq between breakpoints
    std::vector<double *> m_freqDelta;
    /// Stores the computed delta for each oscillator bandwidth between breakpoints
     std::vector<double *> m_bwDelta;
     /// Contains the new (destination) SDIF Matrix (vector of rows containing columns) for all channels
     std::vector<std::vector<std::vector<double> > > newSdifFrame;
    /// Contains the old (origin) Sdif Matrix (vector of rows containing columns) for all channels
    std::vector<std::vector<std::vector<double> > > oldSdifFrame;

};

#endif // SDIFSYNTH_H
