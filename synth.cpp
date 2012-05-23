
#include "synth.h"
#include "modulators.h"
#include "rtpartial.h"
#include "topology.h"
#include <cstring>
#include <iostream>


Synth::Synth(int numOutChnls, int numOscillators,
			 double sampleRate, int numPartialBreakpoints) :
	m_modulators(0)
{
	m_elapsedSamples = 0;

	m_numOutChnls = numOutChnls;
	m_sampleRate = sampleRate;
	m_fmDepth = 0;
	m_amDepth = 0;
	m_gain = 1;
	m_bufferSize = 512;

	std::vector<double> bands;
	// By default use Bark Scale
	// Values from:  https://ccrma.stanford.edu/~jos/bbt/Bark_Frequency_Scale.html
	double bandFrequencies[] = {0,50,150,250,350,450,570,700,840,1000,
								1170,1370,1600,1850,2150,2500,2900,3400,4000,
								4800,5800,7000,8500,10500,13500, 22050};
	bands.assign(bandFrequencies,bandFrequencies+26);   // assigning from array.
	m_modulators = new Modulators(m_numOutChnls, bands);
	m_modulators->setNoiseBandwidthHz(2000, m_sampleRate);
	m_topology = Topology(m_numOutChnls);

	m_table = (double *) calloc(OSCILLATOR_TABLE_SIZE + 1, sizeof(double));
	for (int i = 0; i < OSCILLATOR_TABLE_SIZE + 1; i++) {
		m_table[i] = cos(2.0 * M_PI * i / (double) OSCILLATOR_TABLE_SIZE);
	}

	// Create partials collection
	m_partialCollection = new PartialCollection;

	double attTime = 0.001;
	double closeTime = 0.001;

	m_partialCollection->freeNodes = new PartialNode;
	PartialNode * node = m_partialCollection->freeNodes;
	node->partial = new RtPartial;
	node->partial->configure(sampleRate,
							 numPartialBreakpoints,
							 attTime,
							 closeTime);
	node->ampDistance = 0;
	node->freqDistance = 0;
	for (int i = 0; i < numOscillators - 1; i++) {
		node->next = new PartialNode;
		node = node->next;
		node->partial = new RtPartial;
		node->partial->configure(sampleRate,
								 numPartialBreakpoints,
								 attTime,
								 closeTime);
		node->ampDistance = 0;
		node->freqDistance = 0;
	}
	node->next = NULL;

	// Allocate oscillators for partials in partial collection
	node = m_partialCollection->freeNodes;
	while (node) {
		Oscillator *oscils = (Oscillator *) calloc(m_numOutChnls,
												   sizeof(Oscillator));
		for (int j = 0; j < m_numOutChnls; j++) {
			oscils[j] = Oscillator(m_sampleRate);
			oscils[j].setTable(m_table);
		}
		node->partial->m_oscillators = oscils;
		node = node->next;
	}
	m_loris = new LorisAnalysis(m_partialCollection, sampleRate);
	m_intBuf = NULL;
	m_outBufs = NULL;
	m_intRingBuf = NULL;
	m_ringBufRead = 0;
	m_ringBufWrite = 0;
	m_ringBufSize = 0;

	// Initialize mod breakpoints for frequency dependent modulation.
	ModBreakpoint point;
	point.frequency = 0.0; point.modulation = 1.0;
	m_amModBreakpoints << point;
	m_fmModBreakpoints << point;
	point.frequency = 22050; point.modulation = 1.0;
	m_amModBreakpoints << point;
	m_fmModBreakpoints << point;

	m_predelay = 0;
	m_ringBufSize = 0.3 * 48000; // 300 ms at 48k
	m_intRingBuf = (double *) calloc(m_ringBufSize, sizeof(double));
	memset(m_intRingBuf, 0, sizeof(double)*m_ringBufSize);
	m_trims.resize(m_numOutChnls);
	std::fill(m_trims.begin(), m_trims.end(), 1.0);
	m_mix.resize(m_numOutChnls);
	m_mix.fill(1.0);
}

Synth::~Synth()
{
	delete m_loris;
	free(m_intRingBuf);
	PartialNode *node = m_partialCollection->freeNodes;
	while (node) {
		Oscillator *oscils = node->partial->m_oscillators;
//		for (int j = 0; j < m_numOutChnls; j++) {
//			free(&oscils[j]);
//		}
		delete node->partial;
		PartialNode *oldnode = node;
		node = node->next;
		delete oldnode;
	}
	node = m_partialCollection->partialsHead;
	while (node) {
		Oscillator *oscils = node->partial->m_oscillators;
//		for (int j = 0; j < m_numOutChnls; j++) {
//			free(&oscils[j]);
//		}
		delete node->partial;
		PartialNode *oldnode = node;
		node = node->next;
		delete oldnode;
	}
	delete m_partialCollection;
	delete m_modulators;
	free(m_table);
}

