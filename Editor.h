#pragma once

#include "mineutility.h"
#include "Document.h"
#include <vector>

class Editor
{
private:
    Document document;

    int cr;
    int cc;
    int cl;
    int mode;

    Line copiedLine;
    bool hasCopiedLine;
\
    vector<Paragraph> undoStack;
    vector<Paragraph> redoStack;
\
    char lastCommand;

    MyString searchPattern;
    int searchLine;
    int searchColumn;
    bool hasSearch;

 
    MyString filename;
    bool modified;

    void updatestatus();

    Paragraph& getparagraph();

    void saveState();
    void restoreParagraph(const Paragraph& p);

    void deleteCurrentLine();
    void deleteToEnd();
    void deleteCharacter();

    void yankLine();
    void pasteAfter();
    void pasteBefore();

    void toggleCase();

    void saveFile();
    void loadFile();

    void searchForward(const MyString& pattern);
    void searchBackward(const MyString& pattern);
    void searchNext();
    void searchPrevious();
    void highlightSearchResult();
    bool executeCommand(const MyString& command);

public:
    Editor();

    void start();

    void movewordforward();
    void movewordbackward();

    void normalmode();
    void insertmode();
    bool commandmode();

    void moveleft();
    void moveright();
    void moveup();
    void movedown();

    void redrawCurrentLine();
    void draw();

    int getcursorrow() const;
    int getcursorcol() const;
};