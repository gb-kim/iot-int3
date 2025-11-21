#ifndef FILE_UTIL_H
#define FILE_UTIL_H

#include <stdint.h>
#include <string>


#define FW_RELEASE_ROOT_DIRECTORY    "/mnt/usb"



/*
 * example for file copy status callback
 *    void copy_file_cb(int progress)
 *    {
 * 	      printf("progress: %d%% \r\n", progress);
 *    }
 */
typedef void (*CopyFileCB)(int progress);


using namespace std;

namespace dutil
{

    bool IsDirExist(string path);
    bool CreateDir(string path);
    bool DeleteDir(string path);
    bool GetDiskFreeSpace(string path, int64_t &avail, double &avail_percent);
    bool IsFileExist(string path);
    int  GetFileSize(string path);
    int  CopyFile(string srcPath, string destPath, CopyFileCB cb=nullptr);
    int  WriteFile(string path, char *pData, int nData, int opt=0, int offset=0, bool bFsync=false);
    int  ReadFile(string path, char *pData, int nData, int offset=0);

    int  WriteFile2(string path, char *pData, int nData, int opt=0, int offset=0);   // deprecated
    int  ReadFile2(string path, char *pData, int nData, int offset=0); // deprecated


    // DongWoo dedicated function
    bool check_dongwoo_usb(char* usbPath, bool isDongle = false);
    bool unmount_dongwoo_usb();

}

#endif //FILE_UTIL_H
