#ifndef EMAX_H
#define EMAX_H

inline double emax(double cp, double emx, double ec50, double sig) {
  double x = pow(cp, sig);
  return emx * x / (pow(ec50, sig) + x);
}

#endif
