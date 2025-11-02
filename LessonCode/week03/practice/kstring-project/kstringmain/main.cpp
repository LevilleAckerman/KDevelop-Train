#include <iostream>
#include "kstring.h"

int main() {
    std::cout << "=== KString Library Test ===" << std::endl;

    // ²âÊÔÄ¬ÈÏ¹¹Ôìº¯Êý
    KString str1;
    std::cout << "Default constructor: '" << str1 << "'" << std::endl;

    // ²âÊÔC×Ö·û´®¹¹Ôìº¯Êý
    KString str2 = "Hello";
    std::cout << "C-string constructor: '" << str2 << "'" << std::endl;

    // ²âÊÔ¿½±´¹¹Ôìº¯Êý
    KString str3 = str2;
    std::cout << "Copy constructor: '" << str3 << "'" << std::endl;

    // ²âÊÔ¸³ÖµÔËËã·û
    KString str4;
    str4 = "World";
    std::cout << "Assignment operator: '" << str4 << "'" << std::endl;

    // ²âÊÔ×Ö·û´®Á¬½Ó
    KString str5 = str2 + " " + str4;
    std::cout << "String concatenation: '" << str5 << "'" << std::endl;

    // ²âÊÔ±È½ÏÔËËã·û
    std::cout << "str2 == str3: " << (str2 == str3) << std::endl;
    std::cout << "str2 == 'Hello': " << (str2 == "Hello") << std::endl;

    // ²âÊÔÏÂ±êÔËËã·û
    std::cout << "str5[0]: '" << str5[0] << "'" << std::endl;

    // ²âÊÔ³ÉÔ±º¯Êý
    std::cout << "str5 size: " << str5.size() << std::endl;
    std::cout << "str5 c_str: " << str5.c_str() << std::endl;

    // ²âÊÔ×Ó×Ö·û´®
    KString substr = str5.substr(0, 5);
    std::cout << "Substring(0,5): '" << substr << "'" << std::endl;

    // ²âÊÔÈ«¾ÖÔËËã·ûÖØÔØ
    KString str6 = "Prefix " + str2;
    std::cout << "Global operator+: '" << str6 << "'" << std::endl;

    std::cout << "=== All tests completed ===" << std::endl;
    return 0;
}