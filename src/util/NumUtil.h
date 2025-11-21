#ifndef NUM_UTIL_H
#define NUM_UTIL_H

namespace dutil
{
    bool isIntNum(char *str);
    bool isFloatNum(char *str);
    bool compareFloat(float x, float y, float epsilon = 0.01f);
    bool compareDouble(double x, double y, double epsilon = 0.0000001);


    // compare callback function for qsort
    int CMP_UINT16_ASCENDING(const void *p1, const void *p2);
    int CMP_UINT16_DESCENDING(const void *p1, const void *p2);
    int CMP_UINT32_ASCENDING(const void *p1, const void *p2);
    int CMP_UINT32_DESCENDING(const void *p1, const void *p2);
    int CMP_FLOAT_ASCENDING(const void *p1, const void *p2);
    int CMP_FLOAT_DESCENDING(const void *p1, const void *p2);
    int CMP_DOUBLE_ASCENDING(const void *p1, const void *p2);
    int CMP_DOUBLE_DESCENDING(const void *p1, const void *p2);
}

#endif //NUM_UTIL_H
