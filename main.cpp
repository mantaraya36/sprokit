/**
@mainpage SpatialProcessor

@author Andres Cabrera

This application processes the spatial image of a sound source in the frequency domain. Requires the Qt, IRCAM SDIF library,
and libsndfile to be built.

 * \defgroup Synthesizer Synthesizer classes
 * \defgroup Configuration Configuration Classes
 * \defgroup Generators Generator classes

 \todo Use masking or setting a threshold to reduce data. A threshold can be set which is simple enough, but masking may require buffering a few more frames of data to make sure the maker and the masked are both relevant.
*/

#include <QtGui/QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	MainWindow w;
	w.show();
	return a.exec();
}
