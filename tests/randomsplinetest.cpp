
#include "../randomspline.h"
#include <cmath>
#include <iostream>


int main(int argc, char *argv[])
{
  RandomSpline r;
  for (int i = 0; i < 15000; i++) {
    std::cout << r.next() << std::endl;
  }
}
