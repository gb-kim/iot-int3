#include "CalUtil.h"
#include <math.h>
#include <malloc.h>
#include <stdlib.h>
#include <algorithm>
#include <string.h>
#include "dw_types.h"
#include "NumUtil.h"

using namespace std;

void dutil::Savitzky_Golay_smoothing(int point_number, double* y_series, double* destY)
{
    int k = 0;

#if 1
    int A[] = {-21, -6, 7, 18, 27, 34, 39, 42, 43, 42, 39, 34, 27, 18, 7, -6, -21};
    int n = 8;
    double denominator = 323;
#endif

#if 0
    int A[] = {-11, 0, 9, 16, 21, 24, 25, 24, 21, 16, 9, 0, -11};
    int n = 6;
    double denominator = 143;
#endif

#if 0
    int A[] = {-21, 14, 39, 54, 59, 54, 39, 14, -21};
    int n = 4;
    double denominator = 231;
#endif

#if 0
    int A[] = {-3, 12, 17, 12, -3};
    int n = 2;
    double denominator = 35;
#endif

    for (k = 0; k < n; k++)
    {
        destY[k] = y_series[k];
    }

    for (k = n; k < point_number - n; k++)
    {
        int i = 0;
        double nominator = 0.0;

        for (i = -n; i <= n; i++)
        {
            nominator += (A[n + i] * y_series[k + i]);
        }

        double y = nominator / denominator;

        destY[k] = y;
    }

    for (k = point_number - n; k < point_number; k++)
    {
        destY[k] = y_series[k];
    }
}


static inline void _cal_gauss_jordan_divide(double **a, int i, int j, int m)
{
    int q;

    for (q = j + 1; q < m; ++q)
    {
        a[i][q] /= a[i][j];
    }

    a[i][j] = 1;
}


static inline void _cal_gauss_jordan_eliminate(double **a, int i, int j, int n, int m)
{
    int k;
    int q;

    for (k = 0; k < n; ++k)
    {
        if ( (k != i) && (dutil::compareDouble(a[k][j], 0.0) == false))
        {
            for (q = j + 1; q < m; ++q)
            {
                a[k][q] -= a[k][j] * a[i][q];
            }
            a[k][j] = 0;
        }
    }
}

static inline void _cal_gauss_jordan_echelonize(double **a, int row_count, int column_count) {
    int n;
    int m;
    int i;
    int j;
    int k;
    double *temp;

    n = row_count;
    m = column_count;
    i = 0;
    j = 0;

    while (i < n && j < m)
    {
        k = i;
        while ( (k < n) && (dutil::compareDouble(a[k][j], 0) == true) )
        {
            ++k;
        }

        if (k < n)
        {
            if (k != i)
            {
                temp = a[i];
                a[i] = a[k];
                a[k] = temp;
            }

            if (dutil::compareDouble(a[i][j], 1.0) == false)
            {
                _cal_gauss_jordan_divide(a, i, j, m);
            }

            _cal_gauss_jordan_eliminate(a, i, j, n, m);
            i++;
        }
        j++;
    }
}

void dutil::cal_polyregress(double *data_x, double *data_y, int data_length, int p, double* ret)
{
    int n;
    int r;
    int c;
    int rs;
    int i;
    int j;
    int k;
    double **m;
    double *mpc;

    n = data_length;
    ++p;
    rs = 2 * p - 1;

    m = static_cast<double**>(malloc(sizeof(double) * static_cast<size_t>(p)));
    for (i = 0; i < p; ++i)
    {
        m[i] = static_cast<double*>(malloc(sizeof(double) * static_cast<size_t>(p + 1)));
        for (k = 0; k < p + 1; ++k)
        {
            m[i][k] = 0.0;
        }
    }

    mpc = static_cast<double*>(malloc(sizeof(double) * static_cast<size_t>(rs)));
    for (i = 0; i < rs; ++i)
    {
        mpc[i] = 0.0;
    }
    mpc[0] = n;

    for (i = 0; i < n; ++i)
    {
        for (r = 1; r < rs; ++r)
        {
            mpc[r] += pow(data_x[i], r);
        }

        m[0][p] += data_y[i];
        for (r = 1; r < p; ++r)
        {
            m[r][p] += pow(data_x[i], r) * data_y[i];
        }
    }

    for (r = 0; r < p; ++r)
    {
        for (c = 0; c < p; ++c)
        {
            m[r][c] = mpc[r + c];
        }
    }

    _cal_gauss_jordan_echelonize(m, p, p + 1);

    for (j = 0; j < p; ++j)
    {
        ret[j] = m[j][p];
    }

    for (i = 0; i < p; ++i)
    {
        free(m[i]);
    }
    free(m);
    free(mpc);
}

