$GLOBAL
int n_above = 0;

$PARAM CL = 1, V = 20, KA = 1, THRESH = 3

$PKMODEL advan = 2

$MAIN
if(NEWIND <= 1) n_above = 0;

$TABLE
capture CP = A2 / V;

if(CP > THRESH) n_above++;

capture N_ABOVE = n_above;
