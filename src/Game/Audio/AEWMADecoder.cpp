// PC only: the Windows Media decoder, for the user's tracks, through the Windows Media Format SDK's synchronous reader
// in wmvcore.dll, which is loaded when the tracks are. Android doesn't have it. Written from the asm.
#include <string.h>
// before windows.h, whose MoveMemory is a macro
#include "../RwStuff/MemoryMgr.h"
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"

// The Windows Media Format SDK's, as far as the decoder goes: the slots are the SDK's, in its order
typedef unsigned __int64 QWORD;

enum WMT_STREAM_SELECTION
{
    WMT_OFF = 0,
    WMT_CLEANPOINT_ONLY = 1,
    WMT_ON = 2
};

enum WMT_ATTR_DATATYPE
{
    WMT_TYPE_DWORD = 0,
    WMT_TYPE_STRING = 1,
    WMT_TYPE_BINARY = 2,
    WMT_TYPE_BOOL = 3,
    WMT_TYPE_QWORD = 4,
    WMT_TYPE_WORD = 5,
    WMT_TYPE_GUID = 6
};

struct WM_MEDIA_TYPE
{
    GUID majortype;
    GUID subtype;
    BOOL bFixedSizeSamples;
    BOOL bTemporalCompression;
    ULONG lSampleSize;
    GUID formattype;
    IUnknown *pUnk;
    ULONG cbFormat;
    BYTE *pbFormat;
};

struct INSSBuffer : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetLength(DWORD *pdwLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetLength(DWORD dwLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxLength(DWORD *pdwLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(BYTE **ppdwBuffer) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBufferAndLength(BYTE **ppdwBuffer, DWORD *pdwLength) = 0;
};

struct IWMMediaProps : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetType(GUID *pguidType) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMediaType(WM_MEDIA_TYPE *pType, DWORD *pcbType) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMediaType(WM_MEDIA_TYPE *pType) = 0;
};

struct IWMOutputMediaProps : public IWMMediaProps
{
    virtual HRESULT STDMETHODCALLTYPE GetStreamGroupName(WCHAR *pwszName, WORD *pcchName) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetConnectionName(WCHAR *pwszName, WORD *pcchName) = 0;
};

struct IWMStreamConfig : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetStreamType(GUID *pguidStreamType) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamNumber(WORD *pwStreamNum) = 0;
};

struct IWMProfile : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetVersion(DWORD *pdwVersion) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetName(WCHAR *pwszName, DWORD *pcchName) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetName(const WCHAR *pwszName) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDescription(WCHAR *pwszDescription, DWORD *pcchDescription) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDescription(const WCHAR *pwszDescription) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamCount(DWORD *pcStreams) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStream(DWORD dwStreamIndex, IWMStreamConfig **ppConfig) = 0;
};

