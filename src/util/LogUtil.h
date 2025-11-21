#ifndef LOG_UTIL_H
#define LOG_UTIL_H

#include "dw_types.h"


#if (1)
    #define DPRINTF(fmt, ...)     fprintf(stdout, fmt, ##__VA_ARGS__)
    #define EPRINTF(fmt, ...)     fprintf(stderr, fmt, ##__VA_ARGS__)
#else
    #define DPRINTF(fmt, ...)
    #define EPRINTF(fmt, ...)
#endif

#if (1)
    #define D1PRINTF(fmt, ...)     fprintf(stdout, fmt, ##__VA_ARGS__)
#else
    #define D1PRINTF(fmt, ...)
#endif

#if (1)
    #define D2PRINTF(fmt, ...)     fprintf(stdout, fmt, ##__VA_ARGS__)
#else
    #define D2PRINTF(fmt, ...)
#endif


#define ENABLE_DW_LOG_OUTPUT_CONSOLE    (0)
#define USE_STD11_MUTEX                 (0)  // need to enable '-std=c++11' compile option

#if (F_RUN_ON_WINDOWS)
    #define DW_LOG_FILE_DIR        "./log/"
#else
    #define DW_LOG_FILE_DIR        "/app/log/"
#endif

#define DW_LOG_FILE_PREFIX         DW_MODEL_PREFIX

#define DW_LOG_FILE_NAME_DEBUG     DW_LOG_FILE_PREFIX  "log.txt"
#define DW_LOG_FILE_NAME_COMM      DW_LOG_FILE_PREFIX  "comm.txt"
#define DW_LOG_FILE_NAME_DBC       DW_LOG_FILE_PREFIX  "dbc.txt"
#define DW_LOG_FILE_NAME_EVENT     DW_LOG_FILE_PREFIX  "event.txt"
#define DW_LOG_FILE_NAME_DATA      DW_LOG_FILE_PREFIX  "data.txt"

#define DW_LOG_FILE_SIZE_MAX       (1024 * 1024 * 50)
#define DW_LOG_FILE_PATH_DEBUG     DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_DEBUG
#define DW_LOG_FILE_PATH_COMM      DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_COMM
#define DW_LOG_FILE_PATH_DBC       DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_DBC
#define DW_LOG_FILE_PATH_EVENT     DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_EVENT
#define DW_LOG_FILE_PATH_DATA      DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_DATA

// not managed log files
#define DW_LOG_FILE_NAME_TREND1    "ref_adc.txt"
#define DW_LOG_FILE_NAME_TREND2    "mea_adc.txt"
#define DW_LOG_FILE_NAME_TREND3    "ref_ir.txt"
#define DW_LOG_FILE_NAME_TREND4    "mea_ir.txt"
#define DW_LOG_FILE_NAME_TREND5    "trend5.txt"

#define DW_LOG_FILE_PATH_TREND1    DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_TREND1
#define DW_LOG_FILE_PATH_TREND2    DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_TREND2
#define DW_LOG_FILE_PATH_TREND3    DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_TREND3
#define DW_LOG_FILE_PATH_TREND4    DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_TREND4
#define DW_LOG_FILE_PATH_TREND5    DW_LOG_FILE_DIR  DW_LOG_FILE_NAME_TREND5

#include <string>

#if (USE_STD11_MUTEX)
#include <mutex>
#else
#include <pthread.h>
#endif

typedef enum
{
    DWLOG_ERR   = 0x0001,
    DWLOG_WARN  = 0x0002,
    DWLOG_NORM  = 0x0004,
    DWLOG_DBG1  = 0x0008,
    DWLOG_DBG2  = 0x0010,
    DWLOG_DBG3  = 0x0011,
    DWLOG_COMM  = 0x0012,
    DWLOG_NET   = 0x0013,
    DWLOG_DBC   = 0x0014,
    DWLOG_EVENT = 0x0018,
    DWLOG_DATA  = 0x0020,
    DWLOG_TREND = 0x0021,
    DWLOG_ALL   = 0x0022,
} E_DWLOG_LEVEL;

