#ifndef TESTFILESYNTH_H
#define TESTFILESYNTH_H

#include "filesynth.h"

/** \brief Simple test class that uses the file synth to resynthesize a pulse
\ingroup Synthesizer
  Simple test class that uses the file synth to resynthesize a pulse
*/
class TestFileSynth : public FileSynth
{
  public:
    TestFileSynth(std::string outputName);

  protected:
//    virtual int fillPathsFrame(int channel);

  private:
    int m_counter;
};

#endif // TESTFILESYNTH_H
