#ifndef APP_RELEASE_UTIL_H
#define APP_RELEASE_UTIL_H

#include <stdint.h>

namespace dutil
{
    // model magic code
    enum
    {
        DGAX2_RELEASE_MAGIC  = 0xcafe0001,
        GGA_70_RELEASE_MAGIC = 0xcafe0002,
        DSM_XG_RELEASE_MAGIC = 0xcafe0003,
        PGA_91_RELEASE_MAGIC = 0xcafe0004,
        LCD_80_RELEASE_MAGIC = 0xcafe0005,
        LSM_30_RELEASE_MAGIC = 0xcafe0006,
        RSM_60_RELEASE_MAGIC = 0xcafe0007,
        LSM_50_RELEASE_MAGIC = 0xcafe0008,
        LGH_80_RELEASE_MAGIC = 0xcafe0009,

        LCS_80_RELEASE_MAGIC = 0xcafe000A,
        TGA_50_RELEASE_MAGIC = 0xcafe000B,
        TGA_30_RELEASE_MAGIC = 0xcafe000C,
        RGA_60_RELEASE_MAGIC = 0xcafe000D,
        SCD_90_RELEASE_MAGIC = 0xcafe000E,

        LST_30_RELEASE_MAGIC = 0xcafe0100,
        RSM_X_RELEASE_MAGIC  = 0xcafe0102,
        RST_X_RELEASE_MAGIC  = 0xcafe0103,
        CSM_20_RELEASE_MAGIC = 0xcafe0104,
    };

    // reuse model code for the backwards compatibility
    enum { RSM_61_RELEASE_MAGIC =  RSM_60_RELEASE_MAGIC };

    typedef struct __app_header
    {
        uint32_t  crc_32;
        uint32_t  magic;
        int32_t   major_ver;
        int32_t   minor_ver;
    } APP_HEADER;

    int  make_app_file(char *srcPath, char *dstPath, uint32_t appMagicCode, int majorVer, int minorVer);
    int  check_app_file(char *path, uint32_t appMagicCode);
}

#endif //APP_RELEASE_UTIL_H
