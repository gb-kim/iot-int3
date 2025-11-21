#ifndef STR_UTIL_H
#define STR_UTIL_H

#include <string>

using namespace std;

namespace dutil
{

    string FormatString(const char *fmt, ...);

    string   ConvEscapeStringQuote(string str);
    string   ConvPacketToPrintableString(string packet);
    string   ConvHexString(string str);
    string   ConvTimeStampString(time_t t);
    string   ConvNumToString(double val);

    uint32_t ConvDateString(string datetime, int32_t opt=0);

    void     MakeCheckSum(char* data, int32_t len, char& chk1, char& chk2);
    bool     VerifyCheckSum(char* data, int32_t len, char chk1, char chk2);

}

#endif //STR_UTIL_H
