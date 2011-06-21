/**
\file filesynth.h
\brief Base class to synthesize oscillator bank to file.
\author Andres Cabrera
*/

#ifndef FILESYNTH_H
#define FILESYNTH_H

#include <string>

#include "synth.h"

/** \brief Base class to synthesize oscillator bank to file
 \ingroup Synthesizer
This class must be inherited and the fillPathsFrame() reimplemented. This method should update the
amp, freq and bw trajectories for each of the partials.
 */
class FileSynth : public Synth
{
  public:
  /** \brief Constructor
    Properties for the synth must be given to the constructor but they can be changed after an object has been created
    using setFileProperties().
    \param numChnls number of channels of output file
    \param outputName name of the output file
      \param numOscillators number of oscillators in the resynthesis bank
    \param outBitDepth bit depth of output file (0=16 bit, 1=24 bit, 2=32 bit floats)
    \param bufferSize internal processing block size
  */
    FileSynth(double sampleRate,
              int numInChnls, int numOutChnls, std::string outputName,
              int numOscillators = 1024, int outBitDepth = 1, int bufferSize = 512,
              int numControlBands = 24);
    ~FileSynth();
    /** \brief Set properties of output file
      This method is called internally by the constructor
      \param numInChnls number of channels to use for input
      \param numOutChnls number of channels to use for output
      \param outputName name of the output file
      \param outBitDepth bit depth of output file (0=16 bit, 1=24 bit, 2=32 bit floats)
      \param numOscillators Number of oscillators for resynthesis
      \param bufferSize Size of processing buffer
    */
    void setFileProperties(double sampleRate,int numInChnls, int numOutChnls,
                           std::string outputName, int outBitDepth, int numOscillators, int bufferSize);
    /** \brief Number of latency buffers

    */
    void setNumBuffers(int num);
    /** \brief Generate an audio file.
      Internally calls the virtual method fillPathsFrame() which will be reimplemented by all children classes
      to produce the paths/trajectories that drive the oscillator bank
      \retval int Returns a negative error code on failure
    */
    int syntheziseFile();

  protected:
//    /** \brief Get the frequency, amplitude and bandwidth vectors.
//      This pure virtual method is reimplemented in child classes and will fill the internal buffers
//      with the frequency, amplitude and bandiwidht values from the analysis.
//      This data can come from SDIF files or from realtime analysis of incoming audio.
//      \retval int Returns a negative error code on failure, a positive number to indicate the end of processing and a zero otherwise
//    */
//    virtual int fillPathsFrame(int channel) = 0;

    /// Number of bands (Bark scale) in which the spectrum is split
    int m_numControlBands;
    int m_numInChnls;
    std::string m_outputName;
    int m_outBitDepth;
    /// Number of buffers to process from input before starting processing output. Must be enough to guarantee that output reader will not catch up to input
    int m_numBuffers;

  private:
};

#endif // FILESYNTH_H