void Synth::setParameter(Synth::ParameterType pt, double value)
{
	PartialNode *node;

	switch (pt) {
	case SP_PARAM_RESOLUTION:
		m_loris->setResolution(value);
		setLatencyParameters(m_loris->windowSize(), m_bufferSize, m_loris->hopSize());
		break;
	case SP_PARAM_HOP:
		if (value != -1) {
			m_loris->setHopTime(value/1000.0);
			setLatencyParameters(m_loris->windowSize(), m_bufferSize, m_loris->hopSize());
		}
		break;
	case SP_PARAM_SIDELOBES:
		m_loris->setSidelobeLevel(value);
		setLatencyParameters(m_loris->windowSize(), m_bufferSize, m_loris->hopSize());
		break;
	case SP_PARAM_BW:
		m_bwAmount = value;
		break;
	case SP_PARAM_ATT_TIME:
		node = m_partialCollection->partialsHead;
		while (node) {
			node->partial->setAttackTime(value);
			node = node->next;
		}
		node = m_partialCollection->freeNodes;
		while (node) {
			node->partial->setAttackTime(value);
			node = node->next;
		}
		break;
	case SP_PARAM_REL_TIME:
		node = m_partialCollection->partialsHead;
		while (node) {
			node->partial->setReleaseTime(value);
			node = node->next;
		}
		node = m_partialCollection->freeNodes;
		while (node) {
			node->partial->setReleaseTime(value);
			node = node->next;
		}
		break;
	case SP_PARAM_ADAPTIVE_THRESHOLD:
		m_loris->setAdaptiveThreshold(value == 1);
		break;
	case SP_PARAM_TH_ADJUST:
		m_loris->setThAdjust(value);
		break;
	case SP_PARAM_USE_THRESHOLD:
		m_loris->setUseThreshold(value == 1);
		break;
	case SP_PARAM_DRIFT_FACTOR:
		m_loris->setDriftFactor(value);
		break;
	case SP_PARAM_MAX_AMP_CHANGE:
		m_loris->setMaxAmpChange(value);
		break;
	case SP_PARAM_VECTOR_DISTANCE:
		m_loris->setUseVectorDistance(value == 1);
		break;
	case SP_PARAM_TRACK_BIAS:
		m_loris->setTrackMemory(value);
		break;
	case SP_PARAM_TRANSIENT_TH:
		m_loris->setTransientThreshold(value);
		break;
	case SP_PARAM_MIN_PEAK:
		m_loris->setMinPeak(value);
		break;
	case SP_PARAM_AMDEPTH:
		m_amDepth = value;
		break;
	case SP_PARAM_FMDEPTH:
		m_fmDepth = value;
		break;
	case SP_PARAM_MIX:
		m_mix.fill(value);
		break;
	case SP_PARAM_PREDELAY:
		m_predelay = value;
		break;
	case SP_PARAM_FMMAXJUMP:
		m_modulators->setFmMaxJump(value);
		break;
	case SP_PARAM_FMRANDOMFREQ:
		m_modulators->setFmNumPoints(m_sampleRate/value);
		break;
	case SP_PARAM_AMMAXJUMP:
		m_modulators->setAmMaxJump(value);
		break;
	case SP_PARAM_AMRANDOMFREQ:
		m_modulators->setAmNumPoints(m_sampleRate/value);
		break;
	case SP_PARAM_RANDOFFSET:
		m_randOffset = value;
		break;
	case SP_PARAM_DECORR:
		m_modulators->setDecorrelation(value/100.0);
		break;
	case SP_PARAM_GAIN:
		m_gain = value;
		break;
	default:
		break;
	}
}

void Synth::setOutputLevel(int channelIndex, double gain)
{
	assert(channelIndex > 0 && channelIndex < m_numOutChnls);
	m_trims[channelIndex] = gain;
}

void Synth::setMix(int channelIndex, double mix)
{
	assert(m_mix.size() > channelIndex && channelIndex >= 0);
	m_mix[channelIndex] = mix;
}

void Synth::setTrim(int channelIndex, double trim)
{
	assert(m_trims.size() > channelIndex && channelIndex >= 0);
	m_trims[channelIndex] = trim;
}

