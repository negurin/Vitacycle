#pragma once

#include <string>

typedef void (*LogCallback)(const char* message, void* context);

class Logger
{
public:
    static void SetLogger(LogCallback callback, void* context);

    static void Log(const char* message);
    static void Log(const std::string& message);
    static void Trouble(const std::string& message);

    static int logLength;
    static int debugFlags;

    static inline int maxLogLength = 2000;

private:
    static LogCallback s_callback;
    static void* s_context;

public:
    static int const dfDisable = 0; //
    static int const dfTrouble = 1; // DebugFlags - Trouble
    static int const dfSuccess = 2; // DebugFlags - Success
    static int const dfViewExp = 4; // DebugFlags - ViewExp
    static int const dfViewImp = 8; // DebugFlags - ViewImp
    static int const dfDetails = 16; // DefugFlags - Details

    static std::string data;
};
