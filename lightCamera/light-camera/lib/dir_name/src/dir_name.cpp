#include "debug/debugPrint.h"
#include "dir_name/dir_name.hpp"

#define VERSION_DELIMITER '-'
#define VERSION_MAX_CHARS  4
#define VERSION_YEAR_CHARS VERSION_MAX_CHARS
#define VERSION_MONTH_CHARS     2
#define VERSION_DAY_CHARS       2
#define VERSION_OFFSET_CHARS    3

#define STATE_YEAR      0
#define STATE_MONTH     1
#define STATE_DAY       2
#define STATE_OFFSET    3

void DirName::parse(const char* str)
{
    int8_t state = STATE_YEAR;

    uint8_t numBuf[VERSION_MAX_CHARS];
    uint8_t numBufIt = 0;

    for(uint16_t i = 0; i <= strlen(str); ++i)
    {
        if(i == strlen(str) || str[i] == VERSION_DELIMITER)
        {
            switch(state)
            {
                case STATE_YEAR:
                {
                    year = 0;
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        year += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_MONTH:
                {
                    month = 0;
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        month += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_DAY:
                {
                    day = 0;
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        day += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_OFFSET:
                {
                    offset = 0;
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        offset += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
            }
            memset(numBuf, 0, VERSION_MAX_CHARS);
            numBufIt = 0;
            ++state;
            continue;
        }
        // skip non numbers
        if(str[i] < '0' || str[i] > '9')
        {
            continue;
        }
        // prevent overflow
        if(numBufIt == VERSION_MAX_CHARS)
        {
            continue;
        }
        numBuf[numBufIt] = str[i] - '0';
        ++numBufIt;
    }
}

DirName::DirName()
    : year(0)
    , month(0)
    , day(0)
    , offset(0)
    {}

DirName::DirName(const char* str)
{
    if(str == nullptr)
    {
        year=0;
        month=0;
        day=0;
        offset=0;
        return;
    }
    parse(str);
}
DirName::DirName(const String& str): DirName(str.c_str()) {}

const char* DirName::toChar(char* retStr)
{
    sprintf(retStr,"%u-%u-%u-%u",year,month,day,offset);
    return retStr;
}
String DirName::toString()
{
    char retStr[VERSION_YEAR_CHARS+1+VERSION_MONTH_CHARS+1+VERSION_DAY_CHARS+1+VERSION_OFFSET_CHARS];
    return String(toChar(retStr));
}

uint8_t DirName::toUint()
{
    return offset;
}

bool operator< (const DirName& l, const DirName& r)
{
    return (r.year > l.year) ? true :
            (r.year < l.year) ? false :
             (r.month > l.month) ? true :
              (r.month < l.month) ? false :
               (r.day > l.day) ? true :
                (r.day < l.day) ? false :
                 (r.offset > l.offset) ? true :
                  (r.offset < l.offset) ? false :
                   false;
}
bool operator> (const DirName& l, const DirName& r)
{
    return r<l;
}
bool operator==(const DirName& l, const DirName& r)
{
    return !(l<r) && !(l>r) ;
}
bool operator!=(const DirName& l, const DirName& r)
{
    return !(l==r);
}
DirName& DirName::operator+=(const int increment)
{
    offset += increment;
    return *this;
}
DirName& DirName::operator++()
{
    ++offset;
    return *this;
}
DirName DirName::operator++(int)
{
    DirName old = *this;
    operator++();
    return old;
}


DirName& DirName::operator=(const char* str)
{
    parse(str);
    return *this;
}
DirName& DirName::operator=(const String& str)
{
    parse(str.c_str());
    return *this;
}
DirName& DirName::operator=(const uint8_t extOffset)
{
    parse("");
    // TODO uint16 to uint8
    offset = extOffset;
    return *this;
}