#include "Utility.h"

char toLowerChar(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 'a';
    return c;
}

string toLowerCase(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
        text[i] = toLowerChar(text[i]);
    return text;
}

bool isWordChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

string trim(const string& text)
{
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r' || text[start] == '\n'))
        start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r' || text[end] == '\n'))
        end--;
    return text.substr(start, end - start + 1);
}

int stringToInt(const string& text)
{
    string s = trim(text);
    if (s.length() == 0 || s.length() > 9)
        return -1;
    int value = 0;
    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return -1;
        value = value * 10 + (s[i] - '0');
    }
    return value;
}

int countWords(const string& text)
{
    int count = 0;
    bool inWord = false;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (isWordChar(text[i]))
        {
            if (!inWord)
            {
                count++;
                inWord = true;
            }
        }
        else
            inWord = false;
    }
    return count;
}

int splitWords(const string& text, string words[], int maxWords)
{
    int count = 0;
    string current = "";
    int length = (int)text.length();
    for (int i = 0; i <= length; i++)
    {
        char c = (i < length) ? text[i] : ' ';
        if (isWordChar(c))
            current += toLowerChar(c);
        else if (current != "")
        {
            if (count < maxWords)
            {
                words[count] = current;
                count++;
            }
            current = "";
        }
    }
    return count;
}

string normalizeText(const string& text)
{
    string result = "";
    string current = "";
    int length = (int)text.length();
    for (int i = 0; i <= length; i++)
    {
        char c = (i < length) ? text[i] : ' ';
        if (isWordChar(c))
            current += toLowerChar(c);
        else if (current != "")
        {
            if (result != "")
                result += " ";
            result += current;
            current = "";
        }
    }
    return result;
}

int countOccurrences(const string& text, const string& pattern)
{
    if (pattern.length() == 0)
        return 0;
    int count = 0;
    size_t position = text.find(pattern);
    while (position != string::npos)
    {
        count++;
        position = text.find(pattern, position + 1);
    }
    return count;
}

string removeOperators(const string& query)
{
    string result = "";
    string token = "";
    int length = (int)query.length();
    for (int i = 0; i <= length; i++)
    {
        char c = (i < length) ? query[i] : ' ';
        if (c != ' ' && c != '\t')
            token += c;
        else if (token != "")
        {
            if (token != "AND" && token != "OR")
                result += token + " ";
            token = "";
        }
    }
    return result;
}

string shortText(const string& text, int maxLength)
{
    if ((int)text.length() <= maxLength)
        return text;
    return text.substr(0, maxLength) + "...";
}