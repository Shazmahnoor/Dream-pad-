#include "Editor.h"
#include <conio.h>
#include <fstream>
#include <windows.h>
#include <cstring>

using namespace std;

Editor::Editor()
{
    cr = 6;
    cc = 7;
    cl = 0;
    mode = 0;

    hasCopiedLine = false;
    lastCommand = '\0';

    searchLine = 0;
    searchColumn = 0;
    hasSearch = false;

    filename = MyString("DreamPad.txt");
    modified = false;

    Line line;
    Paragraph paragraph;

    paragraph.addline(line);

    Sections section;
    section.addparagraph(paragraph);

    Chapters chapter;
    chapter.addsection(section);

    document.addchapter(chapter);
}

int Editor::getcursorrow() const
{
    return cr;
}

int Editor::getcursorcol() const
{
    return cc;
}

Paragraph& Editor::getparagraph()
{
    return document
        .getchapter(0)
        .getsection(0)
        .getparagraph(0);
}

void Editor::draw()
{
    DrawEditorUI();

    Paragraph& paragraph = getparagraph();

    for (int i = 0; i < paragraph.getlinecount(); i++)
    {
        gotoRowCol(6 + i, 7);

        paragraph.getline(i).print();
    }

    gotoRowCol(cr, cc);
}

void Editor::start()
{
    draw();
    normalmode();
}

void Editor::saveState()
{
    undoStack.push_back(getparagraph());

    redoStack.clear();

    if (undoStack.size() > 50)
    {
        undoStack.erase(undoStack.begin());
    }
}

void Editor::restoreParagraph(const Paragraph& p)
{
    getparagraph() = p;

    if (cl >= getparagraph().getlinecount())
    {
        cl = getparagraph().getlinecount() - 1;
    }

    if (cl < 0)
    {
        cl = 0;
    }

    int len = getparagraph().getline(cl).length();

    if (cc > 7 + len)
    {
        cc = 7 + len;
    }

    cr = 6 + cl;

    draw();
}

void Editor::normalmode()
{
    while (true)
    {
        char key = _getch();

        // Ctrl + R = redo
        if (key == 18)
        {
            if (!redoStack.empty())
            {
                undoStack.push_back(getparagraph());

                Paragraph p = redoStack.back();
                redoStack.pop_back();

                restoreParagraph(p);
            }

            continue;
        }

        // Ctrl + D
        if (key == 4)
        {
            for (int i = 0; i < 7; i++)
            {
                movedown();
            }

            continue;
        }

        // Ctrl + U
        if (key == 21)
        {
            for (int i = 0; i < 7; i++)
            {
                moveup();
            }

            continue;
        }

        if (key == 'h')
        {
            moveleft();
        }
        else if (key == 'l')
        {
            moveright();
        }
        else if (key == 'j')
        {
            movedown();
        }
        else if (key == 'k')
        {
            moveup();
        }
        else if (key == 'w')
        {
            movewordforward();
        }
        else if (key == 'b')
        {
            movewordbackward();
        }

        // Beginning of line
        else if (key == '0')
        {
            cc = 7;
            gotoRowCol(cr, cc);
        }

        // End of line
        else if (key == '$')
        {
            cc = 7 + getparagraph().getline(cl).length();
            gotoRowCol(cr, cc);
        }

        // gg
        else if (key == 'g')
        {
            char second = _getch();

            if (second == 'g')
            {
                cl = 0;
                cr = 6;
                cc = 7;
                gotoRowCol(cr, cc);
            }
        }

        // G
        else if (key == 'G')
        {
            cl = getparagraph().getlinecount() - 1;

            if (cl < 0)
            {
                cl = 0;
            }

            cr = 6 + cl;

            int len = getparagraph().getline(cl).length();

            cc = 7 + len;

            gotoRowCol(cr, cc);
        }

        // dd
        else if (key == 'd')
        {
            char second = _getch();

            if (second == 'd')
            {
                saveState();

                deleteCurrentLine();

                lastCommand = 'd';
            }
        }

        // D
        else if (key == 'D')
        {
            saveState();

            deleteToEnd();

            lastCommand = 'D';
        }

        // x
        else if (key == 'x')
        {
            saveState();

            deleteCharacter();

            lastCommand = 'x';
        }

        // yy
        else if (key == 'y')
        {
            char second = _getch();

            if (second == 'y')
            {
                yankLine();
                lastCommand = 'y';
            }
        }

        // paste after
        else if (key == 'p')
        {
            if (hasCopiedLine)
            {
                saveState();

                pasteAfter();

                lastCommand = 'p';
            }
        }

        // paste before
        else if (key == 'P')
        {
            if (hasCopiedLine)
            {
                saveState();

                pasteBefore();

                lastCommand = 'P';
            }
        }

        // undo
        else if (key == 'u')
        {
            if (!undoStack.empty())
            {
                redoStack.push_back(getparagraph());

                Paragraph p = undoStack.back();

                undoStack.pop_back();

                restoreParagraph(p);
            }
        }

        // toggle case
        else if (key == '~')
        {
            saveState();

            toggleCase();

            lastCommand = '~';
        }

        // repeat
        else if (key == '.')
        {
            if (lastCommand == 'd')
            {
                saveState();
                deleteCurrentLine();
            }
            else if (lastCommand == 'D')
            {
                saveState();
                deleteToEnd();
            }
            else if (lastCommand == 'x')
            {
                saveState();
                deleteCharacter();
            }
            else if (lastCommand == '~')
            {
                saveState();
                toggleCase();
            }
        }

        // insert mode
        else if (key == 'i')
        {
            mode = 1;
            updatestatus();

            insertmode();

            mode = 0;

            gotoRowCol(cr, cc);
            updatestatus();
        }

        // command mode
        else if (key == ':')
        {
            if (commandmode())
            {
                break;
            }
        }

        // q for convenience
        else if (key == 'q')
        {
            break;
        }

        gotoRowCol(cr, cc);
        updatestatus();
    }
}

