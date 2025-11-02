#include "pch.h"
#include "kstring.h"
#include <cstring>
#include <stdexcept>

// 默认构造函数
KString::KString() : m_data(nullptr), m_length(0) {
    m_data = new char[1];
    m_data[0] = '\0';
}

// 从C字符串构造
KString::KString(const char* str) : m_data(nullptr), m_length(0) {
    if (str) {
        m_length = strlen(str);
        allocate_and_copy(str, m_length);
    }
    else {
        m_data = new char[1];
        m_data[0] = '\0';
    }
}

// 拷贝构造函数
KString::KString(const KString& other)
    : m_data(nullptr), m_length(other.m_length) {
    allocate_and_copy(other.m_data, m_length);
}

// 析构函数
KString::~KString() {
    delete[] m_data;
}

// 拷贝赋值运算符
KString& KString::operator=(const KString& other) {
    if (this != &other) {
        delete[] m_data;
        m_length = other.m_length;
        allocate_and_copy(other.m_data, m_length);
    }
    return *this;
}

KString& KString::operator=(const char* str) {
    delete[] m_data;
    if (str) {
        m_length = strlen(str);
        allocate_and_copy(str, m_length);
    }
    else {
        m_length = 0;
        m_data = new char[1];
        m_data[0] = '\0';
    }
    return *this;
}

// 容量相关函数
size_t KString::size() const {
    return m_length;
}

size_t KString::length() const {
    return m_length;
}

bool KString::empty() const {
    return m_length == 0;
}

const char* KString::c_str() const {
    return m_data;
}

// 重载运算符
char& KString::operator[](size_t index) {
    if (index >= m_length) {
        throw std::out_of_range("Index out of range");
    }
    return m_data[index];
}

const char& KString::operator[](size_t index) const {
    if (index >= m_length) {
        throw std::out_of_range("Index out of range");
    }
    return m_data[index];
}

KString KString::operator+(const KString& other) const {
    KString result;
    delete[] result.m_data;

    result.m_length = m_length + other.m_length;
    result.m_data = new char[result.m_length + 1];

    // 使用安全的字符串函数
    strcpy_s(result.m_data, result.m_length + 1, m_data);
    strcat_s(result.m_data, result.m_length + 1, other.m_data);

    return result;
}

KString KString::operator+(const char* str) const {
    return *this + KString(str);
}

bool KString::operator==(const KString& other) const {
    if (m_length != other.m_length) return false;
    return strcmp(m_data, other.m_data) == 0;
}

bool KString::operator==(const char* str) const {
    return strcmp(m_data, str ? str : "") == 0;
}

bool KString::operator!=(const KString& other) const {
    return !(*this == other);
}

bool KString::operator!=(const char* str) const {
    return !(*this == str);
}

// 友元函数
std::ostream& operator<<(std::ostream& os, const KString& str) {
    os << str.m_data;
    return os;
}

std::istream& operator>>(std::istream& is, KString& str) {
    char buffer[1024];
    is >> buffer;
    str = buffer;
    return is;
}

// 其他成员函数
void KString::clear() {
    delete[] m_data;
    m_length = 0;
    m_data = new char[1];
    m_data[0] = '\0';
}

KString KString::substr(size_t pos, size_t len) const {
    if (pos > m_length) {
        throw std::out_of_range("Position out of range");
    }

    size_t actual_len = (len == (size_t)-1 || pos + len > m_length) ?
        m_length - pos : len;

    KString result;
    delete[] result.m_data;

    result.m_length = actual_len;
    result.m_data = new char[actual_len + 1];

    // 使用安全的字符串复制函数
    strncpy_s(result.m_data, actual_len + 1, m_data + pos, actual_len);
    result.m_data[actual_len] = '\0';

    return result;
}

// 全局运算符重载
KString operator+(const char* lhs, const KString& rhs) {
    return KString(lhs) + rhs;
}

// 私有辅助函数 - 使用安全版本
void KString::allocate_and_copy(const char* str, size_t len) {
    m_data = new char[len + 1];
    strncpy_s(m_data, len + 1, str, len);
    m_data[len] = '\0';
}