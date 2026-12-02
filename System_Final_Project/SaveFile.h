#pragma once
#include <sys/types.h>
#include <sys/stat.h>
#include <windows.h>

#include "Player.h"
#include "Time_Utility.h"

class SaveFile
{
private:
    string path;

    void PrintOpenError(errno_t e) const
    {
        if (e == ENOENT) { cout << "ERROR : Save file does not exist.\n"; }
        else {cout << "ERROR : Cannot open save file.\n";}
    }

public:
    SaveFile(const string& filePath) : path(filePath) {}

    bool Save(const Player& p) const
    {
        FILE* fp = nullptr;
        errno_t err = fopen_s(&fp, path.c_str(), "wb");
        // fopen_s returns an error code.

        if (err != 0)
        {
            cout << "ERROR : Cannot open save file.\n";
            return false;
        }

        bool ok = fwrite(&p, sizeof(Player), 1, fp);
        // only 1 item is written, 
        // return value of 1 on success and 0 on failure.

        if (!ok) { cout << "ERROR : Write failed.\n"; }

        if (fclose(fp) != 0)
        {
            cout << "ERROR : Close failed. Data may not be saved.\n";
            ok = false;
        }

        return ok;
    }

    bool Load(Player& current) const
    {
        FILE* fp = nullptr;
        errno_t err = fopen_s(&fp, path.c_str(), "rb");
        if (err != 0)
        {
            PrintOpenError(err);
            return false;
        }

        Player temp{};  // initialized to all zeros

        bool ok = fread(&temp, sizeof(Player), 1, fp);
        if (!ok)
        {
            if (feof(fp)) { cout << "ERROR : Save file is too short.\n"; }  // End early
            else { cout << "ERROR : Read failed.\n"; }  // Not end of file, but failed
        }

        if (fclose(fp) != 0) {cout << "WARNING : Close failed.\n";}
        if (!ok) { return false; }

        size_t len = strnlen_s(temp.name, sizeof(temp.name)); 
        // used strnlen_s instead of strlen. to limit length

        if (len == 0 || len == sizeof(temp.name)) // 30 is not allowed if it has null.
        {
            cout << "ERROR : Save file is corrupted.\n";
            return false;
        }

        current = temp;
        return true;
    }

    void ShowInfo() const
    {
        struct _stat st; // information of file
        if (_stat(path.c_str(), &st) != 0)  // name not found.
        {
            cout << "ERROR : Cannot read save file information.\n";
            return;
        }

        char current_dir[MAX_PATH]; // current working directory
        DWORD len = GetCurrentDirectoryA(MAX_PATH, current_dir);    // Unsigned long
        if (len > 0 && len < MAX_PATH)
        {cout << "Directory : " << current_dir << '\n';}

     
        cout << "Save File : " << path << '\n'
            << "Save Time : " << TimeToString(st.st_mtime) << '\n'  //"Last modified
            << "File Size : " << st.st_size << " bytes\n";
    }
};