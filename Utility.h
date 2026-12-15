#ifndef UTILITY_H
#define UTILITY_H

#include <string>
using namespace std;

char toLowerChar(char c);
string toLowerCase(string text);
bool isWordChar(char c);
string trim(const string& text);
int stringToInt(const string& text);
int countWords(const string& text);
int splitWords(const string& text, string words[], int maxWords);
string normalizeText(const string& text);
int countOccurrences(const string& text, const string& pattern);
string removeOperators(const string& query);
string shortText(const string& text, int maxLength);

#endif