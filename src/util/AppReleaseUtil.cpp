#include "AppReleaseUtil.h"
#include "dw_features.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "crc32.h"

int dutil::make_app_file(char *srcPath, char *dstPath, uint32_t appMagicCode, int majorVer, int minorVer)
{
    APP_HEADER  appHeader;
    FILE        *srcfp = nullptr;
    FILE        *dstfp = nullptr;
    uint8_t     *buf = nullptr;
    size_t      len, srcFileSize;
    int         nRet = 0;

    if ( (srcPath == nullptr) || (dstPath == nullptr) ) return -1;

    srcfp = fopen(srcPath, "rb");
    dstfp = fopen(srcPath, "wb");

    if ( (srcfp == nullptr) || (dstfp == nullptr) )
    {
        nRet = -2;
        goto __error;
    }

    fseek(srcfp, 0, SEEK_END);
    srcFileSize = static_cast<size_t>(ftell(srcfp));
    rewind(srcfp);

    buf = static_cast<uint8_t*>(malloc(sizeof(APP_HEADER) + srcFileSize));
    if (buf == nullptr)
    {
        nRet = -3;
        goto __error;
    }

    len = fread(buf + sizeof(APP_HEADER), sizeof(char), srcFileSize, srcfp);

    if (len != srcFileSize)
    {
        nRet = -4;
        goto __error;
    }

    appHeader.magic     = appMagicCode;
    appHeader.major_ver = majorVer;
    appHeader.minor_ver = minorVer;
    memcpy(buf, &appHeader, sizeof(appHeader));

    appHeader.crc_32 = dutil::crc32(0, buf + 4, static_cast<int>((sizeof(APP_HEADER) - 4) + srcFileSize));
    memcpy(buf, &appHeader, sizeof(appHeader)); // one more copy to fill out crc data

    len = fwrite(buf, sizeof(char), sizeof(APP_HEADER) + srcFileSize, dstfp);
    if (len != sizeof(APP_HEADER) + srcFileSize)
    {
        nRet = -5;
        goto __error;
    }

    fflush(dstfp);

__error:
    if (srcfp != nullptr) fclose(srcfp);
    if (dstfp != nullptr) fclose(dstfp);
    if (buf   != nullptr) free(buf);

#if (!F_RUN_ON_WINDOWS)
    sync();
#endif

    return nRet;
}

int dutil::check_app_file(char *path, uint32_t appMagicCode)
{
    APP_HEADER  appHeader;
    FILE        *fp = nullptr;
    size_t      len, fileSize;
    uint8_t     *buf = nullptr;
    uint32_t    crc32;
    int         nRet = 0;

    if (path == nullptr) return -1;

    fp = fopen(path, "rb");
    if (fp == nullptr)
    {
        nRet = -2;
        goto __error;
    }

    fseek(fp, 0, SEEK_END);
    fileSize = static_cast<size_t>(ftell(fp));
    rewind(fp);

    buf = static_cast<uint8_t*>(malloc(fileSize));
    if (buf == nullptr)
    {
        nRet = -3;
        goto __error;
    }

    len = fread(buf, sizeof(char), fileSize, fp);
    if (len != fileSize)
    {
        nRet = -4;
        goto __error;
    }

    memcpy(&appHeader, buf, sizeof(appHeader));

    if (appHeader.magic != appMagicCode)
    {
        nRet = -5;
        goto __error;
    }

    crc32 = dutil::crc32(0, buf + 4, static_cast<int>(fileSize - 4));
    if (appHeader.crc_32 != crc32)
    {
        nRet = -6;
        goto __error;
    }

__error:
    if (fp  != nullptr) fclose(fp);
    if (buf != nullptr) free(buf);
    return nRet;
}
