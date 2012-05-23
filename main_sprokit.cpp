/**
@mainpage SpatialProcessor

@author Andres Cabrera

This application processes the spatial image of a sound source in the frequency domain. Requires the Qt, IRCAM SDIF library,
and libsndfile to be built.

 * \defgroup Synthesizer Synthesizer classes
 * \defgroup Configuration Configuration Classes
 * \defgroup Generators Generator classes
*/

#include <QtGui/QApplication>
#include "mainwindow_sprokit.h"

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	MainWindow_Sprokit w;
	w.show();
	return a.exec();
}
