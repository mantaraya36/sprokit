/**
\author Andres Cabrera
*/

#ifndef LPFILTER_H
#define LPFILTER_H

class LPFilter
{
public:
    LPFilter(double cutFreq = 500);
    ~LPFilter();

    double next(double in);

private:
    int m_order;
    double *m_a, *m_b; // Filter coefficients
    double *m_xz, *m_yz; // Delay lines
    double m_gain;
    double *buffer;
};

#endif // LPFILTER_H