#define DW_LOG_FUNC            LogUtil::GetInstance()->WriteLog
#define LOG_ERR(fmt, ...)      DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_ERR,  __FILE__, __FUNCTION__, __LINE__, "[ERROR]", fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_WARN, __FILE__, __FUNCTION__, __LINE__, "[WARN]", fmt, ##__VA_ARGS__)
#define LOG_NORM(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_NORM, __FILE__, __FUNCTION__, __LINE__, "[NORMAL]", fmt, ##__VA_ARGS__)

#define LOG_DBG1(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_DBG1, __FILE__, __FUNCTION__, __LINE__, "[DBG1]", fmt, ##__VA_ARGS__)
#define LOG_DBG2(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_DBG2, __FILE__, __FUNCTION__, __LINE__, "[DBG2]", fmt, ##__VA_ARGS__)
#define LOG_DBG3(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DEBUG,  DWLOG_DBG3, __FILE__, __FUNCTION__, __LINE__, "[DBG3]", fmt, ##__VA_ARGS__)

#define LOG_COMM(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_COMM,   DWLOG_COMM,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_NETW(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_COMM,   DWLOG_NET,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_DBC(fmt, ...)      DW_LOG_FUNC(DW_LOG_FILE_PATH_DBC,    DWLOG_DBC,   __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)

#define LOG_EVENT(fmt, ...)    DW_LOG_FUNC(DW_LOG_FILE_PATH_EVENT,  DWLOG_EVENT,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)

#define LOG_DATA(fmt, ...)     DW_LOG_FUNC(DW_LOG_FILE_PATH_DATA,   DWLOG_DATA,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)


// not managed log files (note: don't make big data file)
#define LOG_TREND1(fmt, ...)   DW_LOG_FUNC(DW_LOG_FILE_PATH_TREND1, DWLOG_TREND,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_TREND2(fmt, ...)   DW_LOG_FUNC(DW_LOG_FILE_PATH_TREND2, DWLOG_TREND,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_TREND3(fmt, ...)   DW_LOG_FUNC(DW_LOG_FILE_PATH_TREND3, DWLOG_TREND,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_TREND4(fmt, ...)   DW_LOG_FUNC(DW_LOG_FILE_PATH_TREND4, DWLOG_TREND,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)
#define LOG_TREND5(fmt, ...)   DW_LOG_FUNC(DW_LOG_FILE_PATH_TREND5, DWLOG_TREND,  __FILE__, __FUNCTION__, __LINE__, NULL, fmt, ##__VA_ARGS__)


using namespace std;

class LogUtil
{
private:
    LogUtil();
    ~LogUtil() {}

public:
    static LogUtil* GetInstance();

    void DumpData(char *pData, int nData, char *szMsg=nullptr, int mode=0);

    void LogEnable(bool bEnable);
    void WriteLog(string logPath, int logLevel, const char *file, const char *func, int line, const char *tag, const char *fmt, ...);
    void BackupLog(string logPath);
    void CopyLogFilesToUsb(string dirPath, string usbPath);
    void RemoveOldLog(string dirPath, int nDay);

    std::string GetTimeStamp(int opt=0);
    bool FindDateTimeString(std::string source_str, int &year, int &month, int &day);

public:
    void SetLogLevel(int level) { m_nloglevel = level; }
    int  GetLogLevel()          { return m_nloglevel;  }

private:
    void LogLock();
    void LogUnlock();

public:
    // DongWoo dedicated function
    void WriteLogToExtMedia(char *sn, char *log_data);

private:
    static LogUtil   *m_pInstance;
    int              m_nloglevel;
    bool             m_bLogEnable;

    #if (USE_STD11_MUTEX)
    std::mutex       m_logMutex;
    #else
    pthread_mutex_t  m_logMutex;
    #endif
};


#endif //LOG_UTIL_H
