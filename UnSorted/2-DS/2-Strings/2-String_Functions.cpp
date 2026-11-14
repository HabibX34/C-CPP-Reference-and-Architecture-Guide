#include <iostream>
#include <cstring>
#include <string.h>
using namespace std;
using str_s = string;
using str_c = char[];

int main(){
    //! String functions 
    //? is a usefull functions 


    str_s one = "ONE";
    str_s two = "TWO";
    str_s three = "THREE";

    //& length
    //? return the length of string
    //| var.length()

    //# Example
    cout << "length" << endl;
    cout << "this is the length of var one: " << one.length() << endl;
    cout << "this is the length of var three: " << three.length() << endl;
    cout << endl;

    //& strlen
    //? return the length of string
    //| var.strlen()
    
    //# Example
    cout << "strlen" << endl;
    cout << "this is the strlen(length) of var one: " << one.length() << endl;
    cout << "this is the strlen(length) of var three: " << three.length() << endl;
    cout << endl;

    //& empty 
    //? return true if the string is empty
    //| var.empty()
    
    //# example
    str_s sst;
    cout << "empty" << endl;
    cout << "ths sst string is empty? " << sst.empty() << endl;
    cout << endl;

    //& swap
    //? it use to swap two strings
    //| swap(var1, var2)

    //# Example
    swap(one,three);
    cout << "swap" << endl;
    cout << "this is var one after the swap: " << one << endl;
    cout << "this is var three after the swap: " << three << endl;
    swap(one,three);
    cout << endl;

    //& size
    //? same as length
    //| var.size()

    //# Examle
    cout << "size" << endl;
    cout << "this is the size of var one: " << one.size() << endl;
    cout << "this is the size of var two: " << two.size() << endl;
    cout << endl;

    //& find
    //? use it to find a specific chars in the string
    //| size_t var = str_var.find(what_find, index_start)
    //* size_t: It is an unsigned integral type

    cout << "find" << endl;
    size_t find_e = three.find("E");
    if(find_e != string::npos){
        cout << "the first E in index: " << find_e << endl;
    }
    //* if the find return is equle to npos means that the string dosen`t have this value

    //* to find the second E use the index_start
    find_e = three.find('E', find_e+1);
    if(find_e != string::npos){
        cout << "the second E in index: " << find_e << endl;
    }
    size_t find_wo = two.find("WO");
    if(find_wo != string::npos){
        cout << "wo is in index: " << find_wo << endl;
    }
    //* Note: A != a, B != a ....
    cout << endl;

    //& resize
    //? use it to 
    /// 1- make a limit for the string and cut the out of the limit
    /// 2- like 1 + fill the '\0'
    /// or you can say to increase or decrease the string size
    //* '\0' mean that you are out of the string 
    //| var.resize(size, c)
    //* if size > string size that means the rest of the size will be '\0' (that if you don`t write any thing in c)

    //# Example for limit
    cout << "resize" << endl;
    str_s text = "HI i`m mr.Person";
    //| var.resize(limit)
    cout << "text before the resize: " << text << endl;
    text.resize(6);
    cout << "text after the resize: " << text << endl;
    cout << endl;

    //# Example for the fill
    str_s text2 = "THIS IS A SPACE";
    //| var.resize(limit, char to fill)
    //* it will fill in '\0'
    cout << "text2 before the fill: " << text2 << endl;
    text2.resize(20, '!');
    cout << "text2 after the fill: " << text2 << endl;
    cout << endl;
    
    //& push back
    //? it use to push a char to string from the end
    //| var.push_back(char)

    //# Example
    cout << "push back" << endl;
    str_s text3 = "HI";
    str_s x = " Someone";
    cout << "text3 before the push: " << text3 << endl;
    for(int i = 0; x[i] != '\0'; i++){
        text3.push_back(x[i]);
    }
    //* '\0' mean that you are out of the string
    cout << "text3 after the push: " << text3 << endl;
    cout << endl;

    //& pop back
    //? it use to delete the last char in the string

    //# Example
    cout << "pop back" << endl;
    str_s text4 = "HI Men s";
    cout << "text4 before the pop back: " << text4 << endl;
    text4.pop_back();
    cout << "text4 after the pop back: " << text4 << endl;
    cout << endl;

    //& clear
    //? it use to delete all the elemnts in the string

    //# Example
    cout << "clear" << endl;
    str_s text5 = "HI Men s";
    cout << "text5 before the clear: " << text5 << endl;
    text5.clear();
    cout << "text5 after the clear: " << text5 << endl;
    cout << endl;

    //& strcmp
    //? like down
    //| int strcmp(str1, str2)

    cout << "strncmp" << endl;
    //# Example > 0
    char str1[7] = "acegi";
    char str2[7] = "acefa";
    cout << "compare between str1 and str2 is: " << strncmp(str1, str2, 5) << endl;
    cout << endl;

    //# Example == 0
    char str3[7] = "ace";
    char str4[7] = "ace";
    cout << "compare between str3 and str4 is: " << strncmp(str3, str4, 3) << endl;
    cout << endl;

    //# Example < 0
    char str5[7] = "acefa";
    char str6[7] = "acefi";
    cout << "compare between str1 and str2 is: " << strncmp(str5, str6, 5) << endl;
    cout << endl;

    //& strncmp
    //? it compares between two strings using bytes (ASCII) - https://www.ascii-code.com/
    //| int strncmp(str1(most be a chars), str2, Maximum number of characters to be compared)
    //* you need to include <cstring> 
    //* return values
    /// return > 0 - if str1 > str2 (the return will be the compares between the first doesn`t match char)
    /// return == 0 - if str1 == str2
    /// return < 0 - if str1 < str2

    cout << "strncmp" << endl;
    //# Example > 0
    cout << "compare between str1 and str2 is: " << strncmp(str1, str2, 5) << endl;
    cout << endl;

    //# Example == 0
    cout << "compare between str3 and str4 is: " << strncmp(str3, str4, 3) << endl;
    cout << endl;

    //# Example < 0
    cout << "compare between str1 and str2 is: " << strncmp(str5, str6, 5) << endl;
    cout << endl;

    //& strcpy
    //? copy a string in an other string it work only with c style
    //| strcpy(to,where)
    //* include <cstring>

    //# Example 
    cout << "strcpy" << endl;
    char SD[] = "this is SD";
    char DS[64] = "this is DS";
    cout << SD << endl;
    cout << strcpy(DS,SD) << endl;
    cout << DS << endl;
    cout << endl;

    //& strncpy
    //? is like strcpy() but it had a limit
    //| strncpy(to,where,limit(the size of the copyed))

    //# Example
    cout << "strncpy" << endl;
    char G[] = "WTF is this (i meant it)";
    char F[11];
    cout << G << endl;
    cout << strncpy(F,G,9) << endl;
    cout << F << endl;
    cout << endl;

    //* both of strncpy, strcpy had a proplem is that when you give in them a string that is larger then the size
    //* they copy it and the size stay the same

    //& strrchr
    //? locates the last occurrence of a character in a string and returns a pointer to it.
    //* returns
    /// pointer to is if it found
    /// nullptr if not
    //| char* strrchr(str(C style), chr)
    //* include <string.h>
    
    //# Example
    cout << "strrchr" << endl;
    char st[] = "the man is good man if he had key";
    char ch = 'a';

    char* ptr = strrchr(st, ch);
    cout << ch << " is in index: " << (ptr-st) << endl;
    //* (strrchr_return - the_string) to get the index
    cout << endl;

    //& strcat
    //? it ues to merge between two strings
    //| strcat(in,with)
    //* include <cstring>

    //# Examle
    cout << "strcat" << endl;
    str_c st1 = "this is how";
    str_c st2 = " you do it";
    strcat(st1, st2);
    cout << st1 << endl;
    cout << endl;

    //& strncat
    //? like strcat() but with limit
    //| strncat(in, with, limit)
    //* include <cstring>

    //# Exmapel
    cout << "strncat" << endl;
    str_c st3 = "the string is";
    str_c st4 = " some thing that is good but is the worst";
    strncat(st3,st4,24);
    cout << st3 << endl;
    cout << endl;

    //& replace
    //? read the name
    //| var.replace(index_from, index_to, str)

    //# Exmapel
    cout << "replace" << endl;
    str_s del = "WTF is this";
    del.replace(0,3,"---");
    cout << del << endl;
    cout << endl;

    //& substr
    //? it used to create a substring from a given string
    //| var.substr(start_index, end_indec)

    //# example
    cout << "substr" << endl;
    str_s ss = "this is the use of the substr";
    str_s dd = ss.substr(0,15);
    cout << dd << endl;
    cout << endl;
    //* if you don`t give it index it will all the string

    //& compare
    //? it use to compare between two strings
    //| str1.compare(str2)

    //# Examle
    cout << "compare" << endl;
    str_s ts1 = "apple";
    str_s ts2 = "apple";

    cout << ts1.compare(ts2) << endl;
    cout << endl;
    //* if thay equle to 0 means that are the same

    //& erase
    //? delete some thing from the string
    //| var.erase(start_index, end_inde)

    //# Example
    cout << "erase" << endl;
    str_s dele = "1234wllcom";
    dele.erase(0,4);
    cout << dele << endl;
    cout << endl;

    //& append
    //? it use ti merge
    //| var.append(text)

    //# Example 
    cout << "append" << endl;
    str_s name = "Person";
    name.append("@gmail.com");
    cout << name << endl;
    cout << endl;

    //& insert
    //? is liek append but with a specific position index
    //| var.insert(index, text)

    //# Example
    cout << "insert" << endl;
    str_s fe = "wellcom \ndo you want to eat";
    fe.insert(8,"Person");
    cout << fe << endl;
    cout << endl;

    //& copy
    //? read the name
    //| var.(where_to_copt, who_many_chars, start_index)

    //# Example
    cout << "copy" << endl;
    str_s ee = "this is a copy of string";
    char eec[30];
    ee.copy(eec,14,0);
    cout << eec << endl;
    cout << endl; 

    //& at
    //? use it to see what is in the index
    //| char var = var.at(index)

    //# Example
    cout << "at" << endl;
    str_s some = "abcdefg";
    cout << "at index 5 char: " << some.at(5) << endl;
    cout << endl;

    //& capacity
    //? This function returns the capacity which is allocated to the string by the compiler
    //| var.capacity()

    //# Example
    cout << "capacity" << endl;
    str_s ffsf = "some thing in the world is bad";
    cout << ffsf.capacity() << endl;
    cout << endl;


    //& shrink to fit
    //? This function decreases the capacity and makes it equal to the minimum
    //| var.shrink_to_fit()

    //# Example
    cout << "shrink_to_fit" << endl;
    str_s b = "i don`t have any words";
    b.shrink_to_fit();
    cout << endl;
    return 0;
    //* i just say f**k the string
}