double dutil::cal_correlation_coefficient(double *data_x, double *data_y, int data_len, double *terms, int terms_len)
{
    int n;
    double r;
    double sx;
    double sx2;
    double sy;
    double sy2;
    double sxy;
    double x;
    double y;
    double div;

    r = 0;
    n = data_len;
    sx = 0;
    sx2 = 0;
    sy = 0;
    sy2 = 0;
    sxy = 0;

    for (int i = 0; i < n; ++i)
    {
        x = cal_fx(data_x[i], terms, terms_len);
        y = data_y[i];
        sx += x;
        sy += y;
        sxy += x * y;
        sx2 += x * x;
        sy2 += y * y;
    }

    div = sqrt((sx2 - (sx * sx) / n) * (sy2 - (sy * sy) / n));
    if (dutil::compareDouble(div, 0.0) == false)
    {
        r = pow((sxy - (sx * sy) / n) / div, 2);
    }

    return r;
}

double dutil::cal_fx(double x, double *terms, int terms_len)
{
    double a;
    double *c;
    int e;

    a = 0;
    e = 0;
    c = terms;

    while (0 <= terms_len)
    {
        a += (*c) * pow(x, e);
        e++;
        c++;
        --terms_len;
    }

    return a;
}

#if 0
static void _dga_cal_asc_sort(double *arr, double *arr2, int arr_leng)
{
    for (int k = 0; k < arr_leng; k++)
    {
        for (int j = k + 1; j < arr_leng; j++)
        {
            if (arr[k] < arr[j])
            {
                double temp;
                double temp2;

                temp = arr[j];
                temp2 = arr2[j];
                arr[j] = arr[k];
                arr2[j] = arr2[k];
                arr[k] = temp;
                arr2[k] = temp2;
            }
        }
    }
}
#endif

double dutil::cal_standard_error2(double *data_x, double *data_y, int data_len, double *terms, int terms_len, double reject_rate)
{
    double r;
    double a;
    int n;
    double *d[2];
    int c;

    reject_rate = 0.3;

    r = 0;
    n = data_len;

    if (n <= 2)
    {
        return r;
    }

    for (int i = 0; i < 2; ++i)
    {
        d[i] = static_cast<double*>(malloc(static_cast<size_t>(data_len) * sizeof(double)));
        if (d[i] == nullptr)
        {
            for (int j = 0; j < i - 1; ++j)
            {
                free(d[1]);
            }

            return 0xffffffff;
        }
    }

    for (int i = 0; i < n; ++i)
    {
        d[0][i] = cal_fx(data_x[i], terms, terms_len) - data_y[i];
        d[1][i] = i;
    }
//	_dga_cal_asc_sort(d[0], d[1], n);

    a = 0;
    c = 0;
    for (int i = 0; i < n; ++i)
    {
        //for (int j = 0; j < n * reject_rate; ++j)
        //{
        //	if (i == d[1][j])
        //	{
        //		TRACE("MAX:%d\n", d[1][i]);
        //		continue;
        //	}
        //	if (i == d[1][(n - 1) - j])
        //	{
        //		TRACE("MIN:%d\n", d[1][i]);
        //		continue;
        //	}
        //}
            a += pow(d[0][i], 2);
            ++c;
    }

    r = sqrt(a / (c - 2));

    free(d[0]);
    free(d[1]);

    DW_UNUSED(reject_rate);

    return r;
}

