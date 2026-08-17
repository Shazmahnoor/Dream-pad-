#pragma once
#include"Line.h"
#include<vector>
#include<iostream>
using namespace std;

    class Paragraph
    {
    private:
        vector<Line>  lines;

    public:
        Paragraph();

        void addline(const Line& line);
        void print() const;
        void insertline(int i, const Line& l);
        void removeline(int i);
        int getlinecount() const;
        Line& getline(int index);
        void clear();
    };


