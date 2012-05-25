#include "sprokitparameters.h"

//qRegisterMetaTypeStreamOperators<SprokitParameters>("SprokitParameters");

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

	numChnls = 4;
	predelay = 0;
	gain = 1.0;
	bw = 1.0;
	randOffset = 1.0;
	decorrelation = 1.0;
	resolution = 40;
	sidelobes = -60;
	hop = -1;
	att = 0.01;
	rel = 0.01;
	driftFactor = 0.1;
	useMinPeak = true;
	minPeak = -90;
	maxAmpChange = 40;
	adaptiveThreshold = true;
	useThreshold = true;
	thAdjust = -30;
	useVectorDistance = true;
	trackMemory = 0.0;
	transientThreshold = 1.0;

	mix.resize(8);
	mix.fill(1.0);
	trim.resize(8);
	trim.fill(1.0);

	fmFreqDependence = false;
	fmPoints.clear();
	amFreqDependence = false;
	amPoints.clear();
	fmPoints.append(QPointF(0,0));
	fmPoints.append(QPointF(3000,0));
	fmPoints.append(QPointF(6000,0));
	fmPoints.append(QPointF(9000,0));
	fmPoints.append(QPointF(22050,0));
	amPoints.append(QPointF(0,0));
	amPoints.append(QPointF(3000,0));
	amPoints.append(QPointF(6000,0));
	amPoints.append(QPointF(9000,0));
	amPoints.append(QPointF(22050,0));
}

QDataStream &operator<<(QDataStream &out, const SprokitParameters &in)
{
	out << in.presetName;
	out << in.inputName << in.outputName << in.separateOutFiles;

	out << in.numChnls << in.mix << in.trim << in.predelay << in.gain;
	out << in.fmAmount << in.fmMaxJump << in.fmRandomFreq << in.fmFreqDependence << in.fmPoints;

	out << in.amAmount << in.amMaxJump << in.amRandomFreq << in.amFreqDependence << in.amPoints;

	out << in.bw << in.decorrelation << in.randOffset << in.resolution << in.hop << in.sidelobes;
	out << in.att << in.rel << in.useThreshold << in.adaptiveThreshold << in.thAdjust;
	out << in.useMinPeak << in.minPeak << in.useVectorDistance << in.driftFactor << in.maxAmpChange;
	out << in.trackMemory << in.transientThreshold;
	return out;
}

QDataStream &operator>>(QDataStream &in, SprokitParameters &out)
{
	in >> out.presetName;
	in >> out.inputName >> out.outputName >> out.separateOutFiles;

	in >> out.numChnls >> out.mix >> out.trim >> out.predelay >> out.gain;
	in >> out.fmAmount >> out.fmMaxJump >> out.fmRandomFreq >> out.fmFreqDependence >> out.fmPoints;

	in >> out.amAmount >> out.amMaxJump >> out.amRandomFreq >> out.amFreqDependence >> out.amPoints;

	in >> out.bw >> out.decorrelation >> out.randOffset >> out.resolution >> out.hop >> out.sidelobes;
	in >> out.att >> out.rel >> out.useThreshold >> out.adaptiveThreshold >> out.thAdjust;
	in >> out.useMinPeak >> out.minPeak >> out.useVectorDistance >> out.driftFactor >> out.maxAmpChange;
	in >> out.trackMemory >> out.transientThreshold;

	return in;
}