void Editor::insertmode()
{
    gotoRowCol(cr, cc);

    while (true)
    {
        char key = _getch();

        // ESC
        if (key == 27)
        {
            break;
        }

        Paragraph& paragraph = getparagraph();

        // ENTER
        if (key == 13)
        {
            saveState();

            Line nl;

            paragraph.insertline(cl + 1, nl);

            cl++;
            cr++;
            cc = 7;

            modified = true;

            draw();

            continue;
        }

        // TAB
        if (key == 9)
        {
            saveState();

            paragraph.getline(cl).insert(cc - 7, ' ');
            paragraph.getline(cl).insert(cc - 6, ' ');
            paragraph.getline(cl).insert(cc - 5, ' ');
            paragraph.getline(cl).insert(cc - 4, ' ');

            cc += 4;

            modified = true;

            draw();

            continue;
        }

        // DELETE KEY
        if (key == 224)
        {
            char special = _getch();

            if (special == 83)
            {
                if (cc - 7 < paragraph.getline(cl).length())
                {
                    saveState();

                    paragraph.getline(cl).remove(cc - 7);

                    modified = true;

                    draw();
                }
            }

            continue;
        }

        // BACKSPACE
        if (key == 8)
        {
            if (cc > 7)
            {
                saveState();

                cc--;

                paragraph
                    .getline(cl)
                    .remove(cc - 7);

                modified = true;

                redrawCurrentLine();
            }
            else if (cl > 0)
            {
                saveState();

                int previousLength =
                    paragraph.getline(cl - 1).length();

                const MyString& currentText =
                    paragraph.getline(cl).gettext();

                paragraph
                    .getline(cl - 1)
                    .append(currentText);

                paragraph.removeline(cl);

                cl--;
                cr--;

                cc = 7 + previousLength;

                modified = true;

                redrawCurrentLine();

                // Clear the old line
                gotoRowCol(cr + 1, 7);

                for (int i = 0; i < 112; i++)
                {
                    cout << ' ';
                }

                gotoRowCol(cr, cc);
            }

            continue;
        }

        // CTRL C
        if (key == 3)
        {
            continue;
        }

        // CTRL X
        if (key == 24)
        {
            continue;
        }

        // CTRL V
        if (key == 22)
        {
            continue;
        }

        // Normal character
        int index = cc - 7;

        saveState();

        paragraph
            .getline(cl)
            .insert(index, key);
        color(253);
        cout << key;

        cc++;

        modified = true;

        gotoRowCol(cr, cc);
        updatestatus();
    }
}

