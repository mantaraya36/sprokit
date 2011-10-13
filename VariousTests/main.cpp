
#include "../rtpartial.h"
#include "../rtpartialbuilder.h"
#include "../testsynth.h"

#include <iostream>

void testBandwidth();
void testTiming();

int main(int argc, char *argv[])
{
	testTiming();
	testBandwidth();
}

void testTiming()
{
	TestSynth ts(1);
	PartialCollection *coll = ts.partials();

	RtPartialBuilder builder(0.1);

	Loris::Peaks peaks;
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 0)));
	builder.buildPartials(peaks, coll,0);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 0)));
	builder.buildPartials(peaks, coll,200);
	peaks.clear();
	builder.buildPartials(peaks, coll,400);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 0)));
	builder.buildPartials(peaks, coll,600);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 0)));
	builder.buildPartials(peaks, coll,800);
	peaks.clear();
	builder.buildPartials(peaks, coll,1000);

	int elapsed = 0;
	ts.processSynthBuffer(1024);
	do {
		ts.processSynthBuffer(1024);
		double **outbufs = ts.getInterleavedBuffers();
		for (int i = 0; i < 1024; i++) {
			std::cout << outbufs[0][i] << std::endl;
		}
		elapsed += 1024;
	} while (elapsed < 2500);
}

void testBandwidth()
{
	TestSynth ts(1);
	PartialCollection *coll = ts.partials();

	RtPartialBuilder builder(0.1);

	Loris::Peaks peaks;
	peaks.push_back(Loris::SpectralPeak (500, Loris::Breakpoint(100, 0.5, 1)));
	builder.buildPartials(peaks, coll,0);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 1)));
	builder.buildPartials(peaks, coll,22000);
	peaks.clear();
	peaks.push_back(Loris::SpectralPeak (0, Loris::Breakpoint(100, 0.5, 1)));
	builder.buildPartials(peaks, coll,23000);
	peaks.clear();
	builder.buildPartials(peaks, coll,25000);

	int elapsed = 0;
	ts.processSynthBuffer(1024);
	do {
		ts.processSynthBuffer(1024);
		double **outbufs = ts.getInterleavedBuffers();
		for (int i = 0; i < 1024; i++) {
			std::cout << outbufs[0][i] << std::endl;
		}
		elapsed += 1024;
	} while (elapsed < 44100);
}
