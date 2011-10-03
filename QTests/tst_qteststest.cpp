#include <QtCore/QString>
#include <QtTest/QtTest>


#include "../rtpartial.h"
#include "../rtpartialbuilder.h"

class QTestsTest : public QObject
{
    Q_OBJECT

public:
    QTestsTest();

private Q_SLOTS:
	void interpolation();
	void partialSort();
	void attackRelease();
};

QTestsTest::QTestsTest()
{
}

void QTestsTest::interpolation()
{
	PartialCollection coll;
	PartialNode *node1 = new PartialNode();
	node1->partial = new RtPartial();
	node1->partial->m_oscillators = new Oscillator(100, 0);
	node1->partial->configure(100, 16, 0, 0);
	node1->next = NULL;
	coll.freeNodes = node1;
	coll.partialsHead = NULL;

	RtPartialBuilder builder(0.1);

	Loris::Peaks peaks;
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(1101, 0.1, 0, 0)));
	builder.buildPartials(peaks, &coll,0);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(1102, 0.2, 0, 0)));
	builder.buildPartials(peaks, &coll,20);
	peaks.clear();
	builder.buildPartials(peaks, &coll,50);

	double val, val2;
	val = 0.1; val2 = 1101;
	RtBreakPoint bp;
	for (int i = 0; i < 20; i++) {
		bp = coll.partialsHead->partial->next(i);
		QVERIFY(bp.amplitude() == val);
		QVERIFY(bp.frequency() == val2);
		val += 0.005;
		val2 += 0.05;
	}
	bp = coll.partialsHead->partial->next(20);
	QVERIFY(bp.amplitude() == 0);
	QVERIFY(bp.frequency() == 1102);
}

void QTestsTest::partialSort()
{
	PartialCollection coll;
	PartialNode *node1 = new PartialNode();
	node1->partial = new RtPartial();
	node1->partial->m_oscillators = new Oscillator(100, 0);
	node1->partial->configure(100, 16, 0.001, 0.001);
	node1->next = NULL;
	coll.freeNodes = node1;
	coll.partialsHead = NULL;

	RtPartialBuilder builder(0.1);

	Loris::Peaks peaks;
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(1101, 0.1, 0, 0)));
	builder.buildPartials(peaks, &coll,5);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (-7, Loris::Breakpoint(1102, 0.2, 0, 0)));
	builder.buildPartials(peaks, &coll,10);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (-8, Loris::Breakpoint(1104, 0.9, 0, 0)));
	builder.buildPartials(peaks, &coll,15);
	peaks.clear();
	builder.buildPartials(peaks, &coll,20);

	QList<double> expected;
	expected << 1102 << 0 << 1102 << 0 << 1102 << 0 << 1102 << 0.2 << 1101.5 << 0.1 + 0.05
			 << 1101 << 0.1 << 1102.5 << 0.5 << 1104 << 0.9 << 1104 << 0 << 1104 << 0;
	for (int i = 0; i < 10; i++) {
		RtBreakPoint bp = coll.partialsHead->partial->next(i);
		QVERIFY(bp.frequency() == expected[i*2]);
		QVERIFY(bp.amplitude() == expected[(i*2) + 1]);
	}
}

void QTestsTest::attackRelease()
{
	PartialCollection coll;
	PartialNode *node1 = new PartialNode();
	node1->partial = new RtPartial();
	node1->partial->m_oscillators = new Oscillator(100, 0);
	node1->partial->configure(100, 16, 0.05, 0.05);
	node1->next = NULL;
	coll.freeNodes = node1;
	coll.partialsHead = NULL;

	RtPartialBuilder builder(0.1);

	Loris::Peaks peaks;
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(1101, 10, 0, 0)));
	builder.buildPartials(peaks, &coll,5);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(1102, 10, 0, 0)));
	builder.buildPartials(peaks, &coll,10);
	peaks.clear();
	builder.buildPartials(peaks, &coll,15);

	QList<double> expected;
	expected << 0 << 2 << 4 << 6 << 8 << 10 << 10 << 10 << 10 << 10 << 10
				<<  8 << 6 << 4 << 2 << 0;
	for (int i = 0; i < 15; i++) {
		RtBreakPoint bp = coll.partialsHead->partial->next(i);
		QVERIFY(bp.amplitude() == expected[i]);
	}
}


QTEST_APPLESS_MAIN(QTestsTest);

#include "tst_qteststest.moc"
