#pragma once
#include "Paragraph.h"
#include <vector>

using namespace std;

class Sections
{
private:
    vector<Paragraph> paragraphs;
public:
    Sections();

    void addparagraph(const Paragraph& para);
    void print() const;
    int getparagraphcount() const;
    Paragraph& getparagraph(int i);
};

