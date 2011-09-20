#include <vector>
#include <iostream>
#include <cassert>

#include "rtpartial.h"
#include "sdifsynth.h"

#define MAX_SDIF_COLS 8

///// \todo set sample rate from input file
//SdifSynth::SdifSynth(double sampleRate, int numInChnls,
//					 int numOutChnls, std::string inputName,
//					 std::string outputName, int numOscillators,
//					 int outBitDepth, int bufferSize) :
//	FileSynth(sampleRate, numInChnls, numOutChnls, outputName,
//			  numOscillators, outBitDepth, bufferSize)
//{
//	SdifGenInit ("");
//	assert(!inputName.empty());
//	if (!SdifCheckFileFormat (inputName.c_str())) {
//		std::cerr << "SdifSynth::syntheziseFile() invalid file:" << inputName << std::endl;
//		m_sdifFile = 0;
//		return;
//	}
//	if (m_outputName.empty()) {
//		m_outputName = inputName + ".wav";
//	}
//	/* 	Open file for reading and parse selection. (See Utilities for selection syntax.) */
//	m_sdifFile = SdifFOpen (inputName.c_str(), eReadFile);

//	// Pre-allocate vectors (to avoid having to reallocate memory during run)
//	// The sizes of these should actually be determined by the number of channels in the SDIF file, but currently only one channel is supported
//	m_sdifFrame.resize(m_numInChnls);
//	m_sdifFrameTimeSamples.resize(m_numInChnls);
//	//  m_ampDelta.resize(m_numInChnls);
//	//  m_freqDelta.resize(m_numInChnls);
//	//  m_bwDelta.resize(m_numInChnls);
//	//  m_trackActive.resize(m_numInChnls);
//	for (int i = 0; i < m_numInChnls; i++) {
//		m_sdifFrame[i].resize(m_numOscillators);
//		//    m_trackActive[i] = (bool *) calloc(m_numOscillators, sizeof(bool));
//		//    m_ampDelta[i] = (double *) calloc(m_numOscillators, sizeof(double));
//		//    m_freqDelta[i] = (double *) calloc(m_numOscillators, sizeof(double));
//		//    m_bwDelta[i] = (double *) calloc(m_numOscillators, sizeof(double));
//		for (int j = 0; j < m_numOscillators; j++) {
//			//      m_trackActive[i][j] = false;
//			m_sdifFrame[i][j].resize(MAX_SDIF_COLS);
//		}
//	}
//	SdifFReadGeneralHeader(m_sdifFile); /* Read file header */
//	SdifFReadAllASCIIChunks (m_sdifFile); /* Read ASCII header info, such as name-value tables */
//	// Assume 8-col Loris file
//	SDIF_INDEX = 0;
//	SDIF_FREQ = 1;
//	SDIF_AMP = 2;
//	SDIF_PHS = 3;
//	SDIF_BW = 4;
//	SDIF_OFFSET = 6;

//	//  5th column: noise
//	//
//	//  This is the fraction of the partial's energy spread away from the partial.  A
//	//  value of 0.0 indicates a pure sinusoidal partial, a value of 1.0 indicates a
//	//  noise band centered at the partial's frequency.  It is always narrowband
//	//  noise, centered at the partial frequency.  The exact bandwidth of the
//	//  narrowband noise seems not to be very important; the same bandwidth seems to
//	//  work well for all different sounds.  Approximately 1k bandwidth with slow but
//	//  steady rolloff is what we are using now in the Loris synthesizer. This column
//	//  has values only in the range from 0.0 to 1.0.
//	//
//	//  6th column: label
//	//  Loris associates a label with each partial.  The labeling is used in
//	//  various manipulations, for example to help find corresponding partials
//	//  when morphing two sounds.  Loris uses integer labels (represented here as
//	//  floating point numbers).  Any number of partials may have the same labels.
//	//
//	//  7th column: timeOffset
//	//
//	//  This is the time offset from the frame time for this row of data.  This
//	//  can have a value from 0 to the time until the next frame.  This indicates
//	//  the exact time of the breakpoint in the Loris envelope.
//	//
//	//  8th column: discardable
//	//
//	//  This column has value 0 or 1, and is used internally in Loris when the
//	//  SDIF file is imported into Loris.  A value 0 indicates that this row
//	//  corresponds to a true breakpoint in the original data.  A value 1
//	//  indicates that the original Loris data had no breakpoints during this
//	//  frame time, but that it did have breakpoints before and after this frame,
//	//  and the the partial was active (not dead) during this frame.  We generate
//	//  an interpolated "fake" breakpoint in the SDIF file when we export Loris
//	//  data, so that all partials that are playing during a frame time are
//	//  represented by a row in that frame.  Such "fake" breakpoints are indicated
//	//  with a 1 in this column.  The "fake" breakpoints will help applications
//	//  that want to stream these SDIF files, or that want to traverse the files
//	//  in an unusual order.  By looking at a frame, you see every partial that is
//	//  active at the time, and do not have to search other frames to see what is
//	//  active.
//	// Always read first frame
//	readNewSdifFrame(0);
//}

