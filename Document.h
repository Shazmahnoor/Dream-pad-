#pragma once
#include "Chapters.h"
#include <vector>
using namespace std;
class Document
{
private:
    vector<Chapters> chapters;
public:
    Document();
    void addchapter(const Chapters& chap);
    void print() const;

    int getchaptercount() const;
    Chapters& getchapter(int i);
};