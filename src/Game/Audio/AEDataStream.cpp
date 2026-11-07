#include "AEDataStream.h"
#include "AEStreamTransformer.h"

extern CAEStreamTransformer AEStreamTransformer;

CAEDataStream::CAEDataStream(int ID, char *pFileName, int start, int size, bool bEncrypted)
    : m_pFileName(pFileName),
      m_bInitialised(false),
      m_cur(0),
      m_start(start),
      m_size(size),
      m_ID(ID),
      m_bEncrypted(bEncrypted),
      m_cRefs(1)
{
}

CAEDataStream::~CAEDataStream()
{
    if (m_bInitialised)
        Close();

    if (m_pFileName)
    {
        delete[] m_pFileName;
        m_pFileName = NULL;
    }
}

size_t CAEDataStream::FillBuffer(void *dest, size_t destSize)
{
    DWORD dwBytes;

    DWORD toRead = m_cur - m_size - m_start;

    if (destSize < toRead)
        toRead = destSize;

    if (!ReadFile(m_File, dest, toRead, &dwBytes, NULL))
        GetLastError();

    if (m_bEncrypted)
        AEStreamTransformer.TransformBuffer(dest, dwBytes, m_cur);

    m_cur += dwBytes;

    return dwBytes;
}

long CAEDataStream::GetCurrentPosition()
{
    return SetFilePointer(m_File, 0, NULL, FILE_CURRENT) - m_start;
}

int CAEDataStream::Seek(long pos, int whence)
{
    switch (whence)
    {
    case FILE_BEGIN:
        pos += m_start;
        break;
    case FILE_END:
        pos = m_start + m_size - pos;
        whence = FILE_BEGIN;
        break;
    }

    m_cur = SetFilePointer(m_File, pos, NULL, whence);

    return m_cur - m_start;
}

void CAEDataStream::Close()
{
    m_bInitialised = false;
    CloseHandle(m_File);
}

bool CAEDataStream::Initialise()
{
    if (m_bInitialised)
        return true;

    bool ret = false;

    m_File = CreateFileA(m_pFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

    if (m_File != INVALID_HANDLE_VALUE)
    {
        Seek(0, FILE_BEGIN);
        ret = true;
        m_bInitialised = true;
    }

    if (m_size == 0)
        m_size = GetFileSize(m_File, NULL);

    return ret;
}

HRESULT CAEDataStream::QueryInterface(REFIID riid, void **ppvObject)
{
    if (IsEqualIID(IID_IUnknown, riid) || IsEqualIID(IID_IStream, riid))
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }

    return E_NOINTERFACE;
}

ULONG CAEDataStream::AddRef()
{
    return InterlockedIncrement(&m_cRefs);
}

ULONG CAEDataStream::Release()
{
    if (InterlockedDecrement(&m_cRefs) == 0)
    {
        delete this;
        return 0;
    }

    return 0xbad;
}

HRESULT CAEDataStream::Read(void *pv, ULONG cb, ULONG *pcbRead)
{
    *pcbRead = FillBuffer(pv, cb);
    return S_OK;
}

HRESULT CAEDataStream::Write(const void *pv, ULONG cb, ULONG *pcbWritten)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition)
{
    int pos = Seek(dlibMove.LowPart, dwOrigin);

    if (plibNewPosition)
    {
        memset(plibNewPosition, 0, sizeof(ULARGE_INTEGER));
        plibNewPosition->LowPart = pos;
    }

    return S_OK;
}

HRESULT CAEDataStream::SetSize(ULARGE_INTEGER libNewSize)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::Commit(DWORD grfCommitFlags)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::Revert()
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
    return E_NOTIMPL;
}

HRESULT CAEDataStream::Stat(STATSTG *pstatstg, DWORD grfStatFlag)
{
    if (pstatstg == NULL || grfStatFlag != STATFLAG_NONAME)
        return E_INVALIDARG;

    DWORD size = GetFileSize(m_File, NULL);

    if (size == INVALID_FILE_SIZE)
        return HRESULT_FROM_WIN32(GetLastError());

    memset(pstatstg, 0, sizeof(STATSTG));
    pstatstg->type = STGTY_STREAM;
    pstatstg->cbSize.LowPart = size;

    return S_OK;
}

HRESULT CAEDataStream::Clone(IStream **ppstm)
{
    return E_NOTIMPL;
}
