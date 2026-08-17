#pragma once
#include<iostream>
#include"mineutility.h"
using namespace std;
#include "Mystring.h"
class Line
{
private:
    //composition here , when line doesn't exist , mystring also doesnt exist now
    MyString text;

public:
    Line();
    Line(const MyString& text);
    void insert(int index, char c);
    void print() const;
    int length() const;
    void append(const MyString& a);
    void remove(int index);
    void replace_all(const MyString& old, const MyString& newt);
    const MyString& gettext() const;
};
