#pragma once
#include <iostream>
#include <cstring>

using std::cout;
using std::string;

struct Player
{
    char name[30];
    int level, hp, gold;

    void set(const string& n, int lv, int h, int g)
    {
        memset(this, 0, sizeof(Player));    
        // 30 + 12 + (+ 2) = 44 -> Why?
        // A: for integer allignment
        
        const char* p = n.c_str();            
        // string -> const char* 
        
        strcpy_s(name, sizeof(name), p);
        
        level = lv; hp = h; gold = g;
    }

    void show() const
    {
        cout << "Player Name : " << name << '\n'
        << "Level : " << level << '\n'
        << "HP : " << hp << '\n'
        << "Gold : " << gold << '\n';
    }
};
