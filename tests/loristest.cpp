
#include "../lorisanalysis.h"
#include <cmath>
#include <cstdlib>

// void printPartials(LorisAnalysis &l);
void printBreakPoints(LorisAnalysis &l);

int main(int argc, char *argv[])
{
  int nsamps = 4096 * 2;
  int sr = 44100;
  double freq = 1000;
  LorisAnalysis l;
  double *buf = (double *) calloc (nsamps, sizeof(double));
  for (int i = 0; i < nsamps; i++) {
    buf[i] = sin(2.0 * M_PI * i * freq /sr);
  }
  l.processBuffer(buf, nsamps/4);
  l.processBuffer(buf + nsamps/4 , nsamps/4);
  l.processBuffer(buf + nsamps/2 , nsamps/4);
  l.processBuffer(buf + nsamps*3/4 , nsamps/4);
  //  printBreakPoints(l);
  printPartials(l);
  std::list<RtPartial>::iterator it;
  int j = 0;
  it = l.partials().begin();
  while ( it != l.partials().end()) {
    for (double t = 0; t < 0.5; t += 0.025)
    printf("Time %f\tAmp: %f\n", t, (*it).amplitudeAt(t));
    it++;
    j++;
  }

  printf("Done.\n");
  free(buf);
}

// void printPartials(LorisAnalysis &l)
// {
//   std::list<RtPartial>::iterator it;
//   int j = 0;
//   it = l.partials().begin();
//   while ( it != l.partials().end()) {
//     printf("Partial %i-", j);
//     int k = 0;
//     Loris::Breakpoint b = (*it).first();
//     std::map< double, Loris::Breakpoint > map = (*it).getBreakpointMap();
//     std::map< double, Loris::Breakpoint >::iterator it2 = map.begin();
//     while (it2 != map.end() ) {
//       printf("BKP %i:\n\tTime: %f\n\tAmp %f\n\tFreq %f\n\tPhase %f\n\tBw %f\n", k ,
//              it2->first, it2->second.amplitude(), it2->second.frequency(), it2->second.phase(), it2->second.bandwidth());
//       k++;
//       it2++;
//     }
//     it++;
//     j++;
//   }
// }

void printBreakPoints(LorisAnalysis &l)
{
//  for (int i = 0; i < l.m_numBreakPoints; i++) {
//    printf("Breakpoint %i--------------------\n", i);
//    for (int j = 0; j < nsamps/2; j++) {
//      if (l.m_breakPoints[i].freq[j]*sr*0.5/nsamps > 0) {
//        printf("Partial %i:\n\tAmp %f\n\tFreq %f\n\tPhase %f\n\tBw %f\n", j,
//             l.m_breakPoints[i].amp[j],
//             l.m_breakPoints[i].freq[j],
//             l.m_breakPoints[i].phs[j],
//             l.m_breakPoints[i].bw[j]
//             );
//      }
//    }
//  }
}
