
#include <iostream>
#include "MyString.h"

using namespace std;

MyString::MyString()
{
    size = 0;
    cs = nullptr;
}

MyString:: MyString(char c)
{
    size = 1;

    cs = new char[size + 1];

    cs[0] = c;
    cs[1] = '\0';
} 





int MyString::length() const
{
    return size;
}
MyString::MyString(const char* c)
{
    size = 0;

    for (int i = 0; c[i] != '\0'; i++)
    {
        size++;
    }

    cs = new char[size + 1];

    for (int i = 0; i < size; i++)
    {
        cs[i] = c[i];
    }

    cs[size] = '\0';
}

MyString::MyString(int a, char c)
{
    size = a;

    cs = new char[size + 1];

    for (int i = 0; i < size; i++)
    {
        cs[i] = c;
    }

    cs[size] = '\0';
}
MyString::MyString(const MyString& a)
{
    size = a.size;

    cs = new char[size + 1];

    for (int i = 0; i < size; i++)
    {
        cs[i] = a.cs[i];
    }

    cs[size] = '\0';
}

MyString& MyString::operator=(const MyString& a)
{
    if (this == &a)
    {
        return *this;
    }

    delete[] cs;
    size = a.size;

    cs = new char[size + 1];

    for (int i = 0; i < size; i++)
    {
        cs[i] = a.cs[i];
    }

    cs[size] = '\0';

    return   *this;
}

void MyString::print() const
{
    for (int i = 0; i < size; i++)
    {
        cout << cs[i];
    }

}

// Replace first character
void MyString::replacechar(char c)
{
    if (size > 0)
    {
        cs[0] = c;
    }
}

char MyString::character_at(int i)const 
{
    if (i >= 0 && i < size)
    {
        return cs[i];
    }

    return '\0';
}
void MyString::replace_at(int i, char c)
{
    if (i >= 0 && i < size)
    {
        cs[i] = c;
    }
}

bool MyString::isequal(const MyString& a)const
{
    if (size != a.size)
    {
        return false;
    }

    for (int i = 0; i < size; i++)
    {
        if (cs[i] != a.cs[i])
        {
            return false;
        }
    }

    return true;
}

bool MyString::isless(const MyString& a)
{
    int min = (size < a.size) ? size : a.size;

    for (int i = 0; i < min; i++)
    {
        if (cs[i] < a.cs[i])
        {
            return true;
        }

        if (cs[i] > a.cs[i])
        {
            return false;
        }
    }

    return size < a.size;
}
bool MyString::isgreat(const MyString& a)
{
    int min = (size < a.size) ? size : a.size;

    for (int i = 0; i < min; i++)
    {
        if (cs[i] > a.cs[i])
        {
            return true;
        }

        if (cs[i] < a.cs[i])
        {
            return false;
        }
    }

    return size > a.size;
}

void MyString::to_upper()
{
    for (int i = 0; i < size; i++)
    {
        if (cs[i] >= 'a' && cs[i] <= 'z')
        {
            cs[i] = cs[i] - 32;
        }
    }
}

void MyString::to_lower()
{
    for (int i = 0; i < size; i++)
    {
        if (cs[i] >= 'A' && cs[i] <= 'Z')
        {
            cs[i] = cs[i] + 32;
        }
    }
}

void MyString::clear()
{
    delete[] cs;

    cs = nullptr;
    size = 0;
}
MyString::~MyString()
{
    delete[] cs;
    cs = nullptr;

    size = 0;
}

void MyString::insert_at(int index,  char c)
{
    if (index < 0 or index > size)
    {
        return;
    }

    int old = size;
    //2 cz one extra for backslash zero and one for the character , meant to add 
    char* tempcs = new char[old + 2];

    for (int i = 0; i < index; i++)
    {
        tempcs[i] = cs[i];
    }
    tempcs[index] = c;

    for (int i = index; i < old; i++)
    {
        tempcs[i + 1] = cs[i];
    }

    size++;
   /* tempcs[size] = '/0';*/
    tempcs[size] = '\0';

    delete[] cs;

    cs = tempcs;
}
void MyString::remove_at(int index)
{
    if (index < 0 or index >= size)
    {
        return;
    }
    int old = size;
    int news = old - 1;
    char* temp = new char[news + 1];
    for (int i = 0; i < index; i++)
    {
        temp[i] = cs[i];
    }
    for (int i = index; i < news; i++)
    {
        temp[i] = cs[i + 1];
    }
    temp[news] = '\0';
    size = news;
    delete[] cs;
    cs = temp;
}
void MyString::append(const MyString& a)
{
    int old = size;
    int news = size + a.size;

    char* temp = new char[news + 1];

    for (int i = 0; i < old; i++)
    {
        temp[i] = cs[i];
    }

    int pos = old;

    for (int i = 0; i < a.size; i++)
    {
        temp[pos] = a.cs[i];
        pos++;
    }

    temp[news] = '\0';

    size = news;
    delete[] cs;
    cs = nullptr;
    cs = temp;
}
MyString MyString::substring(int start, int length) const
{
    if (start < 0 or start >= size or length <= 0)
    {
        return MyString();
    }

    if (start + length > size)
    {
        length = size - start;
    }

    char* temp = new char[length + 1];

    for (int i = 0; i < length; i++)
    {
        temp[i] = cs[start + i];
    }

    temp[length] = '\0';

    MyString result(temp);

    delete[] temp;

    return result;
}
int MyString::find(const MyString& pattern) const
{
    if (pattern.size == 0 or pattern.size > size)
    {
        return -1;
    }

    for (int i = 0; i <= size - pattern.size; i++)
    {
        bool found = true;

        for (int j = 0; j < pattern.size; j++)
        {
            if (cs[i + j] != pattern.cs[j])
            {
                found = false;
                break;
            }
        }

        if (found)
        {
            return i;
        }
    }

    return -1;
}
void MyString::replace_all(const MyString& old, const MyString& newt)
{
    if (old.size == 0)
    {
        return;
    }

    MyString result;

    int i = 0;

    while (i < size)
    {
        bool match = true;

        if (i + old.size > size)
        {
            match = false;
        }
        else
        {
            for (int j = 0; j < old.size; j++)
            {
                if (cs[i + j] != old.cs[j])
                {
                    match = false;
                    break;
                }
            }
        }

        if (match)
        {
            result.append(newt);
            i += old.size;
        }
        else
        {
            MyString character(cs[i]);
            result.append(character);
            i++;
        }
    }

    *this = result;
}
void MyString::insert_at(int in, const MyString& a)
{
    if (in < 0 or   in > size)
    {
        return;
    }

    int old = size;
    int news = size + a.size;

    char* temp = new char[news + 1];

    for (int i = 0; i < in; i++)
    {
        temp[i] = cs[i];
    }
    for (int i = 0; i < a.size; i++)
    {
        temp[in + i] = a.cs[i];
    }
    int pos = in + a.size;

    for (int i = in; i < old; i++)
    {
        temp[pos] = cs[i];
        pos++;
    }

    temp[news] = '\0';

    size = news;

    delete[] cs;

    cs = temp;
}
const char* MyString::c_str() const
{
    return cs;
}