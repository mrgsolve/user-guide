// advanced/counter.h
#ifndef COUNTER_H
#define COUNTER_H

class counter {
public:
  int n;

  counter() { reset(); }

  void reset() {
    n = 0;
  }

  void update(double cp, double thresh) {
    if(cp > thresh) n++;
  }
};

#endif
