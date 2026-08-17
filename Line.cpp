#include "Line.h"
#include <iostream>
using namespace std;

Line::Line()
{
}

Line::Line(const MyString& text)
{
    this->text =  text;
} 

void Line::print() const
{
    text.print();
}
void Line::insert(int index, char c)
{
    text.insert_at(index, c);
}
void Line::remove(int index)
{

    text.remove_at(index);
}
int Line::length() const
{
    //text is Mystrinf
    return text.length();
}
const MyString& Line::gettext() const
{
    return text;
}
void Line::append(const MyString& a)
{
    text.append(a);
}
void Line::replace_all(const MyString& old, const MyString& newt)
{
    text.replace_all(old, newt);
}