void Synth::setAmModBreakpoints(QList<ModBreakpoint> amBreakpoints)
{
	m_amModBreakpoints = amBreakpoints;
}

void Synth::setFmModBreakpoints(QList<ModBreakpoint> fmBreakpoints)
{
	m_fmModBreakpoints = fmBreakpoints;
}

void Synth::defineTopology(Topology topology)
{
	m_topology = topology;
}

int Synth::processBuffer()
{
	int insamps = getBuffer();
	analyseBuffer(insamps);
	int outsamps = synthesizeBuffer(insamps);
	// Now mix in original signal
	for (int j = 0; j < outsamps; j++) {
		for (int i = 0; i < m_numOutChnls; i++) {
			m_outBufs[i][j] += m_intRingBuf[m_ringBufRead] * (1 - m_mix[i]);
			m_outBufs[i][j] *= m_gain * m_trims[i];
		}
		m_ringBufRead++;
		if (m_ringBufRead == m_ringBufSize) {
			m_ringBufRead = 0;
		}
		if (m_ringBufRead == m_ringBufWrite) {
			std::cerr << "Synth::processBuffer overflow!" << std::endl;
		}
	}
//	interleaveBuffers(m_numOutChnls, nsamps, m_outBufs, m_outBuf);
	putBuffers(outsamps);
	return (insamps == 0 && outsamps == 0 ? -1 : 0);
}

int Synth::processBufferInterleaved()
{
	int nsamps = getBuffer();
	analyseBuffer(nsamps);
	int outsamps = synthesizeBuffer(nsamps);
	// Now mix in original signal
	for (int j = 0; j < outsamps; j++) {
		for (int i = 0; i < m_numOutChnls; i++) {
			m_outBufs[i][j] += m_intRingBuf[m_ringBufRead] * (1 - m_mix[i]);
			m_outBufs[i][j] *= m_gain * m_trims[i];
		}
		m_ringBufRead++;
		if (m_ringBufRead == m_ringBufSize) {
			m_ringBufRead = 0;
		}
		if (m_ringBufRead == m_ringBufWrite) {
			std::cerr << "Synth::processBuffer overflow!" << std::endl;
		}
	}
	interleaveBuffers(m_numOutChnls, outsamps, m_outBufs, m_outBuf);
	putBufferInterleaved(outsamps);
	return (nsamps == 0 && outsamps == 0 ? -1 : 0);
}

std::vector<std::vector<double> > Synth::getStreamMatrix()
{
	return m_modulators->getStreamMatrix();
}

void Synth::setStreamMatrix(std::vector<std::vector<double> > &matrix)
{
	m_modulators->setStreamMatrix(matrix);
}

void Synth::analyseBuffer(int bufsize)
{
	m_loris->processBuffer(m_inBuf, bufsize);
}

int Synth::synthesizeBuffer(int bufsize)
{
	int outsamps = 0;
	m_modulators->fillModBuffer(bufsize);
	PartialNode *p = m_partialCollection->partialsHead;
	PartialNode *oldp = NULL;
	for (int i = 0; i < m_numOutChnls; i++) {
		memset(m_outBufs[i], 0, bufsize * sizeof(double));
	}
	int i = 0;
	while ((int) m_elapsedSamples - m_latency < 0) {
		m_elapsedSamples++;
		i++;
		if (i == bufsize) {
			return outsamps;
		}
	}
	while (p != 0) {
		//    p->partial->printDebug();
		m_modulators->resetPosition();
		for (int j = 0; j < bufsize; j++) {
			RtBreakPoint bp = p->partial->next(m_elapsedSamples + j - m_latency - (m_predelay * m_sampleRate / 1000.0) );
			if (bp.amplitude() == 0) {
				m_modulators->nextPosition();
				if (bp.frequency() > 0) { // The partial is starting
					for (int i = 0; i < m_numOutChnls; i++) { // So set phase for all channels to the partial's starting phase
						p->partial->m_oscillators[i].setCurrentPhase(bp.phase(), m_randOffset);
					}
				}
				continue;
			}
			double fmAmount = fmForFrequency(bp.frequency());
			double amAmount = amForFrequency(bp.frequency());
			for (int i = 0; i < m_numOutChnls; i++) {
				MODSAMPLE mod = m_modulators->getModulation(i, bp.frequency());
				double bwmod = 1;
				if (m_bwAmount != 0.0) {
					double curbw = bp.bw()*m_bwAmount;
					bwmod = sqrt(1 - curbw) + (mod.bw * sqrt(2*curbw)); // From Loris
				}
				double value;
				value = p->partial->m_oscillators[i].next(
							bp.frequency() * (1 + (mod.fm * m_fmDepth * fmAmount)),
							bp.amplitude() * (1 + (mod.am * m_amDepth * amAmount)) * bwmod);
				m_outBufs[i][j] += (value * m_mix[i]);
			}
			m_modulators->nextPosition();
		}
		if ( p->partial->hasFinished() ) {
			p->partial->reset();
			if (p == m_partialCollection->partialsHead) {
				PartialNode *node = m_partialCollection->freeNodes;
				m_partialCollection->freeNodes = p;
				m_partialCollection->partialsHead = p->next;
				p = p->next;
				m_partialCollection->freeNodes->next = node;
			}
			else {
				oldp->next = p->next;
				PartialNode *node = m_partialCollection->freeNodes;
				m_partialCollection->freeNodes = p;
				p = oldp->next;
				m_partialCollection->freeNodes->next = node;
			}
			continue;
		}
		oldp = p;
		p = p->next;
	}
	m_elapsedSamples += bufsize;
	return bufsize;
}

