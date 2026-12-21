#ifndef HIT_TRACKER_H
#define HIT_TRACKER_H

class hit_tracker {
public:
  // Pointer to the model's `self` object; set in init()
  databox* Self;

  bool hit;
  std::deque<double> id;
  std::deque<double> time;
  std::deque<double> cp;

  hit_tracker() : Self(nullptr) { reset(); }

  // Start of the run: store `self` and empty the containers
  void init(databox& self_) {
    Self = &self_;
    id.clear();
    time.clear();
    cp.clear();
    reset();
  }

  // Start of a new individual: forget what we have seen
  void reset() { hit = false; }

  // Record the first time the response reaches the threshold
  void update(double conc, double resp, double thresh) {
    if(hit || resp < thresh) return;
    hit = true;
    id.push_back(Self->id);
    time.push_back(Self->time);
    cp.push_back(conc);
  }

  Rcpp::DataFrame df() {
    return Rcpp::DataFrame::create(
      Rcpp::Named("ID") = Rcpp::wrap(id),
      Rcpp::Named("time") = Rcpp::wrap(time),
      Rcpp::Named("cp") = Rcpp::wrap(cp)
    );
  }

  // Send the data frame to the model environment
  void assign(const std::string& name) {
    mrgx::assign(name, df(), *Self);
  }
};

#endif
