
#include "sdif.h"


void twotones();
void glissando();
void offsets();
void offsets2();
void offsets3();
void pulse();
void pulsegliss();
void noise1();

int main(int argc, char *argv[])
{
  SdifGenInit ("");

  twotones();
  glissando();
  offsets();
  offsets2();
  offsets3();
  pulse();
  pulsegliss();
  noise1();

  SdifGenKill();
  return 0;
}

void twotones()
{
  SdifFileT *file = SdifFOpen("twotones.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 2;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {2, 440, 0.2, 0, 0, 0, 0, 0,
                           4, 1000, 0.1, 0, 0, 0, 0 ,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void glissando()
{
  SdifFileT *file = SdifFOpen("glissando.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 2;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {2, 440, 0.2, 0, 0, 0, 0, 0,
                           4, 1000, 0.1, 0, 0, 0, 0 ,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFloat4 mydata2[16] = {2, 880, 0.2, 0, 0, 0, 0, 0,
                           4, 2000, 0.1, 0, 0, 0, 0 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata2[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFloat4 mydata3[16] = {2, 440, 0.05, 0, 0, 0, 0, 0,
                           4, 440, 0.05, 0, 0, 0, 0 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata3[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 5;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}


void offsets()
{
  SdifFileT *file = SdifFOpen("offsets.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 1;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[8] = {4, 1000, 0.1, 0, 0, 0, 0.5,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFloat4 mydata2[8] = {4, 2000, 0.1, 0, 0, 0, 0.5 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata2[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFloat4 mydata3[8] = {4, 440, 0.05, 0, 0, 0, 0 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata3[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 5;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void offsets2()
{
  SdifFileT *file = SdifFOpen("offsets2.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 2;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {2, 440, 0.2, 0, 0, 0, 0, 0,
                           4, 1000, 0.1, 0, 0, 0, 0.5 ,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFloat4 mydata2[16] = {2, 880, 0.2, 0, 0, 0, 0, 0,
                           4, 2000, 0.1, 0, 0, 0, 0.5 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata2[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFloat4 mydata3[16] = {2, 440, 0.05, 0, 0, 0, 0.5, 0,
                           4, 440, 0.05, 0, 0, 0, 0 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata3[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 5;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void offsets3()
{
  SdifFileT *file = SdifFOpen("offsets3.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 2;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {2, 440, 0.2, 0, 0, 0, 0, 0,
                           4, 1000, 0, 0, 0, 0, 0.5 ,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFloat4 mydata2[16] = {2, 880, 0.2, 0, 0, 0, 0, 0,
                           4, 1000, 0.1, 0, 0, 0, 0.5 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata2[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFloat4 mydata3[16] = {2, 880, 0.05, 0, 0, 0, 0.5, 0,
                           4, 1000, 0.05, 0, 0, 0, 0 ,0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata3[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 5;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void pulse()
{
  SdifFileT *file = SdifFOpen("pulse.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 16;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  double baseFreq = 300;
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows/ 2; i++) {
    data[(i*ncols) + 0] =  (i*2) + 2;
    data[(i*ncols) + 1] =  baseFreq*(i + 1);
    data[(i*ncols) + 2] =  0.01;
    data[(i*ncols) + 3] =  0;
    data[(i*ncols) + 4] =  0;
    data[(i*ncols) + 5] =  16/(i+1);
    data[(i*ncols) + 6] =  0;
    data[(i*ncols) + 7] =  0;
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void pulsegliss()
{
  SdifFileT *file = SdifFOpen("pulsegliss.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 16;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  double baseFreq = 300;
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows/ 2; i++) {
    data[(i*ncols) + 0] =  (i*2) + 2;
    data[(i*ncols) + 1] =  baseFreq*(i + 1);
    data[(i*ncols) + 2] =  0.01;
    data[(i*ncols) + 3] =  0;
    data[(i*ncols) + 4] =  0;
    data[(i*ncols) + 5] =  16/(i+1);
    data[(i*ncols) + 6] =  0;
    data[(i*ncols) + 7] =  0;
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  for (int i = 0; i < nrows/ 2; i++) {
    data[(i*ncols) + 0] =  (i*2) + 2;
    data[(i*ncols) + 1] =  baseFreq*2*(i + 1);
    data[(i*ncols) + 2] =  0.01;
    data[(i*ncols) + 3] =  0;
    data[(i*ncols) + 4] =  0;
    data[(i*ncols) + 5] =  16/(i+1);
    data[(i*ncols) + 6] =  0;
    data[(i*ncols) + 7] =  0;
  }
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void noise1()
{
  SdifFileT *file = SdifFOpen("noise1.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 1;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {0, 440, 0.2, 0, 0, 0, 0, 0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFloat4 mydata2[16] = {0, 440, 0.2, 0, 1, 0, 0, 0};
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata2[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 3;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 4;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}

void noise2()
{
  SdifFileT *file = SdifFOpen("noise2.sdif", eWriteFile);  /* Open file for writing */
  /* Here, you could add some text data to the name-value tables */
  SdifFWriteGeneralHeader  (file);    /* Write file header information */
  SdifFWriteAllASCIIChunks (file);    /* Write ASCII header information */

  SdifSignature mysig  = SdifSignatureConst ('1','T','R','C');
  /* 	Writing can be done in different flavours: For the common case of a frame with one matrix, use: */
  SdifUInt4      mystream  = 0;
  SdifFloat8     mytime = 0;
  SdifUInt4      nrows = 2;
  SdifUInt4      ncols = 8;
//  m_freqIndex = 1;
//  m_ampIndex = 2;
//  m_phsIndex = 3;
//  m_bwIndex = 4;
//  m_offsetIndex = 6;
  SdifFloat4 mydata[16] = {2, 440, 0.2, 0, 1, 0, 0, 0,
                           4, 1000, 0.1, 0, 1, 0, 0 ,0};
  SdifFloat4 data[nrows*ncols];
  for (int i = 0; i < nrows*ncols; i++) {
    data[i] =  mydata[i];
  }
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 1;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  mytime = 2;
  SdifFWriteFrameAndOneMatrix (file, mysig, mystream, mytime,             /* frame header */
                               mysig, eFloat4, nrows, ncols, data); /* matrix */
  SdifFClose (file);
}
