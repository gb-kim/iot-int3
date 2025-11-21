#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <stdarg.h>
#include <time.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h> // for using gettimeofday function
#include "dw_features.h"
#include "dw_types.h"
#include "LogUtil.h"
#include "TimeUtil.h"
#include "FileUtil.h"

LogUtil* LogUtil::m_pInstance = nullptr;

LogUtil::LogUtil()
{
    #if (USE_STD11_MUTEX == 0)
    pthread_mutex_init(&m_logMutex, nullptr);
    #endif
    m_nloglevel  = DWLOG_ALL;
    m_bLogEnable = true;
}

LogUtil* LogUtil::GetInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new LogUtil();
    }
    return m_pInstance;
}

void LogUtil::DumpData(char *pData, int nData, char *szMsg, int mode)
{
    // this function is not verified yet...
    std::string  outString = "";
    char         pszTmp[5];
    if (szMsg != nullptr)
    {
        outString += szMsg;
        outString += "\r\n";
    }

    if ( (pData == nullptr) || (nData <= 0) ) return;

    for (int i = 0; i < nData; i++)
    {
        if ( (i > 0) && (i % 16 == 0) )
        {
            outString += "\r\n";
        }
        sprintf(pszTmp, "%02X", pData[i]);
        outString += outString + " ";
    }

    fprintf(stdout, "%s\r\n", outString.c_str());

    DW_UNUSED(mode);
}

void LogUtil::LogEnable(bool bEnable)
{
    m_bLogEnable = bEnable;
}

