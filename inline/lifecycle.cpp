$ENV
tvcl <- 1.2

$SET end = 24, delta = 4

$PARAM CL = tvcl, V = 20, KA = 1

$CMT GUT CENT

$PK
F_GUT = 0.9;

$DES
dxdt_GUT = -KA * GUT;
dxdt_CENT = KA * GUT - (CL/V) * CENT;

$ERROR
double CP = CENT/V;

$CAPTURE CP
