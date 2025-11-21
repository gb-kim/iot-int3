#ifndef CAL_UTIL_H
#define CAL_UTIL_H


namespace dutil
{


    void   Savitzky_Golay_smoothing(int point_number, double* y_series, double* destY);
    void   cal_polyregress(double *data_x, double *data_y, int data_length, int p, double* ret);
    double cal_correlation_coefficient(double *data_x, double *data_y, int data_len, double *terms, int terms_len);
    double cal_fx(double x, double *terms, int terms_len);
    double cal_standard_error(double *data_x, double *data_y, int data_len, double *terms, int terms_len);
    double cal_standard_error2(double *data_x, double *data_y, int data_len, double *terms, int terms_len, double reject_rate);
    void   cal_asc_sort(double *arr, int arr_leng);
    void   cal_des_sort(double *arr, int arr_leng);
    void   cal_zero_buttom(double *arr, int arr_leng);
    double cal_simul(double *ref, double *mes, int length, int start, int end, double *err, double *r2);
    int    gauss_deviation(double *buf, double *gbuf, int len, double &peak, double &pkpos, double &pdiam, double &pdev, double base, double cut_level);


}


#endif // CAL_UTIL_H
