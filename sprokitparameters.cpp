#include "sprokitparameters.h"

SprokitParameters::SprokitParameters()
{
	fmAmount = 0.01;
	fmMaxJump = 0.5;
	fmRandomFreq = 25;
	fmFreqDependence = false;

	amAmount = 0;
	amMaxJump = 1;
	amRandomFreq = 15;
	amFreqDependence = false;

	bw = 1.0;
	randOffset = 1.0;
	resolution = 40;
	sidelobes = -60;
	hop = -1;
	att = 0.01;
	rel = 0.01;
	driftFactor = 0.1;
	minPeak = -90;
	maxAmpChange = 40;
	adaptiveThreshold = true;
	useThreshold = true;
	thAdjust = -25;
	useVectorDistance = true;
	trackMemory = 0.0;
	transientThreshold = 1.0;
}
