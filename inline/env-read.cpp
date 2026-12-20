$PLUGIN mrgx

$ENV
wts <- c(50, 70, 90)

$GLOBAL
Rcpp::NumericVector wt;

$PREAMBLE
wt = mrgx::get<Rcpp::NumericVector>("wts", self);

$PARAM i = 1

$MAIN
double WT = wt[i - 1];

$CAPTURE WT