//SdifSynth::~SdifSynth()
//{
//	SdifFClose (m_sdifFile);
//	SdifGenKill ();
//}

///// \todo implement reading multiple channels from SDIF file
//int SdifSynth::processBuffer()
//{
//	int ret = 0;
////	while (m_elapsedSamples + m_bufferSize >= m_sdifFrameTimeSamples[0]) {  // First check if current SDIF frame has finished, if so, read a new one
////		// Apparently it's valid for Loris to produce frames with the same time (Since they can have different offsets)
////		ret = readNewSdifFrame(0);
////		//    if (m_offsetIndex == -1) { // No offset, so calculate deltas right away
////		//      double deltaSamples = newSdifFrameTimeSamples[channel]
////		//                            - oldSdifFrameTimeSamples[channel];
////		//      int j = 0; // track counter for no offset
////		//      for (int i = 0; i < m_numOscillators; i++) {  // Calculate deltas for all oscillators
////		//        if (oldSdifFrame[channel][j][m_trackIndex] < 0) { // No more tracks
////		//          break;
////		//        }
////		//        if (i == (oldSdifFrame[channel][j][m_trackIndex]) ) { // Assumes partials are sorted in sdif matrix
////		//          m_ampDelta[channel][i] = (newSdifFrame[channel][j][m_ampIndex]
////		//                                    - oldSdifFrame[channel][j][m_ampIndex])
////		//              / deltaSamples;
////		//          m_freqDelta[channel][i] = (newSdifFrame[channel][j][m_freqIndex]
////		//                                     - oldSdifFrame[channel][j][m_freqIndex])
////		//              / deltaSamples;
////		//          m_bwDelta[channel][i] = (newSdifFrame[channel][j][m_bwIndex]
////		//                                   - oldSdifFrame[channel][j][m_bwIndex])
////		//              / deltaSamples;
////		//          j++;
////		//        }
////		//      }
////		//    }
////		//    std::cout << "Time: " << (double) curElapsed/(double) m_sampleRate << std::endl;
////		int channel  = 0; // implement for multiple channels of SDIF file
////		PartialNode *p = m_partialCollection->partialsHead;
////		for (unsigned int i = 0; i < m_sdifFrame[channel].size(); i++) {
////			if (m_sdifFrame[channel][i][SDIF_INDEX] == p->number) {

////			}
////		}

