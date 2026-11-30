/* The Linux port's stand-in for DirectX 9's <dsound.h> (see ../windows.h): the interfaces the audio headers keep
   pointers to, never defined, and DSCAPS, which CAEAudioHardware keeps by value. The port's audio goes through
   OpenAL (docs/linux-port.md); the units that call DirectSound are replaced, not compiled. */
#ifndef GTASA_LINUX_DSOUND_H
#define GTASA_LINUX_DSOUND_H
#include "../windows.h"
#include "../mmsystem.h"
typedef struct IDirectSound IDirectSound;
typedef struct IDirectSound8 IDirectSound8;
typedef struct IDirectSoundBuffer IDirectSoundBuffer;
typedef struct IDirectSoundBuffer8 IDirectSoundBuffer8;
typedef struct IDirectSound3DListener IDirectSound3DListener;
typedef struct IDirectSound3DBuffer IDirectSound3DBuffer;
typedef struct IKsPropertySet IKsPropertySet;
typedef struct IDirectSoundNotify IDirectSoundNotify;
typedef IDirectSound *LPDIRECTSOUND;
typedef IDirectSound8 *LPDIRECTSOUND8;
typedef IDirectSoundBuffer *LPDIRECTSOUNDBUFFER;
typedef IDirectSound3DListener *LPDIRECTSOUND3DLISTENER;
typedef IDirectSound3DBuffer *LPDIRECTSOUND3DBUFFER;
typedef struct _DSCAPS {
    DWORD dwSize, dwFlags, dwMinSecondarySampleRate, dwMaxSecondarySampleRate, dwPrimaryBuffers;
    DWORD dwMaxHwMixingAllBuffers, dwMaxHwMixingStaticBuffers, dwMaxHwMixingStreamingBuffers;
    DWORD dwFreeHwMixingAllBuffers, dwFreeHwMixingStaticBuffers, dwFreeHwMixingStreamingBuffers;
    DWORD dwMaxHw3DAllBuffers, dwMaxHw3DStaticBuffers, dwMaxHw3DStreamingBuffers;
    DWORD dwFreeHw3DAllBuffers, dwFreeHw3DStaticBuffers, dwFreeHw3DStreamingBuffers;
    DWORD dwTotalHwMemBytes, dwFreeHwMemBytes, dwMaxContigFreeHwMemBytes, dwUnlockTransferRateHwBuffers;
    DWORD dwPlayCpuOverheadSwBuffers, dwReserved1, dwReserved2;
} DSCAPS, *LPDSCAPS;
#endif
