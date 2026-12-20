// advanced/emax.h
#ifndef EMAX_H
#define EMAX_H

#include <cmath>

inline double emax(double cp, double emx, double ec50, double sig) {
  double x = std::pow(cp, sig);
  return emx * x / (std::pow(ec50, sig) + x);
}

#endif
