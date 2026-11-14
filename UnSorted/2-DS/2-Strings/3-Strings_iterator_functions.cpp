#include <iostream>
using namespace std;


int main(){
    //* i will back after days (i back but after a month)

    const char* name1 = u8"Person"; /// 1 byte

    const wchar_t* name2 = L"person"; /// 2 byte

    const char16_t* name3 = u"Person"; /// 2 byte

    const char32_t* name4 = U"Person"; /// 4 bytes

    std::string name5 = u8"Person"; /// string of char

    std::wstring name6 = L"Person"; /// string of wchar_t

    std::u16string name7 = u"Person"; /// string of char16_t

    std::u32string name8 = U"Person"; /// string of char32_t

    const char* lines = R"(line1
    line2
    line3
    line4)";

    return 0;
}
