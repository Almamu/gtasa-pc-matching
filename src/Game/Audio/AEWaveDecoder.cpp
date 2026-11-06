#include "AEWaveDecoder.h"
#include <stdio.h>

CAEWaveDecoder::CAEWaveDecoder(CAEDataStream *dataStream)
    : CAEStreamingDecoder(dataStream)
{
    m_bInitialised = false;
    m_pStream = dataStream;
}

CAEWaveDecoder::~CAEWaveDecoder()
{
}

long int CAEWaveDecoder::FillBuffer(void *dest, long unsigned int destSize)
{
    return m_pStream->FillBuffer(dest, destSize);
}

bool CAEWaveDecoder::Initialise()
{
    m_bInitialised = false;

    unsigned int read = m_pStream->FillBuffer(&m_header, sizeof(WaveHeader));

    if (read == sizeof(WaveHeader))
    {
        if (m_header.BitsPerSample == 16 && m_header.wChnls == 2)
        {
            m_bInitialised = true;

            if (GetStreamLengthMs() < 7000)
                m_bInitialised = false;
        }
    }

    return m_bInitialised;
}

long int CAEWaveDecoder::GetSampleRate()
{
    if (m_bInitialised)
        return m_header.dwSRate;

    return -1;
}

long int CAEWaveDecoder::GetStreamLengthMs()
{
    if (m_bInitialised)
        return (long int)((float)m_header.dwDataSize / (float)(m_header.dwSRate * 4) * 1000.0f);

    return -1;
}

long int CAEWaveDecoder::GetStreamPlayTimeMs()
{
    if (m_bInitialised)
        return (long int)((float)(m_pStream->GetCurrentPosition() - sizeof(WaveHeader)) /
                          (float)(m_header.dwSRate * 4) * 1000.0f);

    return -1;
}

void CAEWaveDecoder::SetCursor(long unsigned int ms)
{
    if (m_bInitialised)
    {
        // FAKEMATCH (#410): Android has no such local, but the original reuses ms's stack slot and this gets that
        float secs = (float)ms / 1000.0f;
        long int pos = (long int)(secs * (float)(m_header.dwSRate * 4) + sizeof(WaveHeader));
        pos += pos % 2;

        m_pStream->Seek(pos, SEEK_SET);
    }
}
