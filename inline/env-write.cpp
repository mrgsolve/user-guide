$PLUGIN mrgx

$PARAM CL = 1, V = 20

$CMT CENT

$GLOBAL
double cmax = 0;

$ODE
dxdt_CENT = -(CL/V) * CENT;

$TABLE
if(CENT/V > cmax) cmax = CENT/V;

if(FINAL_ROW) {
  Rcpp::NumericVector summary = Rcpp::NumericVector::create(
    Rcpp::Named("last") = CENT/V,
    Rcpp::Named("cmax") = cmax
  );
  mrgx::assign("summary", summary, self);
}
