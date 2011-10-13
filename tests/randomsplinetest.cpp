
#include "../randomspline.h"
#include <cmath>
#include <iostream>


int main(int argc, char *argv[])
{
  RandomSpline r;
  r.setNumPoints(1000);
  r.setMaxJump(1);
  r.setMinJump(0);
  for (int i = 0; i < 441000; i++) {
//    std::cout << r.next() << std::endl;
  }
  // Test in ipython with: randomsplinetest > spline.txt
//  data = numpy.loadtxt("spline.txt")
//  plot(data)
}