struct IWMHeaderInfo3 : public IUnknown
{
    // IWMHeaderInfo's
    virtual HRESULT STDMETHODCALLTYPE GetAttributeCount(WORD wStreamNum, WORD *pcAttributes) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAttributeByIndex(WORD wIndex, WORD *pwStreamNum, WCHAR *pwszName,
                                                          WORD *pcchNameLen, WMT_ATTR_DATATYPE *pType, BYTE *pValue,
                                                          WORD *pcbLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAttributeByName(WORD *pwStreamNum, LPCWSTR pszName, WMT_ATTR_DATATYPE *pType,
                                                         BYTE *pValue, WORD *pcbLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetAttribute(WORD wStreamNum, LPCWSTR pszName, WMT_ATTR_DATATYPE Type,
                                                   const BYTE *pValue, WORD cbLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMarkerCount(WORD *pcMarkers) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMarker(WORD wIndex, WCHAR *pwszMarkerName, WORD *pcchMarkerNameLen,
                                                QWORD *pcnsMarkerTime) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddMarker(WCHAR *pwszMarkerName, QWORD cnsMarkerTime) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveMarker(WORD wIndex) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetScriptCount(WORD *pcScripts) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetScript(WORD wIndex, WCHAR *pwszType, WORD *pcchTypeLen, WCHAR *pwszCommand,
                                                WORD *pcchCommandLen, QWORD *pcnsScriptTime) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddScript(WCHAR *pwszType, WCHAR *pwszCommand, QWORD cnsScriptTime) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveScript(WORD wIndex) = 0;
    // IWMHeaderInfo2's
    virtual HRESULT STDMETHODCALLTYPE GetCodecInfoCount(DWORD *pcCodecInfos) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCodecInfo(DWORD wIndex, WORD *pcchName, WCHAR *pwszName,
                                                   WORD *pcchDescription, WCHAR *pwszDescription, int *pCodecType,
                                                   WORD *pcbCodecInfo, BYTE *pbCodecInfo) = 0;
    // IWMHeaderInfo3's
    virtual HRESULT STDMETHODCALLTYPE GetAttributeCountEx(WORD wStreamNum, WORD *pcAttributes) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAttributeIndices(WORD wStreamNum, LPCWSTR pwszName, WORD *pwLangIndex,
                                                          WORD *pwIndices, WORD *pwCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAttributeByIndexEx(WORD wStreamNum, WORD wIndex, LPWSTR pwszName,
                                                            WORD *pwNameLen, WMT_ATTR_DATATYPE *pType,
                                                            WORD *pwLangIndex, BYTE *pValue,
                                                            DWORD *pdwDataLength) = 0;
};

struct IWMSyncReader : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE Open(const WCHAR *pwszFilename) = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRange(QWORD cnsStartTime, LONGLONG cnsDuration) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRangeByFrame(WORD wStreamNum, QWORD qwFrameNumber,
                                                      LONGLONG cFramesToRead) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNextSample(WORD wStreamNum, INSSBuffer **ppSample, QWORD *pcnsSampleTime,
                                                    QWORD *pcnsDuration, DWORD *pdwFlags, DWORD *pdwOutputNum,
                                                    WORD *pwStreamNum) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetStreamsSelected(WORD cStreamCount, WORD *pwStreamNumbers,
                                                         WMT_STREAM_SELECTION *pSelections) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamSelected(WORD wStreamNum, WMT_STREAM_SELECTION *pSelection) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetReadStreamSamples(WORD wStreamNum, BOOL fCompressed) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetReadStreamSamples(WORD wStreamNum, BOOL *pfCompressed) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputSetting(DWORD dwOutputNum, LPCWSTR pszName, WMT_ATTR_DATATYPE *pType,
                                                       BYTE *pValue, WORD *pcbLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOutputSetting(DWORD dwOutputNum, LPCWSTR pszName, WMT_ATTR_DATATYPE Type,
                                                       const BYTE *pValue, WORD cbLength) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputCount(DWORD *pcOutputs) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputProps(DWORD dwOutputNum, IWMOutputMediaProps **ppOutput) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOutputProps(DWORD dwOutputNum, IWMOutputMediaProps *pOutput) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputFormatCount(DWORD dwOutputNumber, DWORD *pcFormats) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputFormat(DWORD dwOutputNumber, DWORD dwFormatNumber,
                                                      IWMOutputMediaProps **ppProps) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputNumberForStream(WORD wStreamNum, DWORD *pdwOutputNum) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamNumberForOutput(DWORD dwOutputNum, WORD *pwStreamNum) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxOutputSampleSize(DWORD dwOutput, DWORD *pcbMax) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxStreamSampleSize(WORD wStream, DWORD *pcbMax) = 0;
    virtual HRESULT STDMETHODCALLTYPE OpenStream(IStream *pStream) = 0;
};

extern "C" const IID IID_IWMProfile;
extern "C" const IID IID_IWMHeaderInfo3;
extern "C" const GUID WMMEDIATYPE_Audio;

typedef HRESULT(STDMETHODCALLTYPE *WMCreateSyncReaderFunc)(IUnknown *pUnkCert, DWORD dwRights,
                                                           IWMSyncReader **ppSyncReader);

HMODULE hWmvcore;
// wmvcore.dll's WMCreateSyncReader, once it's loaded
WMCreateSyncReaderFunc wmvcoreLoaded;

// 0x20038 bytes
class CAEWMADecoder : public CAEStreamingDecoder
{
    bool m_bInitialised;  // 0x08
    QWORD m_cnsSampleTime;  // 0x10: the last sample's
    QWORD m_cnsSampleDuration;  // 0x18
    uint8 m_Buffer[0x20000];  // 0x20: what was left of the last sample
    unsigned long m_nBufferedBytes;  // 0x20020
    WORD m_wAudioStreamNum;  // 0x20024
    long m_nSampleRate;  // 0x20028
    long m_nLengthMs;  // 0x2002c
    IWMSyncReader *m_pReader;  // 0x20030

    HRESULT GetAudioStreamNumber(IWMProfile *pProfile);

public:
    CAEWMADecoder(CAEDataStream *dataStream);
    virtual bool Initialise();
    virtual long FillBuffer(void *, unsigned long);
    virtual long GetStreamLengthMs();
    virtual long GetStreamPlayTimeMs();
    virtual void SetCursor(unsigned long);
    virtual long GetSampleRate();
    virtual ~CAEWMADecoder();
    virtual int GetStreamID();
};

CAEWMADecoder::CAEWMADecoder(CAEDataStream *dataStream) : CAEStreamingDecoder(dataStream)
{
    m_bInitialised = false;
    m_nBufferedBytes = 0;
}

int CAEWMADecoder::GetStreamID()
{
    return m_pStream->GetID();
}

CAEWMADecoder::~CAEWMADecoder()
{
    if (m_bInitialised)
    {
        m_pReader->Close();
        m_pReader->Release();
    }
}

#ifdef NONMATCHING
// (gp3e, 2026-11-12) Statement generators found nothing (84 normalised). Hand variants, up to three at a time: total as
// long, total += size / += m_nBufferedBytes in the arms, the two buffered-bytes tests nested in one if, a for loop, the
// arm's two stores swapped, size > total, the minimum in a local n, m_nBufferedBytes -= total: 83 at best, the second
// arm still laid out after the loop.
// With left computed before GetBufferAndLength the prologue and the loop's registers are the original's, but where the
// second branch sets total = size cl skips the loop and returns size at once, and lays that branch out after the
// loop; the original goes through the loop test (the total stays on the stack) and shares the m_nBufferedBytes store
// between the two branches. Tried: for (;;) with a break, the branches' statement orders, total's type and place,
// testing m_nBufferedBytes without > 0 (n5a)
// (blkord, 2026-11-15, #2564's block-order rule) The rule isn't what moves the second arm: in the reverse postorder an
// arm that reaches the loop comes before it, as the original's does. Ours goes after the loop only because the `ifc`
// pass already has `total = size` jumping straight to the exit (known retarget), so the arm reaches nothing but the
// return. That follows from the loop being rotated by then (opt dump: the `total < size` test at the top as a guard and
// again at the bottom), so the arms enter a guard nothing else reaches. The original's loop is NOT rotated: one test at
// 502880, the latch jumping back to it (through the 502877 reload of total), `continue` straight to it. Read in C2
// (loop_rotate 10784177): no rotation if the latch doesn't end in a plain jmp to the header, if the header's exit isn't
// at the parent level, if 107847ec vetoes the header (tuple kind 19 op 222, or kind 22 op 670), or, in 1078478d, when
// no tuple of the latch has flag 0x100 at +9 AND (every block between the header and the latch ends in a plain jmp, or
// the body is one block, or the block before the latch ends in a jcc leaving the loop). So the original's source
// should meet one of those. Not it: the loop as `while (total < size && SUCCEEDED(GetNextSample(...)))`, or the stream
// test as `if (m_wAudioStreamNum == wStreamNum) { ... }` round the body (both the same bytes as here).
long CAEWMADecoder::FillBuffer(void *pBuffer, unsigned long size)
{
    INSSBuffer *pSample = NULL;
    DWORD dwFlags = 0;
    DWORD dwOutputNum = 0;
    WORD wStreamNum = 0;
    DWORD cbSample = 0;
    unsigned long total = 0;
    BYTE *pSampleData = NULL;

    if (m_nBufferedBytes > 0 && m_nBufferedBytes < size)
    {
        memcpy(pBuffer, m_Buffer, m_nBufferedBytes);
        total = m_nBufferedBytes;
        m_nBufferedBytes = 0;
    }
    else if (m_nBufferedBytes > 0)
    {
        memcpy(pBuffer, m_Buffer, size);
        memcpy(m_Buffer, &m_Buffer[size], m_nBufferedBytes - size);
        total = size;
        m_nBufferedBytes -= size;
    }

    while (total < size)
    {
        if (FAILED(m_pReader->GetNextSample(m_wAudioStreamNum, &pSample, &m_cnsSampleTime, &m_cnsSampleDuration,
                                            &dwFlags, &dwOutputNum, &wStreamNum)))
            break;
        if (m_wAudioStreamNum != wStreamNum)
            continue;

        unsigned long left = size - total;
        pSample->GetBufferAndLength(&pSampleData, &cbSample);
        memcpy((uint8 *)pBuffer + total, pSampleData, cbSample < left ? cbSample : left);
        if (cbSample > left)
        {
            m_nBufferedBytes = cbSample - left;
            if (m_nBufferedBytes > sizeof(m_Buffer))
                m_nBufferedBytes = sizeof(m_Buffer);
            memcpy(m_Buffer, &pSampleData[left], m_nBufferedBytes);
        }
        else
            m_nBufferedBytes = 0;
        total += cbSample < left ? cbSample : left;
        pSample->Release();
    }
    return total;
}
#endif

// the SDK's samples' GetStreamNumbers, for the audio stream alone
HRESULT CAEWMADecoder::GetAudioStreamNumber(IWMProfile *pProfile)
{
    IWMStreamConfig *pStream = NULL;
    DWORD dwStreams = 0;
    GUID streamType;
    HRESULT hr;

    if (!pProfile)
        return E_INVALIDARG;

    hr = pProfile->GetStreamCount(&dwStreams);
    if (FAILED(hr))
        return hr;

    m_wAudioStreamNum = 0;
    for (DWORD i = 0; i < dwStreams; i++)
    {
        hr = pProfile->GetStream(i, &pStream);
        if (FAILED(hr))
            break;

        WORD wStreamNum = 0;
        hr = pStream->GetStreamNumber(&wStreamNum);
        if (FAILED(hr))
            break;
        hr = pStream->GetStreamType(&streamType);
        if (FAILED(hr))
            break;

        if (WMMEDIATYPE_Audio == streamType)
        {
            m_wAudioStreamNum = wStreamNum;
            break;
        }

        if (pStream)
            pStream->Release();
        pStream = NULL;
    }

    if (m_wAudioStreamNum == 0)
        hr = E_INVALIDARG;
    return hr;
}

long CAEWMADecoder::GetSampleRate()
{
    if (m_bInitialised)
        return m_nSampleRate;
    return -1;
}

long CAEWMADecoder::GetStreamLengthMs()
{
    if (m_bInitialised)
        return m_nLengthMs;
    return -1;
}

long CAEWMADecoder::GetStreamPlayTimeMs()
{
    if (m_bInitialised)
        return (m_cnsSampleTime + m_cnsSampleDuration) * 0.0001f;
    return -1;
}

void CAEWMADecoder::SetCursor(unsigned long ms)
{
    if (m_bInitialised)
        m_pReader->SetRange(ms * 10000, 0);
}

bool loadWmvcore()
{
    IWMSyncReader *pReader;

    if (wmvcoreLoaded)
        return true;

    hWmvcore = LoadLibraryA("wmvcore.dll");
    if (hWmvcore == INVALID_HANDLE_VALUE)
        return false;

    wmvcoreLoaded = (WMCreateSyncReaderFunc)GetProcAddress(hWmvcore, "WMCreateSyncReader");
    if (!wmvcoreLoaded)
    {
        FreeLibrary(hWmvcore);
        return false;
    }

    if (SUCCEEDED(wmvcoreLoaded(NULL, 0, &pReader)))
    {
        pReader->Release();
        return true;
    }
    wmvcoreLoaded = NULL;
    return false;
}

void unloadWmvcore()
{
    if (wmvcoreLoaded)
    {
        FreeLibrary(hWmvcore);
        wmvcoreLoaded = NULL;
    }
}

// WMCreateSyncReader through the loaded DLL; nothing calls it
HRESULT CreateSyncReader(IUnknown *pUnkCert, DWORD dwRights, IWMSyncReader **ppSyncReader)
{
    if (!wmvcoreLoaded)
        return E_UNEXPECTED;
    return wmvcoreLoaded(pUnkCert, dwRights, ppSyncReader);
}

bool CAEWMADecoder::Initialise()
{
    bool bResult = false;
    IWMProfile *pProfile = NULL;
    WMT_STREAM_SELECTION selection = WMT_ON;
    WMT_ATTR_DATATYPE type = WMT_TYPE_QWORD;
    DWORD dwOutputNum;
    IWMOutputMediaProps *pProps;
    DWORD cbMediaType;
    IWMHeaderInfo3 *pHeaderInfo;
    WORD wCount;
    DWORD cbDuration;
    QWORD cnsDuration;

    CoInitialize(NULL);
    if (wmvcoreLoaded && SUCCEEDED(wmvcoreLoaded(NULL, 0, &m_pReader)))
    {
        if (SUCCEEDED(m_pReader->OpenStream(m_pStream)))
        {
            if (SUCCEEDED(m_pReader->QueryInterface(IID_IWMProfile, (void **)&pProfile)))
            {
                HRESULT hr = GetAudioStreamNumber(pProfile);
                if (pProfile)
                    pProfile->Release();
                pProfile = NULL;
                if (SUCCEEDED(hr))
                {
                    m_pReader->SetStreamsSelected(1, &m_wAudioStreamNum, &selection);
                    m_pReader->SetReadStreamSamples(m_wAudioStreamNum, FALSE);
                    m_pReader->SetRange(0, 0);
                    m_pReader->GetOutputNumberForStream(m_wAudioStreamNum, &dwOutputNum);
                    if (SUCCEEDED(m_pReader->GetOutputProps(dwOutputNum, &pProps)))
                    {
                        pProps->GetMediaType(NULL, &cbMediaType);
                        WM_MEDIA_TYPE *pMediaType = (WM_MEDIA_TYPE *)CMemoryMgr::Malloc(cbMediaType, 0);
                        pProps->GetMediaType(pMediaType, &cbMediaType);
                        WAVEFORMATEX *pFormat = (WAVEFORMATEX *)pMediaType->pbFormat;
                        if (pFormat && pFormat->nChannels == 2 && pFormat->wBitsPerSample == 16)
                        {
                            m_nSampleRate = pFormat->nSamplesPerSec;
                            if (SUCCEEDED(m_pReader->QueryInterface(IID_IWMHeaderInfo3, (void **)&pHeaderInfo)))
                            {
                                cbDuration = sizeof(cnsDuration);
                                pHeaderInfo->GetAttributeIndices(0, L"Duration", NULL, NULL, &wCount);
                                WORD *pIndices = (WORD *)operator new(wCount * sizeof(WORD));
                                pHeaderInfo->GetAttributeIndices(0, L"Duration", NULL, pIndices, &wCount);
                                pHeaderInfo->GetAttributeByIndexEx(0, pIndices[0], NULL, &wCount, &type, NULL,
                                                                   (BYTE *)&cnsDuration, &cbDuration);
                                m_nLengthMs = (LONGLONG)cnsDuration / 10000;
                                operator delete(pIndices);
                                pHeaderInfo->Release();
                                m_bInitialised = true;
                                if (GetStreamLengthMs() >= 7000)
                                    bResult = true;
                            }
                        }
                        CMemoryMgr::Free(pMediaType);
                    }
                    pProps->Release();
                }
            }
        }
        else
        {
            if (m_pReader)
                m_pReader->Release();
            m_pReader = NULL;
        }
    }
    m_bInitialised = bResult;
    return bResult;
}

// nothing calls it
void __stdcall Func502ee0(int, int)
{
}
