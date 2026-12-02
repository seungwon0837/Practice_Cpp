#pragma once
#include "Time_Utility.h"
#include "Player.h"

class SaveHistory
{
private:
    string path;

public:
    SaveHistory(const string& filePath) : path(filePath) {}

    bool Add(const string& type, const Player& p) const
    {
        FILE* fp = nullptr;
        // When a request to open in append mode fails
        if (fopen_s(&fp, path.c_str(), "a") != 0) { return false; }

        string time_str = TimeToString(time(nullptr));

        // number of characters written
        // https://cplusplus.com/reference/cstdio/fprintf/
        // read width description
        int written = fprintf(fp, "[%s] %s %s Level=%d\n",
        time_str.c_str(), type.c_str(), p.name, p.level);

        bool ok = (written >= 0);
        if (fclose(fp) != 0) { ok = false; }
        return ok;
    }

    void Show(const string& keyword) const
    {
        FILE* fp = nullptr;
        if (fopen_s(&fp, path.c_str(), "r") != 0)
        {
            cout << "ERROR : History file does not exist.\n"; return;
        }
        string pattern = "] " + keyword + " ";

        char line[256];
        int count = 0;
        while (fgets(line, sizeof(line), fp))
        {
            if (!keyword.empty() && strstr(line, pattern.c_str()) == nullptr) { continue; }
            cout << line; count++;
        }
        if (ferror(fp)) { cout << "ERROR : Read failed.\n"; }
        fclose(fp);

        if (count == 0) { cout << "(no records)\n"; }
    }
};
