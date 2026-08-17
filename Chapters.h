#pragma once
//dont put others here paragraph etc,section.h has already those 
#include "Sections.h"
#include <vector>
using namespace std;

class Chapters
{
private:
    vector<Sections> sections;
public:
    Chapters();

    void addsection(const Sections& section);
    void print() const;

    int getsectioncount() const;
    Sections& getsection(int index);
};