////		//      while (p != 0) {  // Now traverse oscillators
////		//        if (oldSdifFrame[channel][trackCounter][SDIF_INDEX] < 0) { // No more tracks
////		//          *amp = 0;
////		//          *freq = -1; // Mark as last track
////		//          break;
////		//        }
////		//        if (*active == true) { // Track is an active track
////		//          *amp = *amp + *ampDelta;
////		//          *freq = *freq + *freqDelta;
////		//          if (m_bwIndex > 0) {
////		//            *bws = *bws + *bwDelta;
////		//          } else {
////		//            *bws = 0;
////		//          }
////		//        }
////		//        if (oscCounter == (oldSdifFrame[channel][trackCounter][SDIF_OFFSET]) ) { // Track present in SDIF file. Assumes partials are sorted in sdif matrix
////		//          if (m_offsetIndex > 0 &&
////		//              m_elapsedSamples - oldSdifFrameTimeSamples[channel]
////		//              == (unsigned int) (oldSdifFrame[channel][trackCounter][SDIF_OFFSET]*m_sampleRate)) { // Offset reached, process track breakpoint.
////		//            int newTrackIndex = 0;
////		//            while (true) { // Find index of track in new sdif frame
////		//              if (newTrackIndex >= m_numOscillators
////		//                  || newSdifFrame[channel][newTrackIndex][SDIF_FREQ] == 1) { // Last track in sdif frame
////		//                newTrackIndex = -1;
////		//                break;
////		//              }
////		//              if (oscCounter == (newSdifFrame[channel][newTrackIndex][SDIF_OFFSET])) {
////		//                break;
////		//              }
////		//              newTrackIndex++;
////		//            }
////		//            if (*active == false) { // Start of a track
////		//              *active = true;
////		//            }
////		//            if (newTrackIndex >= 0) { // if track is present on new frame
////		//              *amp = oldSdifFrame[channel][trackCounter][SDIF_AMP];
////		//              *freq = oldSdifFrame[channel][trackCounter][SDIF_FREQ];
////		//              if (SDIF_PHS > 0) {
////		//                *phs = oldSdifFrame[channel][trackCounter][SDIF_PHS];
////		//              } else {
////		//                *phs = 0;
////		//              }
////		//              if (SDIF_BW > 0) {
////		//                *bws = oldSdifFrame[channel][trackCounter][SDIF_BW];
////		//              } else {
////		//                *bws = 0;
////		//              }
////		//              double deltaSamples = newSdifFrameTimeSamples[channel]
////		//                                    - oldSdifFrameTimeSamples[channel]
////		//                                    +  ( (newSdifFrame[channel][newTrackIndex][SDIF_OFFSET]
////		//                                          - oldSdifFrame[channel][trackCounter][SDIF_OFFSET])
////		//                                         * m_sampleRate );
////		//              *ampDelta = (newSdifFrame[channel][newTrackIndex][SDIF_AMP]
////		//                             - oldSdifFrame[channel][trackCounter][SDIF_AMP])
////		//                 / deltaSamples;
////		//              *freqDelta = (newSdifFrame[channel][newTrackIndex][SDIF_FREQ]
////		//                              - oldSdifFrame[channel][trackCounter][SDIF_FREQ])
////		//                  / deltaSamples;
////		//      //        std::cout << "m_freqDelta[channel] " << m_freqDelta[channel] + oscCounter << " freqDelta " << freqDelta << std::endl;
////		//              *bwDelta = (newSdifFrame[channel][newTrackIndex][SDIF_BW]
////		//                            - oldSdifFrame[channel][trackCounter][SDIF_BW])
////		//                  / deltaSamples;
////		//            }
////		//            else { // Track not present in new frame, flush to 0
////		//              *amp = 0;
////		//              *freq = 0;  // Must set to zero in case there is a -1 here
////		//              *active = false;
////		//            }
////		//          }
////		//          trackCounter++;
////		//        }
////		//        else { // Track is not present in SDIF file
////		//          *amp = 0;
////		//          *freq = 0;  // Must set to zero in case there is a -1 here
////		//          *active = false;
////		//        }
////		//        amp++;
////		//        freq++;
////		//        phs++;
////		//        bws++;
////		//        active++;
////		//        ampDelta++;
////		//        freqDelta++;
////		//        bwDelta++;
////		//        oscCounter++;
////		//      }
////		//
////		//
////		//
////		//  }
////	}
//	return ret;
//}

