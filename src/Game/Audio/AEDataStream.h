#pragma once

#include <stddef.h>
#include <windows.h>

// PC's is an IStream, for the DirectShow decoders, with a Win32 file: 0x28 bytes, with what Android has at m_pHeader not here
class CAEDataStream : public IStream
{
    HANDLE m_File;  // 0x04
    char *m_pFileName;  // 0x08
    bool m_bInitialised;  // 0x0c
    unsigned int m_cur;  // 0x10
    unsigned int m_start;  // 0x14
    unsigned int m_size;  // 0x18

public:
    // public, which Android's isn't: the decoders' GetStreamID read it themselves, as the original has no copy of
    // GetID (each call would leave one)
    int m_ID;  // 0x1c

private:
    bool m_bEncrypted;  // 0x20
    long m_cRefs;  // 0x24

public:
    CAEDataStream(int ID, char *pFileName, int start, int size, bool bEncrypted);
    ~CAEDataStream();
    size_t FillBuffer(void *dest, size_t destSize);
    long GetCurrentPosition();
    int Seek(long pos, int whence);
    void Close();
    bool Initialise();
    int GetID() { return m_ID; }
    // libGTASA's DWARF declares this (AEDataStream.h:43); no libGTASA unit defines it
    void SetStartOffset(unsigned long);

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject);
    ULONG STDMETHODCALLTYPE AddRef();
    ULONG STDMETHODCALLTYPE Release();
    HRESULT STDMETHODCALLTYPE Read(void *pv, ULONG cb, ULONG *pcbRead);
    HRESULT STDMETHODCALLTYPE Write(const void *pv, ULONG cb, ULONG *pcbWritten);
    HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition);
    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER libNewSize);
    HRESULT STDMETHODCALLTYPE CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten);
    HRESULT STDMETHODCALLTYPE Commit(DWORD grfCommitFlags);
    HRESULT STDMETHODCALLTYPE Revert();
    HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
    HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
    HRESULT STDMETHODCALLTYPE Stat(STATSTG *pstatstg, DWORD grfStatFlag);
    HRESULT STDMETHODCALLTYPE Clone(IStream **ppstm);
};
