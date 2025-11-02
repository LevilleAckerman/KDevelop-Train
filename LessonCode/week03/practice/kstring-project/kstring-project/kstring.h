#pragma once
#ifndef KSTRING_H
#define KSTRING_H

#include <iostream>

class KString {
private:
    char* m_data;
    size_t m_length;

public:
    // 构造函数
    KString();
    KString(const char* str);
    KString(const KString& other);

    // 析构函数
    ~KString();

    // 拷贝赋值运算符
    KString& operator=(const KString& other);
    KString& operator=(const char* str);

    // 容量相关
    size_t size() const;
    size_t length() const;
    bool empty() const;
    const char* c_str() const;

    // 重载运算符
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    KString operator+(const KString& other) const;
    KString operator+(const char* str) const;

    bool operator==(const KString& other) const;
    bool operator==(const char* str) const;
    bool operator!=(const KString& other) const;
    bool operator!=(const char* str) const;

    // 友元函数
    friend std::ostream& operator<<(std::ostream& os, const KString& str);
    friend std::istream& operator>>(std::istream& is, KString& str);

    // 其他成员函数
    void clear();
    KString substr(size_t pos, size_t len) const;

private:
    void allocate_and_copy(const char* str, size_t len);
};

// 全局运算符重载
KString operator+(const char* lhs, const KString& rhs);

#endif // KSTRING_H