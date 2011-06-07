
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
    virtual int processInputBuffer();

  private:
    /// Read a new SDIF frame for the specified channel of the input SDIF file
    int readNewSdifFrame(int channel);

    SdifFileT *m_sdifFile;
    /// Index in the SDIF row of the track number. Track numbers can start at 0.
    int SDIF_INDEX;
    /// Index in the SDIF row of the amp value
    int SDIF_AMP;
    /// Index in the SDIF row of the freq value
    int SDIF_FREQ;
    /// Index in the SDIF row of the phase value (can be -1 when not available)
    int SDIF_PHS;
    /// Index in the SDIF row of the bw value (can be -1 when not available)
    int SDIF_BW;
    /// Index in the SDIF row of the time offset value (can be -1 when not available)
    int SDIF_OFFSET;
    /// Time in samples for the SDIF frame
    std::vector<unsigned long> m_sdifFrameTimeSamples;
    std::vector<std::vector<std::vector<double> > > m_sdifFrame;

};

#endif // SDIFSYNTH_H
