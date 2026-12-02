#pragma once
#include <iostream>
#include <string>
#include <cstdio>
#include <windows.h>

#include "Input.h"
#include "Player.h"
#include "SaveFile.h"
#include "SaveHistory.h"

using std::cin;
using std::cout;
using std::string;

class GameSaveManager
{
private:
    enum Menu 
    {
        EXIT, CREATE, SAVE, LOAD, SHOW_PLAYER, SHOW_INFO, SHOW_HISTORY,
        START_UPDATE, STOP_UPDATE, SHOW_STATUS
    };

    enum SaveAction { ACT_SAVE, ACT_QUIT, ACT_WAIT };

    Player player{};    bool hasPlayer = false;

    SaveFile saveFile{ "player.sav" };
    SaveHistory history{ "save_history.log" };

    CRITICAL_SECTION playerCs;
    CRITICAL_SECTION fileCs;
    CRITICAL_SECTION stateCs;
    
    HANDLE hSaveEvent = NULL;    
    HANDLE hStopUpdate = NULL;
    HANDLE hUpdateThread = NULL;
    HANDLE hSaveThread = NULL;

    int  pendingSaves = 0;    bool stopSave = false;    bool saveBusy = false;

    void PrintMenu() const
    {
        cout
            << "================================\n"
            << " MULTITHREAD GAME SAVE MANAGER\n"
            << "================================\n"
            << "1. Create Player\n"
            << "2. Save Player\n"
            << "3. Load Player\n"
            << "4. Show Player\n"
            << "5. Show Save Information\n"
            << "6. Show Save History\n"
            << "7. Start Auto Update\n"
            << "8. Stop Auto Update\n"
            << "9. Show Thread Status\n"
            << "0. Exit\n"
            << "================================\n";
    }

    bool RequirePlayer() const
    {
        if (!hasPlayer)
        {
            cout << "ERROR : No player data. Create or load first.\n";
        }
        return hasPlayer;
    }

    Player CopyPlayer()
    {
        Player copy{};
        EnterCriticalSection(&playerCs);
        copy = player;
        LeaveCriticalSection(&playerCs);
        return copy;
    }

    void CreatePlayer()
    {
        string name = Input::get_text("Player Name : ", 29);
        if (name.empty())
        {
            cout << "ERROR : Name must be 1~29 characters.\n"; return;
        }

        int level = Input::get_number("Level : ");
        int hp = Input::get_number("HP : ");
        int gold = Input::get_number("Gold : ");
        if (level == -1 || hp == -1 || gold == -1)
        {
            cout << "ERROR : Invalid number.\n"; return;
        }

        Player temp{};
        temp.set(name, level, hp, gold);

        EnterCriticalSection(&playerCs);
        player = temp;
        LeaveCriticalSection(&playerCs);

        hasPlayer = true;
        cout << "[MAIN] Player created.\n";
    }

    void SavePlayer()
    {
        if (!RequirePlayer()) return;

        EnterCriticalSection(&stateCs);
        pendingSaves++;   LeaveCriticalSection(&stateCs);
        SetEvent(hSaveEvent);
        cout << "[MAIN] Save requested.\n";
    }

    void LoadPlayer()
    {
        Player temp{};
        EnterCriticalSection(&fileCs);
        bool ok = saveFile.Load(temp);
        LeaveCriticalSection(&fileCs);
        if (!ok) { return; }
        EnterCriticalSection(&playerCs);
        player = temp;
        LeaveCriticalSection(&playerCs);
        hasPlayer = true;

        EnterCriticalSection(&fileCs);
        bool logged = history.Add("LOAD", temp);
        LeaveCriticalSection(&fileCs);

        if (logged) cout << "[MAIN] Loaded.\n";
        else cout << "WARNING : Loaded, but history was not written.\n";
    }

    void ShowPlayer()
    {
        if (!RequirePlayer()) return;
        Player copy = CopyPlayer();
        copy.show();
    }

    void ShowInfo()
    {
        EnterCriticalSection(&fileCs);
        saveFile.ShowInfo();
        LeaveCriticalSection(&fileCs);
    }

    void ShowHistory()
    {
        cout << "0.All 1.SAVE only 2.LOAD only\n";
        int filter = Input::get_number("Select : ");
        if (filter < 0 || filter > 2) { cout << "ERROR : Invalid choice.\n"; return; }

        const char* keyword = "";
        if (filter == 1) keyword = "SAVE";
        else if (filter == 2) keyword = "LOAD";

        EnterCriticalSection(&fileCs);
        history.Show(keyword);
        LeaveCriticalSection(&fileCs);
    }

    static DWORD WINAPI UpdateThreadMain(LPVOID arg)
    {
        GameSaveManager* self = (GameSaveManager*)arg;
        self->UpdateLoop();
        return 0;
    }

    void UpdateLoop()
    {
        while (WaitForSingleObject(hStopUpdate, 1000) == WAIT_TIMEOUT)
        {
            int hp, gold;
            EnterCriticalSection(&playerCs);
            player.gold += 10;
            player.hp -= 5;
            if (player.hp < 0) player.hp = 0;
            hp = player.hp;       gold = player.gold;
            LeaveCriticalSection(&playerCs);
            printf("[UPDATE] HP=%d, Gold=%d\n", hp, gold);
        }
    }

