$GLOBAL
double emax(double cp, double emx, double ec50, double sig) {
  double x = pow(cp, sig);
  return emx * x / (pow(ec50, sig) + x);
}

$PARAM CL = 1, V = 20, KA = 1, EMX = 100, EC50 = 1.5, SIG = 2

$CMT GUT CENT

$ODE
dxdt_GUT = -KA * GUT;
dxdt_CENT = KA * GUT - (CL/V) * CENT;

$TABLE
double CP = CENT / V;
double RESP = emax(CP, EMX, EC50, SIG);

$CAPTURE CP RESP