////int SdifSynth::fillPathsFrame(int channel)
////{
////  if (!m_sdifFile) {
////    return -1;
////  }
////  int ret = 0;
////  int oscCounter = 0;
////  int trackCounter = 0;
//////  double *amp = m_amps;
//////  double *freq = m_freqs;
//////  double *phs = m_phs;
//////  double *bws = m_bws;
////  double *ampDelta = m_ampDelta[channel];
////  double *freqDelta = m_freqDelta[channel];
////  double *bwDelta = m_bwDelta[channel];
////  bool *active = m_trackActive[channel];


////  while (oscCounter < m_numOscillators) {  // Now traverse oscillators
////    if (oldSdifFrame[channel][trackCounter][m_trackIndex] < 0) { // No more tracks
////      *amp = 0;
////      *freq = -1; // Mark as last track
////      break;
////    }
////    if (*active == true) { // Track is an active track
////      *amp = *amp + *ampDelta;
////      *freq = *freq + *freqDelta;
////      if (m_bwIndex > 0) {
////        *bws = *bws + *bwDelta;
////      } else {
////        *bws = 0;
////      }
////    }
////    if (oscCounter == (oldSdifFrame[channel][trackCounter][m_trackIndex]) ) { // Track present in SDIF file. Assumes partials are sorted in sdif matrix
////      if (m_offsetIndex > 0 &&
////          m_elapsedSamples - oldSdifFrameTimeSamples[channel]
////          == (unsigned int) (oldSdifFrame[channel][trackCounter][m_offsetIndex]*m_sampleRate)) { // Offset reached, process track breakpoint.
////        int newTrackIndex = 0;
////        while (true) { // Find index of track in new sdif frame
////          if (newTrackIndex >= m_numOscillators
////              || newSdifFrame[channel][newTrackIndex][m_freqIndex] == 1) { // Last track in sdif frame
////            newTrackIndex = -1;
////            break;
////          }
////          if (oscCounter == (newSdifFrame[channel][newTrackIndex][m_trackIndex])) {
////            break;
////          }
////          newTrackIndex++;
////        }
////        if (*active == false) { // Start of a track
////          *active = true;
////        }
////        if (newTrackIndex >= 0) { // if track is present on new frame
////          *amp = oldSdifFrame[channel][trackCounter][m_ampIndex];
////          *freq = oldSdifFrame[channel][trackCounter][m_freqIndex];
////          if (m_phsIndex > 0) {
////            *phs = oldSdifFrame[channel][trackCounter][m_phsIndex];
////          } else {
////            *phs = 0;
////          }
////          if (m_bwIndex > 0) {
////            *bws = oldSdifFrame[channel][trackCounter][m_bwIndex];
////          } else {
////            *bws = 0;
////          }
////          double deltaSamples = newSdifFrameTimeSamples[channel]
////                                - oldSdifFrameTimeSamples[channel]
////                                +  ( (newSdifFrame[channel][newTrackIndex][m_offsetIndex]
////                                      - oldSdifFrame[channel][trackCounter][m_offsetIndex])
////                                     * m_sampleRate );
////          *ampDelta = (newSdifFrame[channel][newTrackIndex][m_ampIndex]
////                         - oldSdifFrame[channel][trackCounter][m_ampIndex])
////             / deltaSamples;
////          *freqDelta = (newSdifFrame[channel][newTrackIndex][m_freqIndex]
////                          - oldSdifFrame[channel][trackCounter][m_freqIndex])
////              / deltaSamples;
////  //        std::cout << "m_freqDelta[channel] " << m_freqDelta[channel] + oscCounter << " freqDelta " << freqDelta << std::endl;
////          *bwDelta = (newSdifFrame[channel][newTrackIndex][m_bwIndex]
////                        - oldSdifFrame[channel][trackCounter][m_bwIndex])
////              / deltaSamples;
////        }
////        else { // Track not present in new frame, flush to 0
////          *amp = 0;
////          *freq = 0;  // Must set to zero in case there is a -1 here
////          *active = false;
////        }
////      }
////      trackCounter++;
////    }
////    else { // Track is not present in SDIF file
////      *amp = 0;
////      *freq = 0;  // Must set to zero in case there is a -1 here
////      *active = false;
////    }
////    amp++;
////    freq++;
////    phs++;
////    bws++;
////    active++;
////    ampDelta++;
////    freqDelta++;
////    bwDelta++;
////    oscCounter++;
////  }
////  return ret;
////}

