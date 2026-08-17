#include "Paragraph.h"
#include <iostream>
using namespace std;

Paragraph::Paragraph()
{
}

void Paragraph::addline(const Line& line)
{
    lines.push_back(line);
}

void Paragraph::print() const
{
    for (int i = 0; i < lines.size(); i++)
    {
        lines[i].print();
    }
}

int Paragraph::getlinecount() const
{
    return lines.size();
}

Line& Paragraph::
getline(int index)
{
    return lines[index];
}
void Paragraph::insertline(int index, const Line& l)
{
    if (index < 0 or index > lines.size())
    {
        return;
    }

    lines.push_back(Line());

    for (int i = lines.size() - 1; i > index; i--)
    {
        lines[i] = lines[i - 1];
    }

    lines[index] = l;
}
void Paragraph::removeline(int in)
{
    if (in < 0 or in >= lines.size())
    {
        return;
    }

    for (int i = in; i < lines.size() - 1; i++)
    {
        lines[i] = lines[i + 1];
    }

    lines.pop_back();
}
void Paragraph::clear()
{
    lines.clear();
}