bool Editor::commandmode()
{
    mode = 2;

    drawstatusbar("COMMAND", cl + 1, cc - 6);

    gotoRowCol(29, 60);

    color(253);

    cout << ":";

    MyString command;

    while (true)
    {
        char key = _getch();

        // ESC
        if (key == 27 or key == 3)
        {
            mode = 0;
            updatestatus();
            return false;
        }

        // ENTER
        if (key == 13)
        {
            break;
        }

        // BACKSPACE
        if (key == 8)
        {
            if (command.length() > 0)
            {
                command.remove_at(command.length() - 1);

                gotoRowCol(29, 61 + command.length());

                cout << ' ';

                gotoRowCol(29, 61 + command.length());
            }

            continue;
        }

        command.append(MyString(key));

        cout << key;
    }

    bool quit = executeCommand(command);

    if (!quit)
    {
        mode = 0;
        updatestatus();
    }

    return quit;
}

bool Editor::executeCommand(const MyString& command)
{
    if (command.isequal(MyString("q")))
    {
        if (modified)
        {
            gotoRowCol(29, 2);
            cout << "No write since last change. Use :q! to quit.";
            return false;
        }

        return true;
    }

    if (command.isequal(MyString("q!")))
    {
        return true;
    }

    if (command.isequal(MyString("w")))
    {
        saveFile();
        return false;
    }
    if (command.isequal(MyString("n")))
    {
        searchNext();
        return false;
    }

    if (command.isequal(MyString("N")))
    {
        searchPrevious();
        return false;
    }
    if (command.isequal(MyString("wq")))
    {
        saveFile();
        return true;
    }

    if (command.isequal(MyString("set number")))
    {
        gotoRowCol(29, 2);
        cout << "Line numbers enabled.";
        return false;
    }

    if (command.isequal(MyString("set nonumber")))
    {
        gotoRowCol(29, 2);
        cout << "Line numbers disabled.";
        return false;
    }

    // :/pattern
    if (command.length() >= 2)
    {
        if (command.character_at(0) == '/')
        {
            MyString pattern =
                command.substring(1, command.length() - 1);

            searchPattern = pattern;
            hasSearch = true;

            searchForward(pattern);

            return false;
        }

        // :?pattern
        if (command.character_at(0) == '?')
        {
            MyString pattern =
                command.substring(1, command.length() - 1);

            searchPattern = pattern;
            hasSearch = true;

            searchBackward(pattern);

            return false;
        }
    }
    // :n = next search occurrence
    if (command.isequal(MyString("n")))
    {
        if (hasSearch)
        {
            searchForward(searchPattern);
        }
        else
        {
            gotoRowCol(29, 2);
            cout << "No previous search.";
        }

        return false;
    }

    // :N = previous search occurrence
    if (command.isequal(MyString("N")))
    {
        if (hasSearch)
        {
            searchBackward(searchPattern);
        }
        else
        {
            gotoRowCol(29, 2);
            cout << "No previous search.";
        }

        return false;
    }
    // :%s/old/new/g
    if (command.length() >= 5)
    {
        if (command.character_at(0) == '%' and
            command.character_at(1) == 's')
        {
            int firstSlash = command.find(MyString("/"));

            if (firstSlash != -1)
            {
                int secondSlash =
                    command.find(MyString("/"));

                if (secondSlash != -1)
                {
                    MyString rest =
                        command.substring(3, command.length() - 3);

                    int slash =
                        rest.find(MyString("/"));

                    if (slash != -1)
                    {
                        MyString old =
                            rest.substring(0, slash);

                        MyString newText =
                            rest.substring(
                                slash + 1,
                                rest.length() - slash - 1);

                        saveState();

                        Paragraph& paragraph = getparagraph();

                        for (int i = 0;
                            i < paragraph.getlinecount();
                            i++)
                        {
                            paragraph
                                .getline(i)
                                .replace_all(old, newText);
                        }

                        modified = true;

                        draw();

                        return false;
                    }
                }
            }
        }
    }

    gotoRowCol(29, 2);

    cout << "Unknown command.";

    return false;
}

void Editor::deleteCurrentLine()
{
    Paragraph& paragraph = getparagraph();

    if (paragraph.getlinecount() <= 1)
    {
        paragraph.getline(0) = Line();
        cc = 7;
        return;
    }

    paragraph.removeline(cl);

    if (cl >= paragraph.getlinecount())
    {
        cl = paragraph.getlinecount() - 1;
    }

    cr = 6 + cl;

    cc = 7;

    modified = true;

    draw();
}

