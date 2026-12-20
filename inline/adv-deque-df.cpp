$PLUGIN mrgx

$GLOBAL
#include <deque>

double emax(double cp, double emx, double ec50, double sig) {
  double x = pow(cp, sig);
  return emx * x / (pow(ec50, sig) + x);
}

std::deque<double> hit_id;
std::deque<double> hit_time;
std::deque<double> hit_cp;
bool hit = false;

$PREAMBLE
hit_id.clear();
hit_time.clear();
hit_cp.clear();

$PARAM CL = 1, V = 20, KA = 1, EMX = 100, EC50 = 1.5, SIG = 2, THRESH = 85

$OMEGA 0.3

$CMT GUT CENT

$MAIN
double cl = CL * exp(ETA(1));

$ODE
dxdt_GUT = -KA * GUT;
dxdt_CENT = KA * GUT - (cl/V) * CENT;

$TABLE
double CP = CENT / V;
double RESP = emax(CP, EMX, EC50, SIG);

if(NEWIND <= 1) hit = false;

if(!hit && RESP >= THRESH) {
  hit = true;
  hit_id.push_back(ID);
  hit_time.push_back(TIME);
  hit_cp.push_back(CP);
}

if(FINAL_ROW) {
  Rcpp::DataFrame hits = Rcpp::DataFrame::create(
    Rcpp::Named("ID") = Rcpp::wrap(hit_id),
    Rcpp::Named("time") = Rcpp::wrap(hit_time),
    Rcpp::Named("cp") = Rcpp::wrap(hit_cp)
  );
  mrgx::assign("hits", hits, self);
}

$CAPTURE CP RESP
