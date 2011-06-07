
#include "testfilesynth.h"

TestFileSynth::TestFileSynth(std::string outputName) :
    FileSynth(44100, 1, 2, outputName, 1024, 1, 1024)
{
  m_counter = 0;
}

//int TestFileSynth::fillPathsFrame(int /*channel*/)
//{
//  int ret = 0;
//  m_counter++;
//  for (int i = 0; i < m_numOscillators - 1; i++) {
//      m_amps[i] = 0.01 * (m_numOscillators - i)/(double) m_numOscillators;
//      m_freqs[i] = (double) ((i + 1) * (m_sampleRate))/(double) ( 2 * m_numOscillators);
//      m_bws[i] = 0.2;
//  }
//  m_numPartials = m_numOscillators - 1;
//  if (m_counter > 40) {
//    ret = 1;
//  }
//  return ret;
//}
