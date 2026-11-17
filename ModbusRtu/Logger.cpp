#include <iostream>
#include "Logger.h"
#include "Utils.h"

LogCallback Logger::s_callback = nullptr;
void* Logger::s_context = nullptr;

int Logger::logLength = 0;
int Logger::debugFlags = 1;
std::string Logger::data = "";

void Logger::SetLogger(LogCallback callback, void* context)
{
    s_callback = callback;
    s_context = context;
}

void Logger::Log(const char* message)
{
    if (s_callback)
    {
        s_callback(message, s_context);
    }
    else
    {
        std::cerr << GetTimeStamp() + " - " + message << std::endl;
    }
}

void Logger::Log(const std::string& message)
{
    Log(message.c_str());
    data = "";
}

void Logger::Trouble(const std::string& message)
{
    if (debugFlags == dfDetails) // FIXIT: Use dfTrouble flag
        if (message.length() > 0)
            Log(message.c_str());
}
