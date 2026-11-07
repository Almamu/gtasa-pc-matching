#pragma once

#include <stddef.h>

class CAEDataStream
{
    char m_pad[0x1c];
    int m_ID;
    char m_pad2[8];

public:
    CAEDataStream(int ID, char *pFileName, int start, int size, bool bEncrypted);
    ~CAEDataStream();
    size_t FillBuffer(void *dest, size_t destSize);
    long GetCurrentPosition();
    int Seek(long pos, int whence);
    bool Initialise();
    int GetID() { return m_ID; }
};
