$INCLUDE emax.h

$PARAM CL = 1, V = 20, KA = 1, EMX = 100, EC50 = 1.5, SIG = 2

$PKMODEL advan = 2

$TABLE
capture CP = A2 / V;
capture RESP = emax(CP, EMX, EC50, SIG);
