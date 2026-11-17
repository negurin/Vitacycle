#pragma once

#include <Windows.h>
#include <string>

std::string GetTimeStamp();
DWORD StringToDword(const std::string& str);
std::string ShowLastError();
