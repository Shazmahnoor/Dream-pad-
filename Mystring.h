#pragma once
#include <iostream>
using namespace std;

class MyString
{
private:
    int size;
    char* cs;

public:
    MyString();
    MyString(char c);
    MyString(const char*);
    MyString(int a, char c);
    MyString(const MyString& a);
    void insert_at(int index, char c);
    MyString& operator=(const MyString& a);
    void remove_at(int index);
    void print() const;
    void replacechar(char c);
    char character_at(int i)const;
    void replace_at(int i, char c);
    void clear();
    void append(const MyString& a);
    bool isequal(const MyString& a)const;
    bool isless(const MyString& a);
    bool isgreat(const MyString& a);
    MyString substring(int start, int length) const;
    void to_upper();
    void to_lower();
    const char* c_str() const;
    int find(const MyString& pattern) const;
   
    void replace_all(const MyString& old, const MyString& newt);
    void insert_at(int index, const MyString& a);
    ~MyString();
    int length() const;
};