void LogUtil::WriteLog(string logPath, int logLevel, const char *file, const char *func, int line, const char *tag, const char *fmt, ...)
{
    if (m_bLogEnable == false) return;

    string strLogPath = logPath;

    std::string timestamp;
    char buffer[4096];
    int  len = 0;

    if (logLevel <= DWLOG_COMM)
    {
        // check log file size and remove it if it's size exceeds the max size limit
        if (dutil::GetFileSize(DW_LOG_FILE_PATH_DEBUG) > DW_LOG_FILE_SIZE_MAX)
        {
            LogLock();
            const char *szOldFilePath = DW_LOG_FILE_PATH_DEBUG ".old";
            unlink(szOldFilePath);
            rename(DW_LOG_FILE_PATH_DEBUG, szOldFilePath);

            timestamp = GetTimeStamp();
            snprintf(buffer, sizeof(buffer), "%s\r\n", timestamp.c_str());

            #if (ENABLE_DW_LOG_OUTPUT_CONSOLE)
            printf("%s", buffer);
            #else
            dutil::WriteFile(DW_LOG_FILE_PATH_DEBUG, buffer, static_cast<int>(strlen(buffer)), 1);
            #endif
            LogUnlock();
        }
        if (dutil::GetFileSize(DW_LOG_FILE_PATH_COMM) > DW_LOG_FILE_SIZE_MAX)
        {
            LogLock();
            const char *szOldFilePath = DW_LOG_FILE_PATH_COMM ".old";
            unlink(szOldFilePath);
            rename(DW_LOG_FILE_PATH_COMM, szOldFilePath);

            timestamp = GetTimeStamp(1);
            snprintf(buffer, sizeof(buffer), "%s\r\n", timestamp.c_str());

            #if (ENABLE_DW_LOG_OUTPUT_CONSOLE)
            printf("%s", buffer);
            #else
            dutil::WriteFile(DW_LOG_FILE_PATH_COMM, buffer, static_cast<int>(strlen(buffer)), 1);
            #endif
            LogUnlock();
        }
        if (dutil::GetFileSize(DW_LOG_FILE_PATH_DBC) > (1024 * 1024 * 3))
        {
            LogLock();
            const char *szOldFilePath = DW_LOG_FILE_PATH_DBC ".old";
            unlink(szOldFilePath);
            rename(DW_LOG_FILE_PATH_DBC, szOldFilePath);

            timestamp = GetTimeStamp(1);
            snprintf(buffer, sizeof(buffer), "%s\r\n", timestamp.c_str());

            #if (ENABLE_DW_LOG_OUTPUT_CONSOLE)
            printf("%s", buffer);
            #else
            dutil::WriteFile(DW_LOG_FILE_PATH_DBC, buffer, static_cast<int>(strlen(buffer)), 1);
            #endif
            LogUnlock();
        }
    }

    if (logLevel == DWLOG_COMM)
    {
        timestamp = GetTimeStamp(1);
    }
    else if (logLevel == DWLOG_DBC)
    {
        timestamp = GetTimeStamp(1);
    }
    else if (logLevel == DWLOG_TREND)
    {
        timestamp = GetTimeStamp(5);
    }
    else if (logLevel == DWLOG_DATA)
    {
        timestamp = GetTimeStamp(4);

        char ch[64] = {0x00, };
        sprintf(ch, "/app/log/iot_data_%s.txt", timestamp.substr(0, 8).c_str());
        strLogPath = ch;
    }
    else if (logLevel == DWLOG_NET)
    {
        timestamp = GetTimeStamp(3);
        char ch[64] = {0x00, };
#ifdef FEATURE_DESKTOP
        sprintf(ch, "./log/vpn_%s.txt", timestamp.c_str());
#else
        sprintf(ch, "/app/log/vpn_%s.txt", timestamp.c_str());
#endif
        strLogPath = ch;
    }

    else
    {
        timestamp = GetTimeStamp();
    }

    if (logLevel == DWLOG_EVENT)
    {
        len = snprintf(buffer, sizeof(buffer), "%s ", timestamp.c_str());
    }
    else if (logLevel == DWLOG_DATA)
    {
        len = snprintf(buffer, sizeof(buffer), "%s,", timestamp.c_str());
    }
    else if (logLevel == DWLOG_TREND)
    {
        len = snprintf(buffer, sizeof(buffer), "%s,", timestamp.c_str());
    }
    else if (logLevel == DWLOG_NET)
    {
        timestamp = GetTimeStamp(6);
        len = snprintf(buffer, sizeof(buffer), "%s", timestamp.c_str());
    }
    else
    {
        #if (0) // disable func log header to make simple log format
        if (tag == nullptr)
            len = snprintf(buffer, sizeof(buffer), "%s %s %s %d ", timestamp.c_str(), file, func, line);
        else
            len = snprintf(buffer, sizeof(buffer), "%s %s %s %d %s ", timestamp.c_str(), file, func, line, tag);
        #else
        if (tag == nullptr)
            len = snprintf(buffer, sizeof(buffer), "%s %s %d ", timestamp.c_str(), file, line);
        else
            len = snprintf(buffer, sizeof(buffer), "%s %s %d %s ", timestamp.c_str(), file, line, tag);
        #endif
    }

    va_list ap;
    va_start(ap, fmt);
    size_t  bufSize = sizeof(buffer) - static_cast<size_t>(len);
    vsnprintf(&buffer[len], bufSize, fmt, ap);
    va_end(ap);

    len = static_cast<int>(strlen(buffer));
    if (len + 3 < static_cast<int>(sizeof(buffer)))
    {
        strcpy(&buffer[len], "\r\n");
    }

    LogLock();

    #if (ENABLE_DW_LOG_OUTPUT_CONSOLE)
    printf("%s", buffer);
    #else
    dutil::WriteFile(strLogPath, buffer, static_cast<int>(strlen(buffer)), 1);
    #endif

    LogUnlock();

    DW_UNUSED(func);
}

void LogUtil::BackupLog(string logPath)
{
    std::size_t  pos = logPath.rfind("/");
    std::string fileName = logPath.substr(pos + 1, logPath.length() - 1);

    pos = fileName.rfind(".");
    std::string name = fileName.substr(0, pos);
    char szTimeStamp[30];
    time_t     now;
    struct tm  ltime;
    time(&now);
    now = now - (3600 * 24) + 600;

    dutil::localtime_r(&now, &ltime);

    sprintf(szTimeStamp, "%02d_%02d_%02d", ltime.tm_year + 1900, ltime.tm_mon + 1, ltime.tm_mday);
    fileName = name + "_" + szTimeStamp + ".txt";

    std::string newFilePath = DW_LOG_FILE_DIR + fileName;

    //DPRINTF("newFilePath: %s \r\n", newFilePath.c_str());

    if (dutil::IsFileExist(logPath))
    {
        if (dutil::IsFileExist(newFilePath) == false)
        {
            LogLock();
            if (rename(logPath.c_str(), newFilePath.c_str()) == -1)
            {
                EPRINTF("ERROR: rename function failed (logPath: %s)\r\n", logPath.c_str());
            }
            LogUnlock();
        }
    }
}

