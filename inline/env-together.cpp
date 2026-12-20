$PLUGIN mrgx

$ENV
Omega <- dmat(0.09, 0.04)

# Individual clearance from typical value, ETA and weight
cl_fun <- function(tvcl, eta, wt) tvcl * exp(eta) * (wt/70)^0.75

$OMEGA @object Omega @labels ECL EV

$GLOBAL
Rcpp::Function cl_calc("identity");

$PREAMBLE
cl_calc = mrgx::get<Rcpp::Function>("cl_fun", self);

$PARAM TVCL = 1, TVV = 20, WT = 70

$CMT CENT

$MAIN
double CL = Rcpp::as<double>(cl_calc(TVCL, ECL, WT));
double V = TVV * exp(EV);

$ODE
dxdt_CENT = -(CL/V) * CENT;

$TABLE
if(FINAL_ROW) mrgx::assign("last_cl", CL, self);

$CAPTURE CL V
