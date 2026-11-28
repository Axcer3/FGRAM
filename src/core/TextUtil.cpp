#include "core/TextUtil.h"
#include <cctype>
using namespace std;

string TextUtil::trim(const string &s)
{
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a]))
        ++a;
    while (b > a && isspace((unsigned char)s[b - 1]))
        --b;
    return s.substr(a, b - a);
}

string TextUtil::lower(const string &s)
{
    string out = s;
    for (int i = 0; i < (int)out.size(); i++)
        out[i] = (char)tolower((unsigned char)out[i]);
    return out;
}

vector<string> TextUtil::split(const string &s, char delim)
{
    vector<string> parts;
    string cur;
    for (int i = 0; i < (int)s.size(); i++)
    {
        if (s[i] == delim)
        {
            parts.push_back(cur);
            cur.clear();
        }
        else
        {
            cur += s[i];
        }
    }
    parts.push_back(cur);
    return parts;
}

string TextUtil::join(const vector<string> &parts, const string &sep)
{
    string out;
    for (int i = 0; i < (int)parts.size(); i++)
    {
        if (i)
            out += sep;
        out += parts[i];
    }
    return out;
}

bool TextUtil::startsWith(const string &s, const string &prefix)
{
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

bool TextUtil::containsNoCase(const string &haystack, const string &needle)
{
    return lower(haystack).find(lower(needle)) != string::npos;
}

string TextUtil::truncate(const string &s, size_t maxChars)
{
    if (s.size() <= maxChars)
        return s;
    return s.substr(0, maxChars > 3 ? maxChars - 3 : maxChars) + "...";
}

static vector<string> tokensAfter(const string &text, char marker)
{
    vector<string> out;
    for (int i = 0; i < (int)text.size(); i++)
    {
        if (text[i] != marker)
            continue;
        int j = i + 1;
        string tag;
        while (j < (int)text.size() &&
               (isalnum((unsigned char)text[j]) || text[j] == '_'))
        {
            tag += (char)tolower((unsigned char)text[j]);
            ++j;
        }
        if (!tag.empty())
        {
            bool found = false;
            for (int k = 0; k < (int)out.size(); k++)
                if (out[k] == tag)
                {
                    found = true;
                    break;
                }
            if (!found)
                out.push_back(tag);
        }
        i = j - 1;
    }
    return out;
}

vector<string> TextUtil::hashtags(const string &text) { return tokensAfter(text, '#'); }
vector<string> TextUtil::mentions(const string &text) { return tokensAfter(text, '@'); }

bool TextUtil::isValidUsername(const string &name)
{
    if (name.size() < 3 || name.size() > 20)
        return false;
    for (int i = 0; i < (int)name.size(); i++)
    {
        char c = name[i];
        if (!(islower((unsigned char)c) || isdigit((unsigned char)c) || c == '_' || c == '.'))
            return false;
    }
    return true;
}

void TextUtil::popLastChar(string &s)
{
    if (s.empty())
        return;
    int i = (int)s.size() - 1;
    while (i > 0 && ((unsigned char)s[i] & 0xC0) == 0x80)
        --i;
    s.erase(i);
}

string TextUtil::codepointToUtf8(int cp)
{
    string out;
    if (cp < 0x80)
    {
        out += (char)cp;
    }
    else if (cp < 0x800)
    {
        out += (char)(0xC0 | (cp >> 6));
        out += (char)(0x80 | (cp & 0x3F));
    }
    else if (cp < 0x10000)
    {
        out += (char)(0xE0 | (cp >> 12));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    }
    else
    {
        out += (char)(0xF0 | (cp >> 18));
        out += (char)(0x80 | ((cp >> 12) & 0x3F));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    }
    return out;
}