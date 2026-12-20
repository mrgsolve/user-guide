$INCLUDE counter.h

$GLOBAL
counter cnt;

$PARAM CL = 1, V = 20, KA = 1, THRESH = 3

$PKMODEL advan = 2

$MAIN
if(NEWIND <= 1) cnt.reset();

$TABLE
capture CP = A2 / V;

cnt.update(CP, THRESH);

capture N_ABOVE = cnt.n;
