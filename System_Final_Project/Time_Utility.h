#pragma once
#include <iostream>
#include <string>
#include <ctime>

std::string TimeToString(time_t t)
{
    tm local{}; 
    localtime_s(&local, &t); 
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &local);
    return buf;
}

// Copied from the lecture materials. 