void Editor::deleteToEnd()
{
    Paragraph& paragraph = getparagraph();

    Line& line = paragraph.getline(cl);

    int index = cc - 7;

    while (line.length() > index)
    {
        line.remove(index);
    }

    modified = true;

    draw();
}

void Editor::deleteCharacter()
{
    Paragraph& paragraph = getparagraph();

    Line& line = paragraph.getline(cl);

    int index = cc - 7;

    if (index < line.length())
    {
        line.remove(index);
    }

    if (cc > 7 + line.length())
    {
        cc = 7 + line.length();
    }

    modified = true;

    draw();
}

void Editor::yankLine()
{
    copiedLine = getparagraph().getline(cl);
    hasCopiedLine = true;

    gotoRowCol(29, 2);
    cout << "1 line yanked.";
}

void Editor::pasteAfter()
{
    Paragraph& paragraph = getparagraph();

    paragraph.insertline(cl + 1, copiedLine);

    cl++;
    cr++;

    cc = 7;

    modified = true;

    draw();
}

void Editor::pasteBefore()
{
    Paragraph& paragraph = getparagraph();

    paragraph.insertline(cl, copiedLine);

    cc = 7;

    modified = true;

    draw();
}

void Editor::toggleCase()
{
    Line& line = getparagraph().getline(cl);

    int index = cc - 7;

    if (index >= line.length())
    {
        return;
    }

    char c = line.gettext().character_at(index);

    if (c >= 'a' and c <= 'z')
    {
        c = c - 32;
    }
    else if (c >= 'A' and c <= 'Z')
    {
        c = c + 32;
    }

    line.gettext();

    MyString temp = line.gettext();

    temp.replace_at(index, c);

    line = Line(temp);

    modified = true;

    draw();
}

void Editor::saveFile()
{
    ofstream file(filename.c_str());

    if (!file)
    {
        gotoRowCol(29, 2);
        cout << "Could not save file.";
        return;
    }

    Paragraph& paragraph = getparagraph();

    for (int i = 0;
        i < paragraph.getlinecount();
        i++)
    {
        file << paragraph.getline(i).gettext().c_str();

        if (i < paragraph.getlinecount() - 1)
        {
            file << endl;
        }
    }

    file.close();

    modified = false;

    gotoRowCol(29, 2);

    cout << "File saved: "
        << filename.c_str();
}

void Editor::loadFile()
{
    ifstream file(filename.c_str());

    if (!file)
    {
        return;
    }

    Paragraph& paragraph = getparagraph();

    paragraph.clear();

    char buffer[1024];

    while (file.getline(buffer, 1024))
    {
        paragraph.addline(
            Line(MyString(buffer)));
    }

    if (paragraph.getlinecount() == 0)
    {
        paragraph.addline(Line());
    }

    cl = 0;
    cr = 6;
    cc = 7;

    modified = false;

    file.close();

    draw();
}

void Editor::searchForward(const MyString& pattern)
{
    Paragraph& paragraph = getparagraph();

    for (int i = cl; i < paragraph.getlinecount(); i++)
    {
        MyString lineText = paragraph.getline(i).gettext();

        int found = lineText.find(pattern);

        if (found != -1)
        {
            cl = i;
            cr = 6 + cl;
            cc = 7 + found;

            // First print the part BEFORE the match
            gotoRowCol(cr, 7);
            color(253);

            for (int j = 0; j < found; j++)
            {
                cout << lineText.character_at(j);
            }

            // NOW highlight the actual match
            color(244);

            for (int j = 0; j < pattern.length(); j++)
            {
                cout << lineText.character_at(found + j);
            }

            // Print the remaining part normally
            color(253);

            for (int j = found + pattern.length();
                j < lineText.length();
                j++)
            {
                cout << lineText.character_at(j);
            }

            color(253);

            gotoRowCol(cr, cc);

            return;
        }
    }

    color(253);
    gotoRowCol(29, 2);
    cout << "Pattern not found.";

    gotoRowCol(cr, cc);
}
void Editor::redrawCurrentLine()
{
    Paragraph& paragraph = getparagraph();

    gotoRowCol(cr, 7);

    color(253);

    paragraph.getline(cl).print();

    color(240);

    int length = paragraph.getline(cl).length();

    for (int i = length; i < 112; i++)
    {
        cout << ' ';
    }

    gotoRowCol(cr, cc);
}
void Editor::searchBackward(const MyString& pattern)
{
    Paragraph& paragraph = getparagraph();

    for (int i = cl; i >= 0; i--)
    {
        MyString lineText =
            paragraph.getline(i).gettext();

        int last = -1;

        int endPosition = lineText.length();

        // If searching on the current line,
        // don't include the current cursor position.
        if (i == cl)
        {
            endPosition = cc - 7;
        }

        for (int j = 0;
            j <= endPosition - pattern.length();
            j++)
        {
            MyString part =
                lineText.substring(
                    j,
                    pattern.length());

            if (part.isequal(pattern))
            {
                last = j;
            }
        }

        if (last != -1)
        {
            cl = i;
            cr = 6 + cl;
            cc = 7 + last;

            searchLine = cl;
            searchColumn = last;
            highlightSearchResult();
            gotoRowCol(cr, cc);

            return;
        }
    }

    gotoRowCol(29, 2);
    cout << "Pattern not found.";
}

