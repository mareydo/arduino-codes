#include  <Arduino.h>
#include  <cstdint>

class DirName
{
    private:
        uint16_t year;
        uint16_t month;
        uint16_t day;
        uint16_t offset;

        void parse(const char*);
    public:
        DirName();
        DirName(const String&);
        DirName(const char*);


        friend bool operator< (const DirName& l, const DirName& r);
        friend bool operator> (const DirName& l, const DirName& r);
        friend bool operator==(const DirName& l, const DirName& r);
        friend bool operator!=(const DirName& l, const DirName& r);

        DirName& operator+=(int);
        DirName& operator++();
        DirName operator++(int);

        DirName& operator=(const char*);
        DirName& operator=(const String&);
        DirName& operator=(const uint8_t);

        const char* toChar(char*);
        String toString();
        uint8_t toUint();
};