#include "BitUtil.h"


int32_t dutil::BitCount(uint32_t val)
{
    unsigned int cnt = val - ((val >> 1) & 033333333333) - ((val >> 2) & 011111111111);
    return ((cnt + (cnt >> 3)) & 030707070707) % 63;
}