double dutil::cal_standard_error(double *data_x, double *data_y, int data_len, double *terms, int terms_len)
{
    double r;
    double a;
    int n;

    r = 0;
    n = data_len;

    if (n > 2)
    {
        a = 0;
        for (int i = 0; i < n; ++i)
        {
            a += pow(cal_fx(data_x[i], terms, terms_len) - data_y[i], 2);
        }
#if 1
        r = sqrt(a / (n - 2));
#else
        r = sqrt(a / n);
#endif
    }

    return r;
}

double cal_standard_error(double *data1, double *data2, int data_len)
{
    double r;
    double a;
    int n;

    r = 0;
    n = data_len;

    if (n > 2)
    {
        a = 0;
        for (int i = 0; i < n; ++i)
        {
            a += pow(data1[i] - data2[i], 2);
        }
#if 1
        r = sqrt(a / (n - 2));
#else
        r = sqrt(a / n);
#endif
    }

    return r;
}

double cal_simul(double *_ref, double *_mes, int _length, int start, int end, double *err, double *r2)
{
    double rate;
    double *ref;
    double *mes;
    int length;
    double min1;
    double min2;
    double term[2];

    rate = 0;
    ref = _ref + start;
    mes = _mes + start;
    length = end - start + 1;
    term[0] = 0;
    term[1] = 0;

    min1 = dutil::cal_standard_error(ref, mes, length, term, 1);
    min2 = 0;
    rate = 0;

    for (double i = 0.0; i <= 10.0; i+= 1.0)
    {
        double val;

        term[1] = i;
        val = dutil::cal_standard_error(ref, mes, length, term, 1);
        if (val < min1)
        {
            min1 = val;
            rate = i;
        }
    }
    //if (min1 < 0.0025 && 0.90 < cal_correlation_coefficient(ref, mes, length, term, 1))
    //	return 1.0;

    min2 = rate;
    min2 = min2 < 1.0 ? 1.0 : min2;
    for (double i = min2 - 1.0; i <= min2 + 1.0; i += 0.1)
    {
        double val;

        term[1] = i;
        val = dutil::cal_standard_error(ref, mes, length, term, 1);
        if (val < min1)
        {
            min1 = val;
            rate = i;
        }
    }

    min2 = rate;
    min2 = min2 < 0.1 ? 0.1 : min2;
    for (double i = min2 - 0.1; i <= min2 + 0.1; i += 0.01)
    {
        double val;

        term[1] = i;
        val = dutil::cal_standard_error(ref, mes, length, term, 1);
        if (val < min1)
        {
            min1 = val;
            rate = i;
        }
    }

    min2 = rate;
    min2 = min2 < 0.01 ? 0.01 : min2;
    for (double i = min2 - 0.01; i <= min2 + 0.01; i += 0.001)
    {
        double val;

        term[1] = i;
        val = dutil::cal_standard_error(ref, mes, length, term, 1);
        if (val < min1)
        {
            min1 = val;
            rate = i;
        }
    }

    min2 = rate;
    min2 = min2 < 0.001 ? 0.001 : min2;
    for (double i = min2 - 0.001; i <= min2 + 0.001; i += 0.0001)
    {
        double val;

        term[1] = i;
        val = dutil::cal_standard_error(ref, mes, length, term, 1);
        if (val < min1)
        {
            min1 = val;
            rate = i;
        }
    }

    term[1] = rate;
    *r2 = dutil::cal_correlation_coefficient(ref, mes, length, term, 1);

    if (*r2 < 0.50)
        return 0.0;

    //if (min1 < 0.0025 && 0.90 < cal_correlation_coefficient(ref, mes, length, term, 1))
    //	return 1.0;

    *err = min1;

    DW_UNUSED(_length);

    return static_cast<int>(rate * 10000.0) / 10000.0;
}

void dutil::cal_zero_buttom(double *arr, int arr_leng)
{
    double m;

    m = arr[0];
    for (int i = 0; i < arr_leng; i++)
    {
        if (m > arr[i])
        {
            m = arr[i];
        }
    }
    m = -m;

    for (int i = 0; i < arr_leng; i++)
    {
        arr[i] += m;
    }
}