void Editor::moveleft()
{
    if (cc > 7)
    {
        cc--;

        gotoRowCol(cr, cc);
    }
}

void Editor::moveright()
{
    Paragraph& paragraph = getparagraph();

    int length = paragraph.getline(cl).length();

    if (cc < 7 + length)
    {
        cc++;

        gotoRowCol(cr, cc);
    }
}

void Editor::moveup()
{
    if (cl > 0)
    {
        cl--;
        cr--;

        int newLength =
            getparagraph().getline(cl).length();

        if (cc > 7 + newLength)
        {
            cc = 7 + newLength;
        }

        gotoRowCol(cr, cc);
    }
}

void Editor::movedown()
{
    Paragraph& paragraph = getparagraph();

    if (cl < paragraph.getlinecount() - 1)
    {
        cl++;
        cr++;

        int newLength =
            paragraph.getline(cl).length();

        if (cc > 7 + newLength)
        {
            cc = 7 + newLength;
        }

        gotoRowCol(cr, cc);
    }
}

void Editor::updatestatus()
{
    if (mode == 0)
    {
        drawstatusbar(
            "NORMAL",
            cl + 1,
            cc - 6);
    }
    else if (mode == 1)
    {
        drawstatusbar(
            "INSERT",
            cl + 1,
            cc - 6);
    }
    else if (mode == 2)
    {
        drawstatusbar(
            "COMMAND",
            cl + 1,
            cc - 6);
    }

    gotoRowCol(cr, cc);
}

void Editor::movewordforward()
{
    Paragraph& paragraph = getparagraph();

    Line& line = paragraph.getline(cl);

    int length = line.length();

    if (length == 0)
    {
        return;
    }

    int index = cc - 7;

    while (index < length and
        line.gettext().c_str()[index] != ' ')
    {
        index++;
    }

    while (index < length and
        line.gettext().c_str()[index] == ' ')
    {
        index++;
    }

    if (index < length)
    {
        cc = 7 + index;
    }
    else
    {
        cc = 7 + length;
    }

    gotoRowCol(cr, cc);
}

void Editor::movewordbackward()
{
    Paragraph& paragraph = getparagraph();

    Line& line = paragraph.getline(cl);

    int length = line.length();

    if (length == 0)
    {
        return;
    }

    int index = cc - 7;

    while (index > 0 and
        line.gettext().c_str()[index - 1] == ' ')
    {
        index--;
    }

    while (index > 0 and
        line.gettext().c_str()[index - 1] != ' ')
    {
        index--;
    }

    cc = 7 + index;

    gotoRowCol(cr, cc);
}
void Editor::highlightSearchResult()
{
    Paragraph& paragraph = getparagraph();

    MyString text = paragraph.getline(cl).gettext();

    int start = searchColumn;
    int matchLength = searchPattern.length();

    gotoRowCol(cr, 7);

    for (int i = 0; i < text.length(); i++)
    {
        if (i >= start && i < start + matchLength)
        {
            color(245);  
        }
        else
        {
            color(253);   
        }

        cout << text.character_at(i);
    }

    color(240);

    for (int i = text.length(); i < 112; i++)
    {
        cout << ' ';
    }

    gotoRowCol(cr, cc);
}
void Editor::searchNext()
{
    if (searchPattern.length() == 0)
    {
        return;
    }

    searchForward(searchPattern);
}
void Editor::searchPrevious()
{
    if (searchPattern.length() == 0)
    {
        return;
    }

    searchBackward(searchPattern);
}