void LogUtil::CopyLogFilesToUsb(string dirPath, string usbPath)
{
#if (F_RUN_ON_WINDOWS)
    DW_UNUSED(dirPath);
    DW_UNUSED(usbPath);
#else
    DIR           *dptr = nullptr;
    struct dirent *dent = nullptr;
    struct stat   st;
    std::string   srcPath, destPath;

    dptr = opendir(dirPath.c_str());
    if(dptr == nullptr)
    {
//        DPRINTF("dptr is nullptr (%s)\r\n", dirPath.c_str());
        LogLock();
        unlink(dirPath.c_str()); // remove if it's not a driectory
        LogUnlock();
        return;
    }

    while((dent = readdir(dptr)) != nullptr)
    {
        if(strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
        {
            continue;
        }

        srcPath = dirPath;
        if (srcPath[srcPath.length() - 1] != '/')
        {
            srcPath += "/";
        }
        srcPath += dent->d_name;

        destPath = usbPath;
        if (destPath[destPath.length() - 1] != '/')
        {
            destPath += "/";
        }
        destPath += dent->d_name;

        if(lstat(srcPath.c_str(), &st) == -1)
        {
            continue;
        }
        if(S_ISDIR(st.st_mode))
        {
            continue;
        }

        //LogLock();
        dutil::CopyFile(srcPath, destPath);
        DPRINTF("srcPath : %s\r\n", srcPath.c_str());
        DPRINTF("destPath: %s\r\n", destPath.c_str());
        //LogUnlock();
    }
    closedir(dptr);
#endif
}

void LogUtil::RemoveOldLog(string dirPath, int nDay)
{
#if (F_RUN_ON_WINDOWS)
    DW_UNUSED(dirPath);
    DW_UNUSED(nDay);
#else
    DIR           *dptr = nullptr;
    struct dirent *dent = nullptr;
    struct stat   st;
    std::string   filePath;

    dptr = opendir(dirPath.c_str());
    if(dptr == nullptr)
    {
//        DPRINTF("dptr is nullptr (%s)\r\n", dirPath.c_str());
        LogLock();
        unlink(dirPath.c_str()); // remove if it's not a driectory
        LogUnlock();
        return;
    }

    while((dent = readdir(dptr)) != nullptr)
    {
        if(strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
        {
            continue;
        }

        filePath = dirPath;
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
            continue;
        }

        int year, month, day;
        if (FindDateTimeString(filePath, year, month, day))
        {
            time_t     now, file_time;
            struct tm  ltime;
            time(&now);

            localtime_r(&now, &ltime);

            ltime.tm_year = year - 1900;
            ltime.tm_mon  = month - 1;
            ltime.tm_mday = day;
            ltime.tm_hour = 0;
            ltime.tm_min  = 0;
            ltime.tm_sec  = 0;
            file_time = mktime(&ltime);
            int elapsed_day = (now - file_time) / 86400; // 3600 * 24 = 86400
            if ( elapsed_day > nDay)
            {
                LogLock();
                unlink(filePath.c_str());
                LogUnlock();
            }
            //DPRINTF("year: %d, month: %d, day: %d \r\n", year, month, day);
            //DPRINTF("now: %d, file_time: %d, elapsed_sec: %d \r\n", (int)now, (int)file_time, (int)(now - file_time));
        }
    }
    closedir(dptr);
#endif
}

bool LogUtil::FindDateTimeString(std::string source_str, int &year, int &month, int &day)
{
    bool bFound = false;
    std::string::size_type pos1, pos2;
    pos1 = source_str.find(DW_LOG_FILE_PREFIX "event_", 0);
    if (pos1 != std::string::npos)
    {
        pos1 += strlen(DW_LOG_FILE_PREFIX "event_");
        bFound = true;
    }
    else
    {
        pos1 = source_str.find(DW_LOG_FILE_PREFIX "data_", 0);
        if (pos1 != std::string::npos)
        {
            pos1 += strlen(DW_LOG_FILE_PREFIX "data_");
            bFound = true;
        }
    }

    if (bFound)
    {
        pos2 = source_str.find(".txt", 0);
        if (pos1 < pos2)
        {
            std::string  time_string(source_str.substr(pos1, (pos2-pos1)));
            //DPRINTF("time_string: %s\r\n", time_string.c_str());
            if (time_string.length() == 10)
            {
                std::string  strYear(time_string.substr(0, 4));
                std::string  strMonth(time_string.substr(5, 2));
                std::string  strDay(time_string.substr(8, 2));
                for (uint32_t i = 0; i < strYear.size(); i++)
                {
                    if (isdigit(strYear[i]) == 0)
                    {
                        return false;
                    }
                }
                for (uint32_t i = 0; i < strMonth.size(); i++)
                {
                    if (isdigit(strMonth[i]) == 0)
                    {
                        return false;
                    }
                }
                for (uint32_t i = 0; i < strDay.size(); i++)
                {
                    if (isdigit(strDay[i]) == 0)
                    {
                        return false;
                    }
                }
                year  = atoi(strYear.c_str());
                month = atoi(strMonth.c_str());
                day   = atoi(strDay.c_str());
                return true;
            }
        }
    }
    return false;
}

std::string LogUtil::GetTimeStamp(int opt)
{
    char            timestamp[30];
    struct timeval  tv;
    time_t          now;
    struct tm       ltime;

    gettimeofday(&tv, nullptr);

    now = tv.tv_sec;
    dutil::localtime_r(&now, &ltime);

    switch(opt)
    {
    case 0:
        sprintf(timestamp, "[%02d-%02d %02d:%02d:%02d]", ltime.tm_mon + 1, ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec);
        break;
    case 1:
        sprintf(timestamp, "[%02d-%02d %02d:%02d:%02d.%03d]", ltime.tm_mon + 1, ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec, static_cast<int>(tv.tv_usec * 1e-3));
        break;
    case 2:
        //sprintf(timestamp, "[%02d %02d:%02d:%02d.%06ld]", ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec, tv.tv_usec);
        sprintf(timestamp, "%02d %02d:%02d:%02d.%06ld", ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec, tv.tv_usec);
        break;
    case 3:
        sprintf(timestamp, "%02d_%02d_%02d", ltime.tm_year + 1900, ltime.tm_mon + 1, ltime.tm_mday);
        break;
    case 4:
        sprintf(timestamp, "%02d%02d%02d-%02d%02d%02d", ltime.tm_year + 1900, ltime.tm_mon + 1, ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec);
        break;
    case 5:
        sprintf(timestamp, "%02d-%02d:%02d:%02d", ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec);
        break;
    case 6:
//        sprintf(timestamp, "%02d:%02d:%02d.%03ld", ltime.tm_hour, ltime.tm_min, ltime.tm_sec, (tv.tv_usec/1000));
        sprintf(timestamp, "%02d%02d%02d/%02d:%02d:%02d.%03ld", ltime.tm_year + 1900, ltime.tm_mon + 1, ltime.tm_mday, ltime.tm_hour, ltime.tm_min, ltime.tm_sec, (tv.tv_usec/1000));
        break;
    default:
        sprintf(timestamp, "[%02d:%02d:%02d]", ltime.tm_hour, ltime.tm_min, ltime.tm_sec);
        break;
    }
    return timestamp;
}

void LogUtil::LogLock()
{
    #if (USE_STD11_MUTEX)
    m_logMutex.lock();
    #else
    pthread_mutex_lock(&m_logMutex);
    #endif
}

void LogUtil::LogUnlock()
{
    #if (USE_STD11_MUTEX)
    m_logMutex.unlock();
    #else
    pthread_mutex_unlock(&m_logMutex);
    #endif
}

void LogUtil::WriteLogToExtMedia(char *sn, char *log_data)
{
    char usb_root[128], file_path[256];
    char log_header[128];
    std::string  timeStamp;

    if (dutil::check_dongwoo_usb(usb_root))
    {
        timeStamp = GetTimeStamp(3);
        sprintf(file_path, "%s/%s_%s_data.txt", usb_root, sn, timeStamp.c_str());

        if (access(file_path, F_OK) != 0)
        {
            sprintf(log_header, "t_stamp, dust, sl_raw, sl_cal, sl_thr, tec1, tec2, hc1, hc2, hco, d_press, aout, pcb_temp, sb_temp\r\n");

            LogLock();
            dutil::WriteFile(file_path, log_header,
                             static_cast<int>(strlen(log_header)), 1);
            LogUnlock();
        }

        LogLock();
        dutil::WriteFile(file_path, log_data,
                         static_cast<int>(strlen(log_data)), 1);
        LogUnlock();
    }
}

