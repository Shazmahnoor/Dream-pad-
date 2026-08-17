#include "Sections.h"
#include <iostream>

using namespace std;

Sections::Sections()
{
}

void Sections::addparagraph(const Paragraph& para)
{
    paragraphs.push_back(para);
}

void Sections::print() const
{
    for (int i = 0; i < paragraphs.size(); i++)
    {
        paragraphs[i].print();
        cout << endl;
    }
}

int Sections::getparagraphcount() const
{
    return paragraphs.size();
}

Paragraph& Sections::getparagraph(int i)
{
    return paragraphs[i];
}
