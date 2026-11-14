#include <iostream>
#include <string.h>

//! copy constractor
//? is a constractor that copy class member variables

class String{
private:
    char* m_str;
    int m_size;
public:
    String(const char* string){
        m_size = strlen(string);
        m_str = new char[m_size + 1];
        memcpy(m_str, string, m_size);
        m_str[m_size] = 0;
    }
    //& create copy constractor
    //| classname(const classname name){code to copy member var}

    String(const String& other) :
    m_size(other.m_size)
    {
        memcpy(m_str, other.m_str, m_size + 1);
    }

    ~String(){
        delete[] m_str;
    }

    char& operator[](int index){
        return m_str[index];
    }

    friend std::ostream& operator<<(std::ostream& stream, String& string);
};

std::ostream& operator<<(std::ostream& stream, String& string){
    stream << string.m_str;
    return stream;
}

int main(){
    String str = "This is a String";
    String str2 = str;

    str2[4] = '-';

    std::cout << str << std::endl; 
    std::cout << str2 << std::endl;
}