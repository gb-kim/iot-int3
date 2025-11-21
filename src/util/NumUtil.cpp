#include <stdio.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <cmath>
#include "NumUtil.h"


bool dutil::isIntNum(char *str)
{
    size_t  len = strlen(str);
    if ( (str == nullptr) || (len == 0) ) return false;

    for(size_t i = 0; i < len; i++)
    {
        if ( (i == 0) && (str[0] == '-') ) continue;
        if (isdigit(str[i]) == false)
            return false;
    }
    return true;
}

bool dutil::isFloatNum(char *str)
{
    size_t  len = strlen(str);
    size_t  dot_offset = 0, dot_cnt = 0;
    if ( (str == nullptr) || (len == 0) ) return false;

    for(size_t i = 0; i < len; i++)
    {
        if ( (i == 0) && (str[0] == '-') ) continue;
        if (str[i] == '.')
        {
            dot_cnt++;
            dot_offset = i;
            continue;
        }
        if (isdigit(str[i]) == false)
            return false;
    }

    if (dot_cnt > 1) return false;
    if (str[0] == '-')
    {
        if ( !((dot_offset > 1) && (dot_offset < len - 2)) ) return false;
    }
    else
    {
        if ( !((dot_offset > 0) && (dot_offset < len - 1)) ) return false;
    }

    return true;
}

bool dutil::compareFloat(float x, float y, float epsilon)
{
    if (std::fabs(x - y) < epsilon)
    {
        return true; // they are same
    }
    return false; // they are not same
}
bool dutil::compareDouble(double x, double y, double epsilon)
{
    if (std::fabs(x - y) < epsilon)
    {
        return true; // they are same
    }
    return false; // they are not same
}

// compare callback function for qsort
int dutil::CMP_UINT16_ASCENDING(const void *p1, const void *p2)
{
    uint16_t  num1 = *(uint16_t*)p1;
    uint16_t  num2 = *(uint16_t*)p2;
    if (num1 < num2)  return -1;
    if (num1 > num2)  return 1;
    return 0;
}

int dutil::CMP_UINT16_DESCENDING(const void *p1, const void *p2)
{
    uint16_t  num1 = *(uint16_t*)p1;
    uint16_t  num2 = *(uint16_t*)p2;
    if (num1 < num2)  return 1;
    if (num1 > num2)  return -1;
    return 0;
}

int dutil::CMP_UINT32_ASCENDING(const void *p1, const void *p2)
{
    uint32_t  num1 = *(uint32_t*)p1;
    uint32_t  num2 = *(uint32_t*)p2;
    if (num1 < num2)  return -1;
    if (num1 > num2)  return 1;
    return 0;
}

int dutil::CMP_UINT32_DESCENDING(const void *p1, const void *p2)
{
    uint32_t  num1 = *(uint32_t*)p1;
    uint32_t  num2 = *(uint32_t*)p2;
    if (num1 < num2)  return 1;
    if (num1 > num2)  return -1;
    return 0;
}

int dutil::CMP_FLOAT_ASCENDING(const void *p1, const void *p2)
{
    float  num1 = *(float*)p1;
    float  num2 = *(float*)p2;
    if (num1 < num2)  return -1;
    if (num1 > num2)  return 1;
    return 0;
}

int dutil::CMP_FLOAT_DESCENDING(const void *p1, const void *p2)
{
    float  num1 = *(float*)p1;
    float  num2 = *(float*)p2;
    if (num1 < num2)  return 1;
    if (num1 > num2)  return -1;
    return 0;
}

int dutil::CMP_DOUBLE_ASCENDING(const void *p1, const void *p2)
{
    double  num1 = *(double*)p1;
    double  num2 = *(double*)p2;
    if (num1 < num2)  return -1;
    if (num1 > num2)  return 1;
    return 0;
}

int dutil::CMP_DOUBLE_DESCENDING(const void *p1, const void *p2)
{
    double  num1 = *(double*)p1;
    double  num2 = *(double*)p2;
    if (num1 < num2)  return 1;
    if (num1 > num2)  return -1;
    return 0;
}
