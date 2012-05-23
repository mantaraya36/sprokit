#ifndef SPROKITPARAMETERS_H
#define SPROKITPARAMETERS_H

#include <QString>
#include <QList>
#include <QVector>
#include <QPointF>

class SprokitParameters {
public:
	SprokitParameters();

	QString inputName;
	QString outputName;
	bool separateOutFiles;

	int numChnls;
	QVector<double> mix;
	QVector<double> trim;
	double predelay;
	double gain;

	double fmAmount;
	double fmMaxJump;
	double fmRandomFreq;
	bool fmFreqDependence;
	QList<QPointF> fmPoints;

	double amAmount;
	double amMaxJump;
	double amRandomFreq;
	bool amFreqDependence;
	QList<QPointF> amPoints;

	double bw;
	double decorrelation;
	double randOffset;
	double resolution;
	double hop;
	double sidelobes;
	double att;
	double rel;
	bool useThreshold;
	bool adaptiveThreshold;
	double thAdjust;
	bool useMinPeak;
	double minPeak;
	bool useVectorDistance;
	double driftFactor;
	double maxAmpChange;
	double trackMemory;
	double transientThreshold; // Factor from 0 to 1
};

#endif // SPROKITPARAMETERS_H