void Synth::deinterleaveBuffer(int numFileChnls, int bufferSize,
							   double *inbuf, double **outbufs)
{
	for (int i = 0; i < numFileChnls; i ++) {
		double *buf = outbufs[i];
		for (int j = 0; j < bufferSize; j++) {
			buf[j] = inbuf[(j*numFileChnls) + i];
		}
	}
}

void Synth::interleaveBuffers(int numFileChnls, int bufferSize,
							  double **inbufs, double *outbuf)
{
	double *buf = outbuf;
	for (int j = 0; j < bufferSize; j++) {
		for (int i = 0; i < numFileChnls; i ++) {
			*buf = inbufs[i][j];
			buf++;
		}
	}

}

void Synth::setLatencyParameters(int winsize, int bufsize, int hopsize)
{
	m_latency = winsize * 2 - (bufsize - winsize/2); // Add another half winsize to compensate for attack times coming before the actual partial time!
	m_ringBufWrite = 0;
	m_ringBufRead = 0;
	// Now pass half a window to Loris of empty samples so that the window time of the first analysis window is exactly the start of
	// the actual audio data. This introduces an artificial latency, but works better for file based processing
	m_loris->reset();
	double *zeros = (double *) calloc(winsize/2, sizeof(double));
	memset(zeros, 0, sizeof(double)*winsize/2); // make sure buffer is clear
	m_loris->processBuffer(zeros, winsize/2);
	free(zeros);
	std::cerr << "Synth::setLatency " << m_latency << std::endl;
}

double Synth::amForFrequency(double frequency)
{
	Q_ASSERT(frequency < 22050 && frequency > 0.0);
	QList<ModBreakpoint>::const_iterator it = m_amModBreakpoints.constBegin();
	QList<ModBreakpoint>::const_iterator end = m_amModBreakpoints.constEnd();
	ModBreakpoint oldbp = *it;
	double mod = 1.0;
	++it;
	for (; it != end; ++it) {
		ModBreakpoint bp = *it;
		if (frequency > oldbp.frequency && frequency < bp.frequency) { // frequency falls between these two points
			if (bp.frequency == oldbp.frequency) {
				mod = oldbp.frequency;
			} else {
				mod = oldbp.modulation +( (frequency - oldbp.frequency) * (bp.modulation - oldbp.modulation)
						/(bp.frequency - oldbp.frequency) );
			}
			break;
		}
		oldbp = bp;
	}
	return mod;
}

double Synth::fmForFrequency(double frequency)
{
	Q_ASSERT(frequency < 22050 && frequency > 0.0);
	QList<ModBreakpoint>::const_iterator it = m_fmModBreakpoints.constBegin();
	QList<ModBreakpoint>::const_iterator end = m_fmModBreakpoints.constEnd();
	ModBreakpoint oldbp = *it;
	double mod = 1.0;
	++it;
	for (; it != end; ++it) {
		ModBreakpoint bp = *it;
		if (frequency > oldbp.frequency && frequency < bp.frequency) { // frequency falls between these two points
			if (bp.frequency == oldbp.frequency) {
				mod = oldbp.frequency;
			} else {
				mod = oldbp.modulation +( (frequency - oldbp.frequency) * (bp.modulation - oldbp.modulation)
						/(bp.frequency - oldbp.frequency) );
			}
			break;
		}
		oldbp = bp;
	}
	return mod;
}