///**
//	\todo Doesn't accept more than one channel per SDIF file.
//	\todo No check if number of tracks in SDIF file is greater than number of oscillators
//*/
//int SdifSynth::readNewSdifFrame(int channel)
//{
//	assert(channel = 0); // Only one channel is currently supported
//	SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
//	size_t  bytesread = 0;
//	int	eof = 0;	/* End-of-file flag */

//	while (!eof  &&  SdifFLastError (m_sdifFile) == NULL)
//	{
//		bytesread += SdifFReadFrameHeader(m_sdifFile);
//		/* search for a frame we're interested in */
//		while (!SdifFCurrFrameIsSelected (m_sdifFile)
//			   ||  SdifFCurrSignature (m_sdifFile) != mysig)
//		{
//			SdifFSkipFrameData (m_sdifFile);
//			if ((eof = SdifFGetSignature(m_sdifFile, &bytesread) == eEof)) {
//				break;                                         /* eof */
//			}
//			bytesread += SdifFReadFrameHeader(m_sdifFile);
//		}
//		if (!eof)
//		{    /* Access frame header information */
//			m_sdifFrameTimeSamples[channel]     = (unsigned long) (SdifFCurrTime (m_sdifFile)*m_sampleRate);
//			SdifSignature   sig      = SdifFCurrFrameSignature (m_sdifFile);
//			SdifUInt4       streamid = SdifFCurrID (m_sdifFile);
//			std::cout << "Frame sig: " << sig << " Frame streamid: " << streamid
//					  << " Time: " << (double)m_sdifFrameTimeSamples[channel]/(double) m_sampleRate << std::endl;
//			SdifUInt4       nmatrix  = SdifFCurrNbMatrix (m_sdifFile);
//			unsigned int m;

//			/* Read all matrices in this frame matching the selection. */
//			for (m = 0; m < nmatrix; m++)
//			{
//				bytesread += SdifFReadMatrixHeader (m_sdifFile);
//				if (SdifFCurrMatrixIsSelected (m_sdifFile))
//				{    /* Access matrix header information */
////					SdifSignature	sig   = SdifFCurrMatrixSignature (m_sdifFile);
////					SdifDataTypeET	type  = SdifFCurrDataType (m_sdifFile);
//					//          std::cout << "Matrix sig: " << sig << " type: " << type << std::endl;
//					SdifInt4	nrows = SdifFCurrNbRow (m_sdifFile);
//					SdifInt4	ncols = SdifFCurrNbCol (m_sdifFile);

//					int		row, col;
//					SdifFloat8	value;

//					for (row = 0; row < nrows; row++)
//					{
//						bytesread += SdifFReadOneRow (m_sdifFile);
//						for (col = 1; col <= ncols; col++)
//						{
//							value = SdifFCurrOneRowCol (m_sdifFile, col);
//							m_sdifFrame[channel][row][col - 1] = value;
//						}
//					}
//					m_sdifFrame[channel][row][0] = -1; // Mark last row
//				}
//				else
//				{
//					bytesread += SdifFSkipMatrixData(m_sdifFile);
//				}
//				bytesread += SdifFReadPadding(m_sdifFile, SdifFPaddingCalculate(m_sdifFile->Stream, bytesread)); // FIXME Dies here!!
//			}
//			/* read next signature */
//			FILE* f = SdifFGetFILE_SwitchVerbose(m_sdifFile, 's');
//			//      std::cout << " eof: " << feof(f) << std::endl;
//			//      eof = SdifFGetSignature(m_sdifFile, &bytesread) == eEof;
//			break;  // Frame read
//		}
//	}
//	if (SdifFLastError (m_sdifFile))   /* Check for errors */
//	{
//		std::cerr << "Error reading SDIF File: " << SdifFLastError (m_sdifFile)
//				  << ". Aborting."<< std::endl;
//		return -1;
//	}
//	return 0;
//}

