
#include "../lorisanalysis.h"
#include <cmath>
#include <cstdlib>

int main(int argc, char *argv[])
{
  int nsamps = 2048;
  int sr = 44100;
  double freq = 1000;
  LorisAnalysis l;
  double *buf = (double *) calloc (nsamps, sizeof(double));
  for (int i = 0; i < nsamps; i++) {
    buf[i] = sin(2.0 * M_PI * i * freq /sr);
  }
  l.processBuffer(buf, nsamps);
  for (int i = 0; i < l.m_numBreakPoints; i++) {
    printf("Breakpoint %i--------------------\n", i);
    for (int j = 0; j < nsamps/2; j++) {
      printf("Partial %i:\n\tAmp %f\n\tFreq %f\n\tPhase %f\n\tBw %f\n", j,
             l.m_breakPoints[i].amp[j],
             l.m_breakPoints[i].freq[j],
             l.m_breakPoints[i].phs[j],
             l.m_breakPoints[i].bw[j]
             );
    }
  }
  printf("Done.\n");
}