void dutil::cal_asc_sort(double *arr, int arr_leng)
{
    for (int k = 0; k < arr_leng; k++)
    {
        for (int j = k + 1; j < arr_leng; j++)
        {
            if (arr[k] < arr[j])
            {
                double temp = arr[j];
                arr[j] = arr[k];
                arr[k] = temp;
            }
        }
    }
}

void dutil::cal_des_sort(double *arr, int arr_leng)
{
    for (int k = 0; k < arr_leng; k++)
    {
        for (int j = k + 1; j < arr_leng; j++)
        {
            if (arr[k] > arr[j])
            {
                double temp = arr[j];
                arr[j] = arr[k];
                arr[k] = temp;
            }
        }
    }
}

//---------------------------------------------------------------------------
static void _dw_gaussian_fit(double *pix, double *gbuf,int npix, double mininten, double A, double B, double T, double *a, double *b, double *r2)
{
    /* pix is the row of pixel data
       gbuf is output of fit gaussian
       npix is the number of pixels in the row
       A is the current amplitude estimate (0 < A < 256)
       B is the current width estimate (in pixels)
       T is the centroid (assumed to be accurate/constant; 0 < T < npix)
       a is the calculated correction for A
       b is the calculated correction for B
       r2 is the r?goodness-of-fit for the revised estimators
    */
    /* note that it would be intuitive for this function to return r2 */

    /* SUMMATION VARIABLES */
    /* for each pixel : */
    double x; /* the distance of the pixel from the centroid = i-T */
    double u; /* the partial derivative of the Gaussian estimate w.r.t. A */
    double v; /* the partial derivative of the Gaussian estimate w.r.t. B */
    double f; /* the current Gaussian estimate */
    double F; /* the deviation of the pixel value from the estimate */
    /* overall: */
    double C=0; /* the sum of u?*/
    double D=0; /* the sum of uv */
    double E=0; /* the sum of Fu */
    double G=0; /* the sum of v?*/
    double H=0; /* the sum of Fv */
    double J=0; /* the sum of F?*/
    /* additional variables from Coherents formulas (without names) */
    double sumf=0; /* the sum of revised estimates */
    double sumF=0; /* the sum of errors in the revised estimates */
    double avgf; /* the average new estimate */
    double var; /* the variance between a pixel value and the average */
    double sumvar2=0; /* the sum of the squared variances */

    int i ;
    for(i=0 ; i<npix ; i++)                                                     /* this is the slowest part of this function */
    {
        x = static_cast<double>(i- static_cast<int>(T));
        f = A * exp(-2.*((x*x)/(B*B))) ;                                        /* (1) */
        F = (pix[i]-mininten) - f ;                                       /* (5) */
        if(dutil::compareDouble(A, 0.0) == true) A = 1 ;
        u = f / A ;                                                             /* (3) */
        if(dutil::compareDouble(B, 0.0) == true) B = 1 ;
        v = 4.* f *(x*x)/(B*B*B) ;                                              /* (4) */
        C += u*u ;
        D += u*v ;
        E += F*u ;
        G += v*v ;
        H += F*v ;
        J += F*F ;
    }
    /* new coefficient estimates */

    double temp ;
    temp = (D*D-C*G) ;
    if(dutil::compareDouble(temp, 0.0) == true) temp = 1 ;

    *b = (E*D-C*H)/ temp ;        /* (8) */
    *a = -(E*G-D*H)/temp ;       /* (9) */
    A += *a;
    B += *b;

    /* analyze estimates using new coefficients */
    J = 0 ;
    for(i=0 ; i<npix ; i++)
    {
        x = static_cast<double>(i- static_cast<int>(T));
        if(dutil::compareDouble(B, 0.0) == true) B = 1 ;
        f = A*exp(-2.*((x*x)/(B*B))) ;
        F = (pix[i]-mininten) - f ;
        gbuf[i] = mininten + f ;                                                /* PLOT IDEAL GAUSSIAN */
        sumf += f ;
        sumF += F ;
        J += F*F ;
    }
    if(npix == 0) npix = 1 ;
    avgf = sumf / npix ;

    for(i=0 ; i<npix ; i++)
    {
        //var = (double)(pix[i]-mininten) - avgf ;
        var = (pix[i]-mininten) - avgf ;
        sumvar2 += var * var ;
    }
    if(dutil::compareDouble(sumvar2, 0.0) == true) sumvar2 = 1 ;
    *r2 = 1. - sqrt(J / sumvar2) ;
}

