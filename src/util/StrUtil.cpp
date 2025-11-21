#include "dw_features.h"
#include "StrUtil.h"
#include "TimeUtil.h"
#include "LogUtil.h"

#include <string.h>
#include <stdarg.h>
#include <cmath>
#include <ctime>

static string format_arg_list(const char *fmt, va_list args)
{
    if (!fmt) return "";
    int     result = -1;
    size_t  length = 4096;
    char    *buffer = nullptr;
    while (result == -1)
    {
        if (buffer) delete[] buffer;
        buffer = new char[length + 1];
        memset(buffer, 0, length + 1);
        //result = _vsnprintf_s(buffer, length, _TRUNCATE, fmt, args);
        result = vsnprintf(buffer, length, fmt, args);
        length *= 2;
    }
    std::string s(buffer);
    delete[] buffer;
    return s;
}

string dutil::FormatString(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    std::string s = format_arg_list(fmt, args);
    va_end(args);
    return s;
}

string dutil::ConvEscapeStringQuote(string str)
{
#if (1)
    string  ret;
    for (size_t i = 0; i < str.size(); i++)
    {
        if      (str[i] == '\'') ret.push_back('\\');
        else if (str[i] == '\\') ret.push_back('\\');

        ret.push_back(str[i]);
    }
    return ret;
#else
    char    buf[5000];
    string  ret;
    mysql_escape_string(buf, str.c_str(), (unsigned long)str.size());
    ret = buf;
    return ret;
#endif
}

string dutil::ConvPacketToPrintableString(string packet)
{
    string  ret, tmp;
    size_t  len = packet.size();

    if (len < 6)
    {
        ret = "hex: ";
        ret += ConvHexString(packet);
        return ret;
    }

    tmp = packet.substr(1, len - 5); // 5 = STX(1) + ETX(1) + CHK(2) + CR(1)

    ret = "[STX]";
    ret += tmp;
    ret += "[ETX]";
    tmp = packet.substr(len - 3, 2);
    ret += tmp;
    ret += "[CR]";

    return ret;
}

string dutil::ConvHexString(string str)
{
    string  ret;
    char    szTmp[10];
    for (size_t i = 0; i < str.size(); i++)
    {
        sprintf(szTmp, "%02X ", static_cast<uint8_t>(str.at(i)));
        ret += szTmp;
    }
    ret = ret.substr(0, ret.size() - 1);
    return ret;
}

string dutil::ConvTimeStampString(time_t t)
{
    char       buf[30] = { 0 };
    struct tm  ltime;
    dutil::localtime_r(&t, &ltime);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &ltime);
    return buf;
}

string dutil::ConvNumToString(double val)
{
#if (1)
    string   str, tmp;
    int32_t  nNum, nLen;

    val = (std::round(val * 100)) / 100.0;  // round off 2 decimal places

    if (val >= 1000000000)  // 10 digits
    {
        str = "      0"; // error: number range over
    }
    else if (val >= 100000000) // 9 digits
    {
        nNum = static_cast<int32_t>(val / 1000);
        str = dutil::FormatString("%6dT", nNum);
    }
    else if (val >= 10000000) // 8 digits
    {
        nNum = static_cast<int32_t>(val / 100);
        str = dutil::FormatString("%6dC", nNum);
    }
    else if (val >= 1000000)  // 7 digits
    {
        nNum = static_cast<int32_t>(val);
        str = dutil::FormatString("%7d", nNum);
    }
    else if (val >= 100000)  // 6 digits
    {
        nNum = static_cast<int32_t>(val);
        str = dutil::FormatString("%7d", nNum);
    }
    else if (val >= 10000)   // 5 digits
    {
        str = dutil::FormatString("%.1f", val);
    }
    else if (val >= 1000)    // 4 digits
    {
        str = dutil::FormatString("%.2f", val);
    }
    else if (val >= 100)     // 3 digits
    {
        str = dutil::FormatString(" %.2f", val);
    }
    else if (val >= 10)     // 2 digits
    {
        str = dutil::FormatString("  %.2f", val);
    }
    else if (val >= 1)      // 1 digits
    {
        str = dutil::FormatString("   %.2f", val);
    }
    else if (val >= 0.0)
    {
        str = dutil::FormatString("   %.2f", val);
    }
    else
    {
        str = dutil::FormatString("%.2f", val);
        nLen = static_cast<int32_t>(str.size());
        if (nLen > 7)
        {
            str = "      0"; // error: number range over
        }
        else if (nLen > 6)
        {
            ; // nop
        }
        else if (nLen > 5)
        {
            str = " " + str;
        }
        else if (nLen > 4)
        {
            str = "  " + str;
        }
        else if (nLen > 3)
        {
            str = "   " + str;
        }
        else if (nLen > 2)
        {
            str = "    " + str;
        }
        else if (nLen > 1)
        {
            str = "     " + str;
        }
        else if (nLen > 0)
        {
            str = "      0"; // error: number range over
        }
    }

    return str;

#else
    string   str;
    int32_t  nNum;

    val = (std::round(val * 100)) / 100.0;  // round off 2 decimal places

    if (val >= 1000000000)  // 10 digits
    {
        str = "0000000"; // error: number range over
    }
    else if (val >= 100000000) // 9 digits
    {
        nNum = (int32_t)(val / 1000);
        str = dutil::FormatString("%06dT", nNum);
    }
    else if (val >= 10000000) // 8 digits
    {
        nNum = (int32_t)(val / 100);
        str = dutil::FormatString("%06dC", nNum);
    }
    else if (val >= 1000000)  // 7 digits
    {
        nNum = (int32_t)val;
        str = dutil::FormatString("%07d", nNum);
    }
    else if (val >= 100000)  // 6 digits
    {
        nNum = (int32_t)val;
        str = dutil::FormatString("%07d", nNum);
    }
    else if (val >= 10000)   // 5 digits
    {
        str = dutil::FormatString("%.1f", val);
    }
    else if (val >= 1000)    // 4 digits
    {
        str = dutil::FormatString("%.2f", val);
    }
    else if (val >= 100)     // 3 digits
    {
        str = dutil::FormatString("0%.2f", val);
    }
    else if (val >= 10)     // 2 digits
    {
        str = dutil::FormatString("00%.2f", val);
    }
    else if (val >= 1)      // 1 digits
    {
        str = dutil::FormatString("000%.2f", val);
    }
    else
    {
        str = dutil::FormatString("000%.2f", val);
    }

    return str;
#endif
}

