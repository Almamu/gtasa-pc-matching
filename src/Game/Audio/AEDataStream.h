#pragma once

#include <stddef.h>

class CAEDataStream
{
    char m_pad[0x1c];
    int m_ID;

public:
    ~CAEDataStream();
    size_t FillBuffer(void *dest, size_t destSize);
    long GetCurrentPosition();
    int Seek(long pos, int whence);
    bool Initialise();
    int GetID() { return m_ID; }
};
