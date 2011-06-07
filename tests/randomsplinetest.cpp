
#include "../randomspline.h"
#include <cmath>
#include <iostream>


int main(int argc, char *argv[])
{
  RandomSpline r;
  r.setNumPoints(64);
  r.setMaxJump(0.3);
  r.setMinJump(0.25);
  for (int i = 0; i < 441000; i++) {
    std::cout << r.next() << std::endl;
  }
}
