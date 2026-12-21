$PLUGIN mrgx

$INCLUDE emax.h, hit_tracker.h

$GLOBAL
hit_tracker hits;

$PREAMBLE
hits.init(self);

$PARAM TVCL = 1, V = 20, KA = 1, EMX = 100, EC50 = 1.5, SIG = 2, THRESH = 85

$OMEGA 0.3

$PKMODEL advan = 2

$MAIN
double CL = TVCL * exp(ETA(1));

if(NEWIND <= 1) hits.reset();

$TABLE
capture CP = A2 / V;
capture RESP = emax(CP, EMX, EC50, SIG);

hits.update(CP, RESP, THRESH);

if(FINAL_ROW) hits.assign("hits");