    void StartUpdate()
    {
        if (!RequirePlayer()) return;
        if (hUpdateThread != NULL)
        {cout << "ERROR : Auto update is already running.\n"; return;}

        ResetEvent(hStopUpdate);
        hUpdateThread = CreateThread(NULL, 0, UpdateThreadMain, this, 0, NULL);
        if (hUpdateThread == NULL)
        {cout << "ERROR : Cannot create update thread.\n"; return;}
        cout << "[MAIN] Auto update started.\n";
    }

    bool StopUpdateThread()
    {
        if (hUpdateThread == NULL) return false;
        SetEvent(hStopUpdate); 
        WaitForSingleObject(hUpdateThread, INFINITE);
        CloseHandle(hUpdateThread);
        hUpdateThread = NULL;
        return true;
    }

    void StopUpdate()
    {
        if (StopUpdateThread()) cout << "[MAIN] Auto update stopped.\n";
        else cout << "ERROR : Auto update is not running.\n";
    }

    static DWORD WINAPI SaveThreadMain(LPVOID arg)
    {
        GameSaveManager* self = (GameSaveManager*)arg;
        self->SaveLoop();
        return 0;
    }

    SaveAction NextSaveAction()
    {
        SaveAction act;
        EnterCriticalSection(&stateCs);
        if (pendingSaves > 0) { pendingSaves--; saveBusy = true; act = ACT_SAVE; }
        else if (stopSave) { saveBusy = false; act = ACT_QUIT; }
        else { saveBusy = false; act = ACT_WAIT; }
        LeaveCriticalSection(&stateCs);
        return act;
    }

    void SaveLoop()
    {
        while (true)
        {
            SaveAction act = NextSaveAction();

            if (act == ACT_SAVE){DoSave();}
            else if (act == ACT_QUIT){break;}
            else
            {   
                WaitForSingleObject(hSaveEvent, INFINITE);
                printf("[SAVE THREAD] Save Event Received\n");
            }
        }
    }

    void DoSave()
    {
        Player copy = CopyPlayer();
        EnterCriticalSection(&fileCs);
        bool ok = saveFile.Save(copy);
        bool logged = ok && history.Add("SAVE", copy);
        LeaveCriticalSection(&fileCs);
        if (!ok) printf("[SAVE THREAD] Save failed\n");
        else if (!logged) printf("[SAVE THREAD] Player saved, but history was not written\n");
        else printf("[SAVE THREAD] Player saved successfully\n");
    }

    void ShowStatus()
    {
        int pending; bool busy;
        EnterCriticalSection(&stateCs);
        pending = pendingSaves;
        busy = saveBusy;
        LeaveCriticalSection(&stateCs);

        cout << "[MAIN]        running\n"
            << "[UPDATE]      " << (hUpdateThread != NULL ? "running" : "stopped") << '\n'
            << "[SAVE THREAD] " << (busy ? "saving" : "waiting")
            << " (pending requests: " << pending << ")\n";
    }

    void Shutdown()
    {
        StopUpdateThread();
        EnterCriticalSection(&stateCs);
        stopSave = true;
        LeaveCriticalSection(&stateCs);
        SetEvent(hSaveEvent);
        WaitForSingleObject(hSaveThread, INFINITE);
        CloseHandle(hSaveThread);
        hSaveThread = NULL;
        printf("[MAIN] All threads terminated safely.\n");
    }

    void Execute(int choice)
    {
        switch (choice)
        {
        case CREATE:       CreatePlayer(); break;
        case SAVE:         SavePlayer(); break;
        case LOAD:         LoadPlayer(); break;
        case SHOW_PLAYER:  ShowPlayer(); break;
        case SHOW_INFO:    ShowInfo(); break;
        case SHOW_HISTORY: ShowHistory(); break;
        case START_UPDATE: StartUpdate(); break;
        case STOP_UPDATE:  StopUpdate(); break;
        case SHOW_STATUS:  ShowStatus(); break;
        default: cout << "ERROR : Invalid menu.\n";
        }
    }

public:
    GameSaveManager()
    {
        InitializeCriticalSection(&playerCs);
        InitializeCriticalSection(&fileCs);
        InitializeCriticalSection(&stateCs);
        hSaveEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
        hStopUpdate = CreateEvent(NULL, TRUE, FALSE, NULL);
    }

    ~GameSaveManager()
    {
        if (hSaveEvent != NULL) CloseHandle(hSaveEvent);
        if (hStopUpdate != NULL) CloseHandle(hStopUpdate);
        DeleteCriticalSection(&playerCs);
        DeleteCriticalSection(&fileCs);
        DeleteCriticalSection(&stateCs);
    }

    GameSaveManager(const GameSaveManager&) = delete;
    GameSaveManager& operator=(const GameSaveManager&) = delete;

    void Run()
    {
        if (hSaveEvent == NULL || hStopUpdate == NULL)
        {cout << "ERROR : Cannot create event.\n"; return;}
        hSaveThread = CreateThread(NULL, 0, SaveThreadMain, this, 0, NULL);
        if (hSaveThread == NULL)
        {cout << "ERROR : Cannot create save thread.\n"; return;}

        while (true)
        {
            PrintMenu();
            int choice = Input::get_number("Select : ");
            if (choice == EXIT) { break; }
            Execute(choice); cout << '\n';
        }

        Shutdown();
    }
};