int dutil::gauss_deviation(double *buf, double *gbuf, int len, double &peak, double &pkpos, double &pdiam, double &pdev, double base, double cut_level)
{
    int i, p1, p2, gbuf_len ;
    double pix=0, maxi=0 ;
    double sumix = 0, sumi = 0 ;
    double thresh, maxinten;
    double radius=0, center, r2=0., oldr2=0 ;
    double *temp ;

    temp = max_element(&buf[0], &buf[len]) ;
    maxi = *temp ;

    if (0 >= base)
    {
        temp = min_element(&buf[0], &buf[len]) ;
        base = *temp ;
    }

    maxinten = maxi - base ;
    thresh = maxinten * cut_level ;

    peak = 0 ;
    pkpos = 0 ;
    pdiam = 0 ;
    pdev = 0 ;

    if(len == 0) return 0 ;

    for(i=1 ; i<len-1 ; i++)
    {
        if(buf[i] < thresh) continue ;
        pix = buf[i] - thresh ;
        sumi += pix ;
        sumix += i * pix ;
    }

    for(p1=1 ; buf[p1]<=thresh && p1<len-1 ; p1++) ; // find first edge
    for(p2=len-1 ; buf[p2]<=thresh && p2>p1 ; p2--) ; // find second edge

    if(fabs(buf[p1] - thresh) > fabs(buf[p1+1] - thresh)) p1 = p1 + 1 ;
    if(fabs(buf[p2] - thresh) > fabs(buf[p2-1] - thresh)) p2 = p2 - 1 ;

    center = p1 + (p2 - p1) / 2.0 ;
    radius = (p2 - p1 + 1) / 2.0 ;

    memset(gbuf, 0, sizeof(double) * static_cast<size_t>(len));

    if(sumi < 1)                                                                  // If no points, just give center
    {
        sumix = len / 2 ;
        sumi = 1 ;
        radius = 0 ;
    }

    if(sumi >= 1 && radius > 1)
    {
        double a=0, b=0 ;
        if(cut_level > 0)
        {
            for(i=0 ; i<200 ; i++)
            {
                _dw_gaussian_fit(buf,gbuf,len,base,maxinten,radius,center,&a,&b,&r2) ;
                maxinten += a / 2;
                radius += b  / 2;
                if(r2 < 0.) r2=0. ;                                             // On horrible curves, r2 can go negative!
                if(r2<0.002 || (i>1 && a<0.001 && b<0.001)) break ;
                if(i>1 && fabs(oldr2-r2)/r2 < .0002) break ;                    // r2 didn't change
                oldr2 = r2 ;
            }
        }
        else
        {
            for(i=0 ; i<50 ; i++)
            {
                _dw_gaussian_fit(buf,gbuf,len,base,maxinten,radius,center,&a,&b,&r2) ;
                maxinten += a  / 2;
                radius += b / 2;
                if(r2<0.) r2=0. ;                                               // On horrible curves, r2 can go negative!
                if(r2<0.002 || (i>1 && a<0.001 && b<0.001)) break ;
                if(i>1 && fabs(oldr2-r2)/r2 < .0002) break ;                    // r2 didn't change
                oldr2 = r2 ;
            }
        }
    }

    pdiam = p1 ;                                                                //radius*2; 0808..
    pdev = r2 ;
    peak = maxinten ;

    for(i=0 ; i<len ; i++)
    {
        if(gbuf[i] >= maxinten) pkpos = i ;
    }

    gbuf_len = p2 - p1 + 1 ;
    return gbuf_len ;
}
