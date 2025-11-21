#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>

#include "dw_features.h"
#include "dw_types.h"
#include "FileUtil.h"
#include "TimeUtil.h"
#include "crc32.h"

#if (F_RUN_ON_WINDOWS)
#include <string>
#include <QFile>
#include <QDir>
#include <QStorageInfo>
using namespace std;
#else
#include <sys/statvfs.h>
#include <sys/mount.h>
#endif


bool dutil::IsDirExist(string path)
{
    struct stat st;
    if (stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool dutil::CreateDir(string path)
{
#if (F_RUN_ON_WINDOWS)
    QString  strPath = QString::fromUtf8(path.c_str());
    QDir  dir(strPath);
    if (!dir.exists())
    {
        dir.mkpath(strPath);
    }
    return true;
#else
    // path parameter should be absolute path
    if (path[0] != '/')
    {
        fprintf(stderr, "wrong dir path: %s \r\n", path.c_str());
        return false;
    }

    const char *sep = "/";
    std::string  dir_path, sub_str;
    std::string::size_type  prev_pos = 0, pos = 1;
    while((pos = path.find(sep, pos)) != std::string::npos)
    {
        std::string  sub_str(path.substr(prev_pos, pos-prev_pos));
        dir_path += sub_str + "/";
        pos++;
        prev_pos = pos;

        if (IsDirExist(dir_path) == false)
        {
            //printf("dir_path: %s \r\n", dir_path.c_str());
            if (mkdir(dir_path.c_str(), 0755) != 0)
            {
                fprintf(stderr, "can't make dir: %s \r\n", dir_path.c_str());
                return false;
            }
        }
    }
    dir_path += path.substr(prev_pos, pos-prev_pos); // last word

    if (IsDirExist(dir_path) == false)
    {
        if (mkdir(dir_path.c_str(), 0777) != 0)
        {
            fprintf(stderr, "can't make dir: %s \r\n", dir_path.c_str());
            return false;
        }
    }
    return true;
#endif
}

bool dutil::DeleteDir(string path)
{
#if (F_RUN_ON_WINDOWS)
    QString  strPath = QString::fromUtf8(path.c_str());
    QDir  dir(strPath);
    dir.removeRecursively();
    return true;
#else
    // path parameter should be absolute path
    if (path[0] != '/')
    {
        fprintf(stderr, "wrong dir path: %s \r\n", path.c_str());
        return false;
    }

    DIR           *dptr = nullptr;
    struct dirent *dent = nullptr;
    struct stat   st;
    std::string   filePath;

    if(lstat(path.c_str(), &st) == -1)
    {
        return false;
    }
    if(S_ISDIR(st.st_mode) == false)
    {
        return false;
    }

    dptr = opendir(path.c_str());
    if(dptr == nullptr)
    {
        return false;
    }

    while((dent = readdir(dptr)) != nullptr)
    {
        if(strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
        {
            continue;
        }

        filePath = path;
        if (filePath[filePath.length() - 1] != '/')
        {
            filePath += "/";
        }
        filePath += dent->d_name;

        if(lstat(filePath.c_str(), &st) == -1)
        {
            continue;
        }
        if(S_ISDIR(st.st_mode))
        {
            // recursively remove a nested directory
            DeleteDir(filePath);
            continue;
        }

        // remove a file object
        if (unlink(filePath.c_str()) != 0)
        {
            fprintf(stderr, "error: can't remove the file(%s)\r\n", dent->d_name);
        }
    }

    closedir(dptr);

    // remove directory
    if (rmdir(path.c_str()) != 0)
    {
        fprintf(stderr, "error: can't remove the directory(%s)\r\n", path.c_str());
        return false;
    }
    return true;
#endif
}

bool dutil::GetDiskFreeSpace(string path, int64_t &avail, double &avail_percent)
{
#if (F_RUN_ON_WINDOWS)
    QString  strPath = QString::fromUtf8(path.c_str());
    QStorageInfo  storage(strPath);
    avail = storage.bytesAvailable();
    avail_percent = (static_cast<double>(avail) / storage.bytesTotal()) * 100;
    return true;
#else
    // this function return the available disk size and available percent
    // about mounted file system and input path param is any file or
    // directory path within the mounted file system.

    // [Note] Don't use avail output value because jffs2 file system can't
    // calculate exact disk space
    struct statvfs  buf;
    int             rc;
    rc = statvfs(path.c_str(), &buf);
    if (rc != 0)
    {
        fprintf(stderr, "statvfs function failed (rc: %d, path: %s)\r\n", rc, path.c_str());
        return false;
    }

    int64_t  total, used;
    total = buf.f_frsize * buf.f_blocks;
    avail = buf.f_frsize * buf.f_bavail;
    used  = total - avail;

    avail_percent = ((double)total - used) / total;
    avail_percent *= 100;

    #if (0)
    fprintf(stdout, "f_bsize  : %lu \r\n", buf.f_bsize);    // file system block size
    fprintf(stdout, "f_frsize : %lu \r\n", buf.f_frsize);   // fragment size
    fprintf(stdout, "f_blocks : %lu \r\n", buf.f_blocks);   // size of fs in f_frsize units
    fprintf(stdout, "f_bfree  : %lu \r\n", buf.f_bfree);    // free blocks
    fprintf(stdout, "f_bavail : %lu \r\n", buf.f_bavail);   // free blocks for unprivileged users
    fprintf(stdout, "f_files  : %lu \r\n", buf.f_files);    // inodes
    fprintf(stdout, "f_ffree  : %lu \r\n", buf.f_ffree);    // free inodes
    fprintf(stdout, "f_favail : %lu \r\n", buf.f_favail);   // free inodes for unprivileged users
    fprintf(stdout, "f_fsid   : %lu \r\n", buf.f_fsid);     // file system ID
    fprintf(stdout, "f_flag   : %lu \r\n", buf.f_flag);     // mount flags
    fprintf(stdout, "f_namemax: %lu \r\n", buf.f_namemax);  // maximum filename length
    #endif

    return true;
#endif
}

bool dutil::IsFileExist(string path)
{
    FILE *fp = nullptr;
    fp = fopen(path.c_str(), "rb");

    if (fp == nullptr)
    {
        return false;
    }
    fclose(fp);
    return true;
}

int dutil::GetFileSize(string path)
{
    int rc = 0;
    int fd = -1;
    fd = open(path.c_str(), O_RDONLY);

    if (fd < 0)
    {
        rc = -1;
    }
    else
    {
        rc = lseek(fd, 0, SEEK_END);
        close(fd);
    }
    return rc;
}

int dutil::CopyFile(string srcPath, string destPath, CopyFileCB cb)
{
    const int  BUFF_SIZE = 1024 * 1024 * 2;
    int     srcFileSize = 0;
    int     fd_src = -1, fd_dest = -1;
    char    *pBuf = nullptr;
    string  tmpFilePath;
    bool    bRestoreDestFile = false;
    int     rc = 0;

    char    *ptr;
    int     nRemain_R, nRemain_W;
    int     nRead, nWritten, nLen;

    if (srcPath == destPath)
    {
        rc = -1;
        goto file_copy_error;
    }

    if ( access(destPath.c_str(), F_OK) == 0 )
    {
        tmpFilePath = destPath + ".dest_org.tmp";
        if ( access(tmpFilePath.c_str(), F_OK) == 0 )
        {
            unlink(tmpFilePath.c_str());
        }
        rename(destPath.c_str(), tmpFilePath.c_str()); // backup dest file to restore when error happen
        bRestoreDestFile = true;
    }

    srcFileSize = GetFileSize(srcPath.c_str());
    if (srcFileSize < 0)
    {
        rc = -2;
        goto file_copy_error;
    }

    fd_src  = open(srcPath.c_str(), O_RDONLY);
    fd_dest = open(destPath.c_str(), O_CREAT | O_WRONLY | O_EXCL, 0666);

    if (fd_src < 0)
    {
        rc = -3;
        goto file_copy_error;
    }
    if (fd_dest < 0)
    {
        rc = -4;
        goto file_copy_error;
    }

    pBuf = static_cast<char*>(malloc(BUFF_SIZE));
    if (pBuf == nullptr)
    {
        rc = -5;
        goto file_copy_error;
    }

    if (srcFileSize == 0)
    {
        goto file_copy_ok;
    }

    nRemain_R = srcFileSize;
    while (nRemain_R > 0)
    {

        nLen = nRemain_R / BUFF_SIZE;
        if (nLen > 0) nLen = BUFF_SIZE;
        else          nLen = nRemain_R % BUFF_SIZE;

        nRead = read(fd_src, pBuf, static_cast<unsigned int>(nLen));
        if (nRead <= 0)
        {
            rc = -11;
            goto file_copy_error;
        }

        nRemain_W = nRead;
        ptr = pBuf;
        while (nRemain_W > 0)
        {
            nWritten = write(fd_dest, ptr, static_cast<unsigned int>(nRemain_W));
            if (nWritten <= 0)
            {
                rc = -12;
                goto file_copy_error;
            }
            ptr += nWritten;
            nRemain_W -= nWritten;
        }
        nRemain_R -= nRead;

        if (cb != nullptr)
        {
            double percent = 100 - ((nRemain_R / static_cast<double>(srcFileSize)) * 100.0);
            cb(static_cast<int>(percent));
        }
    }

#if (!F_RUN_ON_WINDOWS)
    fsync(fd_dest);
#endif

file_copy_ok:
    if (pBuf != nullptr) free(pBuf);
    if (fd_src > 0)  close(fd_src);
    if (fd_dest > 0) close(fd_dest);
    if (access(tmpFilePath.c_str(), F_OK) == 0) unlink(tmpFilePath.c_str());
    return rc;

file_copy_error:
    fprintf(stderr, "file copy error (rc:%d, src:%s, dest:%s) \r\n", rc, srcPath.c_str(), destPath.c_str());
    if (pBuf != nullptr) free(pBuf);
    if (fd_src > 0)  close(fd_src);
    if (fd_dest > 0) close(fd_dest);

    if (bRestoreDestFile)
    {
        rename(tmpFilePath.c_str(), destPath.c_str());
        if (access(tmpFilePath.c_str(), F_OK) == 0) unlink(tmpFilePath.c_str());
    }
    return rc;
}

int dutil::WriteFile(string path, char *pData, int nData, int opt, int offset, bool bFsync)
{
#if (F_RUN_ON_WINDOWS)
    return WriteFile2(path, pData, nData, opt, offset);
    DW_UNUSED(bFsync);
#else
    int rc = 0, len = 0;
    int fd = -1;

    if (opt == 0)
    {
        if ( access(path.c_str(), F_OK) == 0 )
        {
            fd = open(path.c_str(), O_TRUNC | O_WRONLY | O_SYNC, 0666);
        }
        else
        {
            fd = open(path.c_str(), O_CREAT | O_WRONLY | O_SYNC, 0666);
        }
    }
    else if (opt == 1)
    {
        if ( access(path.c_str(), F_OK) == 0 )
        {
            fd = open(path.c_str(), O_APPEND | O_WRONLY | O_SYNC, 0666);
        }
        else
        {
            fd = open(path.c_str(), O_CREAT | O_WRONLY | O_SYNC, 0666);
        }
    }
    else
    {
        fd = open(path.c_str(), O_RDWR | O_SYNC, 0666);
    }

    if (fd < 0)
    {
        rc = -1;
        goto __error__;
    }
    else
    {
        if (offset > 0)
        {
            len = lseek(fd, 0, SEEK_END);
            if (len < offset)
            {
                fprintf(stderr, "file seek end error (offset: %d, file len: %d)\r\n", offset, len);
                rc = -2;
                goto __error__;
            }

            len = lseek(fd, offset, SEEK_SET);
            if (offset != len)
            {
                fprintf(stderr, "file seek set error (offset: %d, file pos: %d)\r\n", offset, len);
                rc = -3;
                goto __error__;
            }
        }

        const int  WRITE_BLOCK_SIZE = 1024 * 1024 * 2;

        int nRemain = nData;
        int nWritten, nLen;
        char *ptr = pData;

        while(nRemain > 0)
        {
            nLen = nRemain / WRITE_BLOCK_SIZE;
            if (nLen > 0) nLen = WRITE_BLOCK_SIZE;
            else          nLen = nRemain % WRITE_BLOCK_SIZE;

            nWritten = write(fd, ptr, nLen);
            if (nWritten <= 0)
            {
                rc = -4;
                goto __error__;
            }
            ptr += nWritten;
            nRemain -= nWritten;
        }

        if (bFsync == true)
        {
            fsync(fd); // fsync casue the performance drop (and file sync will be performed by O_SYNC flag)
        }
        close(fd);
    }

    return 0;

__error__:
    if (rc != 0)
    {
        fprintf(stderr, "WriteFile error (rc: %d, opt: %d, bFsync: %d, path: %s)\r\n", rc, opt, bFsync, path.c_str());
        sleep(1); // debugging
    }
    if (fd < 0)
    {
        close(fd);
    }
    return rc;
#endif
}

int dutil::ReadFile(string path, char *pData, int nData, int offset)
{
#if (F_RUN_ON_WINDOWS)
    return ReadFile2(path, pData, nData, offset);
#else
    int rc = 0;
    int fd = -1;
    fd = open(path.c_str(), O_RDONLY);

    if (fd < 0)
    {
        rc = -1;
    }
    else
    {
        if (offset > 0)
        {
            int nPos = lseek(fd, offset, SEEK_SET);
            if ( nPos != offset )
            {
                rc = -2;
            }
        }
    }

    if (rc == 0)
    {
        const int  READ_BLOCK_SIZE = 1024 * 1024 * 2;

        int nRemain = nData;
        int nRead, nLen;
        char *ptr = pData;

        while(nRemain > 0)
        {
            nLen = nRemain / READ_BLOCK_SIZE;
            if (nLen > 0) nLen = READ_BLOCK_SIZE;
            else          nLen = nRemain % READ_BLOCK_SIZE;

            nRead = read(fd, ptr, static_cast<unsigned int>(nLen));
            if (nRead <= 0)
            {
                rc = -2;
                break;
            }
            ptr += nRead;
            nRemain -= nRead;
        }
        close(fd);
    }

    return rc;
#endif
}

int dutil::WriteFile2(string path, char *pData, int nData, int opt, int offset)
{
    // [note]
    // r  : Open for reading only
    // w  : Create for writing. If a file by that name already exists, it will be overwritten.
    // a  : Append; open for writing at end-of-file or create for writing if the file does not exist.
    // r+ : Open an existing file for update (reading and writing)
    // w+ : Create a new file for update (reading and writing).
    //      If a file by that name already exists, it will be overwritten.
    // a+ : Open for append; open (or create if the file does not exist) for update at the end of the file.

    int     rc = 0;
    size_t  len = 0;
    FILE    *fp = nullptr;

    if (opt == 0)
    {
        fp = fopen(path.c_str(), "wb");
    }
    else if (opt == 1)
    {
        fp = fopen(path.c_str(), "ab+");
    }
    else
    {
        fp = fopen(path.c_str(), "rb+");
    }

    if (fp == nullptr)
    {
        rc = -1;
        goto __error__;
    }
    else
    {
        if (offset > 0)
        {
            rc = fseek(fp, offset, SEEK_SET);
            len = static_cast<size_t>(ftell(fp));
            if (len != static_cast<size_t>(offset))
            {
                rc = -2;
                goto __error__;
            }
        }

        len = fwrite(pData, sizeof(char), static_cast<size_t>(nData), fp);
        if (len != static_cast<size_t>(nData))
        {
            fprintf(stderr, "fwrite func error (len: %d, nData: %d)",
                    static_cast<int>(len), nData);
            // [todo] add more error correction code if needed
            // ...

            rc = -3;
            goto __error__;
        }

        #if (0)
        int fd;
        fd = open(path.c_str(), O_WRONLY | O_SYNC, 0666);
        fsync(fd);
        #endif

        fclose(fp);
        //sync();
    }

    return 0;

__error__:
    if (fp != nullptr) fclose(fp);

    return rc;
}

int dutil::ReadFile2(string path, char *pData, int nData, int offset)
{
    int     rc = 0;
    size_t  len = 0;
    FILE    *fp = nullptr;
    fp = fopen(path.c_str(), "rb");

    if (fp == nullptr)
    {
        rc = -1;
    }
    else
    {
        if (offset > 0)
        {
            fseek(fp, offset, SEEK_SET);
            if (ftell(fp) != offset)
            {
                rc = -2;
            }
        }
    }

    if (rc == 0)
    {
        len = fread(pData, sizeof(char), static_cast<size_t>(nData), fp);
        if (len != static_cast<size_t>(nData))
        {
            rc = -3;
            fprintf(stderr, "fread func error (len: %d, nData: %d)",
                    static_cast<int>(len), nData);
            // [todo] add more error correction code if needed
            // ...
        }

        fclose(fp);
    }

    return rc;
}

bool dutil::check_dongwoo_usb(char* usbPath, bool isDongle)
{
#if (F_RUN_ON_WINDOWS)
//    DW_UNUSED(isDongle);
//    DW_UNUSED(usbPath);
//    return false;
    sprintf(usbPath, "%s", "/app/log/");
    return true;
#else
    DIR            *dptr = nullptr;
    struct dirent  *dent = nullptr;
    char path[300];

    dptr = opendir(FW_RELEASE_ROOT_DIRECTORY);
    if (dptr == nullptr)
    {
        return false;
    }

    while((dent = readdir(dptr)) != nullptr)
    {
        if(strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
        {
            continue;
        }

//        sprintf(usbPath, FW_RELEASE_ROOT_DIRECTORY "/%s", dent->d_name);
//        closedir(dptr);
//        return true;

        if(isDongle)
        {
            sprintf(path, FW_RELEASE_ROOT_DIRECTORY "/%s/DXG-XGATE.MONITOR.KEY", dent->d_name);
            if (access(path, F_OK) == 0)
            {
                sprintf(usbPath, FW_RELEASE_ROOT_DIRECTORY "/%s", dent->d_name);
                closedir(dptr);
                return true;
            }
        }
        else
        {
            sprintf(path, FW_RELEASE_ROOT_DIRECTORY "/%s/dongwoo", dent->d_name);
            if (access(path, F_OK) == 0)
            {
                sprintf(usbPath, FW_RELEASE_ROOT_DIRECTORY "/%s", dent->d_name);
                closedir(dptr);
                return true;
            }
        }

        memset(path, 0x00, sizeof(path));

    }
    closedir(dptr);
    return false;
#endif
}

bool dutil::unmount_dongwoo_usb()
{
#if (F_RUN_ON_WINDOWS)
    return true;
#else
    char usb_root[128];
    if (dutil::check_dongwoo_usb(usb_root))
    {
        if (!umount(usb_root))
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return true;
#endif
}
