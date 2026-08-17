#include "Chapters.h"
#include <iostream>

using namespace std;

Chapters::Chapters()
{
}

void Chapters::addsection(const Sections& s)
{
    sections.push_back(s);
}

void Chapters::print() const
{
    for (int i = 0; i < sections.size(); i++)
    {
        sections[i].print();
    }
}

int Chapters::getsectioncount() const
{
    return sections.size();
}

Sections& Chapters::getsection(int i)
{
    return sections[i];
}
