#include <iostream>
#include <cstdint>
#include <cmath>
#include <string>
#include <cstring>
#include <cassert>

#define VERSION_DELIMITER '-'
#define VERSION_MAX_CHARS  4
#define VERSION_YEAR_CHARS VERSION_MAX_CHARS
#define VERSION_MONTH_CHARS     2
#define VERSION_DAY_CHARS       2
#define VERSION_OFFSET_CHARS    3


class Version
{
    private:
        uint16_t year;
        uint16_t month;
        uint16_t day;
        uint16_t offset;
    public:
        Version(const std::string&);
        Version(const char*);

        friend bool operator< (const Version& l, const Version& r);
        friend bool operator> (const Version& l, const Version& r);
        friend bool operator==(const Version& l, const Version& r);
        friend bool operator!=(const Version& l, const Version& r);

        Version& operator+=(int);
        Version& operator++();
        Version operator++(int);

        const char* toChar(char*);
        std::string toString();
};


Version::Version(const std::string& str): Version(str.c_str()) {}

#define STATE_YEAR      0 
#define STATE_MONTH     1
#define STATE_DAY       2
#define STATE_OFFSET    3
Version::Version(const char* str)
{
    if(str == nullptr)
    {
        year=0;
        month=0;
        day=0;
        offset=0;
        return;
    }
    year=0;
    month=0;
    day=0;
    offset=0;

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
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        year += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_MONTH:
                {
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        month += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_DAY:
                {
                    for(uint16_t j = 0; j < numBufIt; ++j)
                    {
                        day += numBuf[numBufIt-1-j]*pow(10,j);
                    }
                    break;
                }
                case STATE_OFFSET:
                {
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

const char* Version::toChar(char* retStr)
{
    sprintf(retStr,"%u-%u-%u-%u",year,month,day,offset);
    return retStr;
}
std::string Version::toString()
{
    char retStr[VERSION_YEAR_CHARS+1+VERSION_MONTH_CHARS+1+VERSION_DAY_CHARS+1+VERSION_OFFSET_CHARS];
    return std::string(toChar(retStr));
}

bool operator< (const Version& l, const Version& r)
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
bool operator> (const Version& l, const Version& r)
{
    return r<l;
}
bool operator==(const Version& l, const Version& r)
{
    return !(l<r) && !(l>r) ;
}
bool operator!=(const Version& l, const Version& r)
{
    return !(l==r);
}
Version& Version::operator+=(const int increment)
{
    offset += increment;
    return *this;
}
Version& Version::operator++()
{
    ++offset;
    return *this;
}
Version Version::operator++(int)
{
    Version old = *this;
    operator++();
    return old;
}

int main(void)
{
    const char* a = "2026-11-23-2";
    const char* b = "2026-11-23-001";
    std::string s = "2027";
    std::string sb = "2026-11-23-1";
    
    Version va = a;
    Version vb = b;
    Version vs = s;

    assert(!(va < vb));
    assert(va > vb);
    assert(va < vs);
    assert(vb == Version(sb));
    assert(va != vb);
    ++vb;
    assert(va == vb);
    va++;
    assert(va != vb);
    vb+=1;
    assert(va == vb);
    // get newest
    // delete oldest
    // add
    return 0;
}