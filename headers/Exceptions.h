#pragma once
#include "Global.h"

// For file I/O errors
class FileException
{
private:
    string message;
public:
    FileException(string msg) : message(msg) {}
    string getMessage() const
    {
        return message;
    }
};

// For general game logic errors
class GameException
{
private:
    string message;
public:
    GameException(string msg) : message(msg) {}
    string getMessage() const
    {
        return message;
    }
};