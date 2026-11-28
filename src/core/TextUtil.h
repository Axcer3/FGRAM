#pragma once
#include <string>
#include <vector>

using namespace std;
// Small string helpers shared by every layer.
class TextUtil {
public:
    static string trim(const string& s);
    static string lower(const string& s);
    static vector<string> split(const string& s, char delim);
    static string join(const vector<string>& parts, const string& sep);
    static bool startsWith(const string& s, const string& prefix);
    static bool containsNoCase(const string& haystack, const string& needle);
    static string truncate(const string& s, size_t maxChars);

    static vector<string> hashtags(const string& text);  // lower-case, no '#'
    static vector<string> mentions(const string& text);  // lower-case, no '@'
    static bool isValidUsername(const string& name);

    static void popLastChar(string& s);  // removes one UTF-8 character
    static string codepointToUtf8(int codepoint);
};
