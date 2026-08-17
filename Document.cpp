#include "Document.h"
#include <iostream>

using namespace std;

Document::Document()
{
}

void Document::addchapter(const Chapters& chap)
{
    chapters.push_back(chap);
}

void Document::print() const
{
    for (int i = 0;
        i < chapters.size(); i++)
     {
        chapters[i].print();
    }
}

int Document::getchaptercount() const

{
    return this->chapters.size();
}

Chapters& Document::getchapter(int i)
{
    return this->chapters[i];
}
