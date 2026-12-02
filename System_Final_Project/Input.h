#pragma once
#include <iostream>
#include <string>

using std::string;
using std::cin;
using std::cout;


class Input 
{
public:
    static string get_text(const string& prompt, size_t maxLen)
    {
        string line;
        cout << prompt;
        std::getline(cin, line); // input until enter key
        if (line.empty() || line.size() > maxLen) return "";
        return line;
    }

    static int get_number(const std::string& prompt)
    {
        string line;
        cout << prompt;
        std::getline(cin, line);

        try
        {
            size_t idx = 0;                         // size of string stoi read
            int value = std::stoi(line, &idx);      // stoi : string to int, reads leding digits only.
            if (idx != line.size() || value < 0) { return -1; }
            return value;
        }
        catch (...) { return -1; }
    }
};