uint32_t dutil::ConvDateString(string datetime, int32_t opt)
{
    int32_t      nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSecond = 0;
    int32_t      nMaxDay;
    std::tm      ltime;
    std::time_t  t;
    int32_t      nRet = 0;

    if (datetime.size() != 12)
    {
        LOG_ERR("datetime string length is invalid (len: %d)", datetime.size());
        return 0;
    }

    if (opt == 0)
    {
        // YYYYMMDDhhmm
        nYear   = std::atoi(datetime.substr( 0, 4).c_str());
        nMonth  = std::atoi(datetime.substr( 4, 2).c_str());
        nDay    = std::atoi(datetime.substr( 6, 2).c_str());
        nHour   = std::atoi(datetime.substr( 8, 2).c_str());
        nMinute = std::atoi(datetime.substr(10, 2).c_str());
    }
    else
    {
        // YYMMDDhhmmss
        nYear   = std::atoi(datetime.substr( 0, 2).c_str());
        nMonth  = std::atoi(datetime.substr( 2, 2).c_str());
        nDay    = std::atoi(datetime.substr( 4, 2).c_str());
        nHour   = std::atoi(datetime.substr( 6, 2).c_str());
        nMinute = std::atoi(datetime.substr( 8, 2).c_str());
        nSecond = std::atoi(datetime.substr(10, 2).c_str());

        nYear += 2000;
    }

    if (nMonth == 2)
    {
        if (!(nYear % 400) || ((nYear % 100) && !(nYear % 4)))
        {
            nMaxDay = 29; // leap year
        }
        else
        {
            nMaxDay = 28;
        }
    }
    else if (nMonth == 4 || nMonth == 6 || nMonth == 9 || nMonth == 11)
    {
        nMaxDay = 30;
    }
    else
    {
        nMaxDay = 31;
    }

    if (nMonth < 0  || nMonth > 11)    { nRet = -1; goto __error__; }
    if (nDay < 1    || nDay > nMaxDay) { nRet = -2; goto __error__; }
    if (nHour < 0   || nHour > 23)     { nRet = -3; goto __error__; }
    if (nMinute < 0 || nMinute > 59)   { nRet = -4; goto __error__; }
    if (nSecond < 0 || nSecond > 59)   { nRet = -5; goto __error__; }

    memset(&ltime, 0x00, sizeof(ltime));
    ltime.tm_year = nYear - 1900;
    ltime.tm_mon  = nMonth - 1;
    ltime.tm_mday = nDay;
    ltime.tm_hour = nHour;
    ltime.tm_min  = nMinute;
    ltime.tm_sec  = nSecond;

    t = std::mktime(&ltime);

#if (0)
    char buf[30] = { 0 };
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &ltime);
    memset(&ltime, 0x00, sizeof(ltime));
    localtime_r(&t, &ltime);
#endif

    return static_cast<uint32_t>(t);

__error__:
    LOG_ERR("datetime string conv error (nRet: %d)", nRet);
    return 0;
}

void dutil::MakeCheckSum(char* data, int32_t len, char& chk1, char& chk2)
{
    int a = 0;
    for (int i = 0; i < len; ++i)
    {
        a = static_cast<char>(a + data[i]);
    }
    chk1 = ((a & 0xF0) >> 4) + 0x30;
    chk2 = (a & 0x0F) + 0x30;
    return;
}

bool dutil::VerifyCheckSum(char* data, int32_t len, char chk1, char chk2)
{
    bool  bRet = false;
    char  c1, c2;

    MakeCheckSum(data, len, c1, c2);
    if ( (c1 == chk1) && (c2 == chk2) )
    {
        bRet = true;
    }
    return bRet;
}
