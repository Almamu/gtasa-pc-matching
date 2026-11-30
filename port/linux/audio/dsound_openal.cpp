// The DirectSound 8 subset PC's audio device units call (include/prerelease/dsound.h), on OpenAL Soft, so that
// AEAudioHardwarePC, AEAudioChannel, AEStaticChannel_PC, AEStreamingChannel and AESmoothFadeThread run as PC's code:
// PC's channel count, sample rates, volumes, fades, stream slots and play times (docs/linux-port.md#audio).
//
// A secondary buffer is an OpenAL source playing a callback buffer (AL_SOFT_callback_buffer) that reads the buffer's
// memory at its play cursor, so the units' Lock/Unlock, GetCurrentPosition and SetCurrentPosition keep DirectSound's
// meaning: a ring the streaming channel refills behind the cursor, a static sound's copies of its loop. As Android's
// OALSource stands where PC has an IDirectSoundBuffer (AESmoothFadeThread.h), the mapping is Android's OALManagement's:
// one source per buffer, the volume in decibels made a gain, the listener at the origin; with PC's numbers: a 48000 Hz
// device (InitialisePrimaryBuffer's primary format), a listener gain of 1 (Android's 0.5 and 22050 Hz are its own,
// docs items 40-41), no HRTF (item 45), and DirectSound's software mixing (no free hardware 3D buffers, so
// CAEAudioHardware::Initialise makes PC's 48 software channels and 30/28 ms fades, item 42).
//
// Not here yet: EAX (IKsPropertySet is refused, so InitialiseEAX leaves m_nDA8 at 2 and the reverb is off: #4455) and
// the radio's bass EQ (SetFX is refused, so CAEStreamingChannel::InitialiseEQ fails and SetBassEQ does nothing).
#include <prerelease/dsound.h>

#include <AL/al.h>
#include <AL/alc.h>
#include <AL/alext.h>

#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// the GUIDs the units name (the SDK's values: dsound.h, and eax.h's for EAX 4.0)
extern "C" {
extern const GUID GUID_NULL = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
extern const GUID IID_IDirectSound3DListener = {0x279AFA84, 0x4981, 0x11CE, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};
extern const GUID IID_IDirectSound3DBuffer = {0x279AFA86, 0x4981, 0x11CE, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};
extern const GUID IID_IKsPropertySet = {0x31efac30, 0x515c, 0x11d0, {0xa9, 0xaa, 0x00, 0xaa, 0x00, 0x61, 0xbe, 0x93}};
extern const GUID IID_IDirectSoundFXParamEq = {0xc03ca9fe, 0xfe90, 0x4204, {0x80, 0x78, 0x82, 0x33, 0x4c, 0xd1, 0x77, 0xda}};
extern const GUID GUID_DSFX_STANDARD_PARAMEQ = {0x120ced89, 0x3bf4, 0x4173, {0xa1, 0x32, 0x3c, 0xb4, 0x06, 0xcf, 0x32, 0x31}};
extern const GUID GUID_All_Objects = {0xaa114de5, 0xc262, 0x4169, {0xa1, 0xc8, 0x23, 0xd6, 0x98, 0xcc, 0x73, 0xb5}};
extern const GUID EAXPROPERTYID_EAX40_Context = {0x1d4870ad, 0x0def, 0x43c0, {0xa4, 0x0c, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42}};
extern const GUID EAXPROPERTYID_EAX40_FXSlot0 = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x04, 0x54, 0x69}};
extern const GUID EAXPROPERTYID_EAX40_Source = {0x1b86b823, 0x22df, 0x4eae, {0x8b, 0x3c, 0x12, 0x78, 0xce, 0x54, 0x42, 0x27}};
}

namespace {

LPALBUFFERCALLBACKSOFT pAlBufferCallbackSOFT;
bool traceAudio;

// DirectSound is left-handed and OpenAL right-handed: z changes sign
inline void ToOpenAL(float &z) { z = -z; }

// hundredths of a decibel (DSBVOLUME_MIN is silence) as OpenAL's linear gain
float GainFromVolume(LONG volume)
{
    if (volume <= DSBVOLUME_MIN)
        return 0.0f;
    if (volume >= DSBVOLUME_MAX)
        return 1.0f;
    return powf(10.0f, (float)volume / 2000.0f);
}

class Listener : public IDirectSound3DListener
{
    volatile LONG refs;

public:
    Listener() : refs(1) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **object)
    {
        *object = NULL;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() { return __atomic_add_fetch(&refs, 1, __ATOMIC_ACQ_REL); }
    ULONG STDMETHODCALLTYPE Release()
    {
        ULONG left = __atomic_sub_fetch(&refs, 1, __ATOMIC_ACQ_REL);
        if (left == 0)
            delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD)
    {
        ToOpenAL(z);
        alListener3f(AL_POSITION, x, y, z);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetOrientation(D3DVALUE frontX, D3DVALUE frontY, D3DVALUE frontZ, D3DVALUE topX,
                                             D3DVALUE topY, D3DVALUE topZ, DWORD)
    {
        ToOpenAL(frontZ);
        ToOpenAL(topZ);
        ALfloat orientation[6] = {frontX, frontY, frontZ, topX, topY, topZ};
        alListenerfv(AL_ORIENTATION, orientation);
        return DS_OK;
    }
    // PC sets 0: the game rolls the sounds off itself (CAESound's volumes), so the sources keep their gain at any
    // distance, as with OpenAL's AL_NONE
    HRESULT STDMETHODCALLTYPE SetRolloffFactor(D3DVALUE factor, DWORD)
    {
        alDistanceModel(factor == 0.0f ? AL_NONE : AL_INVERSE_DISTANCE_CLAMPED);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDopplerFactor(D3DVALUE factor, DWORD)
    {
        alDopplerFactor(factor);
        return DS_OK;
    }
    // the settings were applied as they came: deferring them would only hold back a frame's positions
    HRESULT STDMETHODCALLTYPE CommitDeferredSettings() { return DS_OK; }
};

class Buffer;

// the 3D side of a buffer (QueryInterface's IID_IDirectSound3DBuffer): its references are the buffer's
class Buffer3D : public IDirectSound3DBuffer
{
public:
    Buffer *owner;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void **object);
    ULONG STDMETHODCALLTYPE AddRef();
    ULONG STDMETHODCALLTYPE Release();
    HRESULT STDMETHODCALLTYPE SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD apply);
};

class Buffer : public IDirectSoundBuffer8
{
    volatile LONG refs;
    bool primary;
    DWORD caps;
    ALuint source, alBuffer;
    unsigned char *data;
    DWORD size;
    DWORD sampleRate;
    WORD blockAlign;
    LONG volume;
    // the play cursor, which OpenAL's mixer moves (Callback) and the units read and set, under lock
    pthread_mutex_t lock;
    DWORD cursor;
    bool looping;
    bool ended;  // a sound that isn't looped has been given to its end: no more until it's played again
    Buffer3D facet;

    static ALsizei AL_APIENTRY Callback(ALvoid *user, ALvoid *out, ALsizei bytes)
    {
        Buffer *buffer = (Buffer *)user;
        unsigned char *to = (unsigned char *)out;
        ALsizei given = 0;

        pthread_mutex_lock(&buffer->lock);
        DWORD position = buffer->cursor;
        while (given < bytes && buffer->size && !buffer->ended) {
            if (position >= buffer->size) {
                if (!buffer->looping) {
                    buffer->ended = true;
                    break;
                }
                position = 0;
            }
            DWORD part = buffer->size - position;
            if (part > (DWORD)(bytes - given))
                part = bytes - given;
            memcpy(to + given, buffer->data + position, part);
            given += part;
            position += part;
        }
        // a sound that isn't looped ends here, and OpenAL stops the source once it has played what it was given;
        // DirectSound's cursor goes back to the start
        if (position >= buffer->size && !buffer->looping) {
            buffer->ended = true;
            position = 0;
        }
        buffer->cursor = position;
        pthread_mutex_unlock(&buffer->lock);
        return given;
    }

public:
    Buffer()
        : refs(1), primary(false), caps(0), source(0), alBuffer(0), data(NULL), size(0), sampleRate(0), blockAlign(1),
          volume(DSBVOLUME_MAX), cursor(0), looping(false), ended(false)
    {
        pthread_mutex_init(&lock, NULL);
        facet.owner = this;
    }

    ~Buffer()
    {
        if (source) {
            alSourceStop(source);
            alSourcei(source, AL_BUFFER, 0);
            alDeleteSources(1, &source);
        }
        if (alBuffer)
            alDeleteBuffers(1, &alBuffer);
        free(data);
        pthread_mutex_destroy(&lock);
    }

    HRESULT Create(LPCDSBUFFERDESC desc)
    {
        caps = desc->dwFlags;
        if (caps & DSBCAPS_PRIMARYBUFFER) {
            primary = true;
            return DS_OK;
        }
        const WAVEFORMATEX *format = desc->lpwfxFormat;
        if (!format || format->wFormatTag != WAVE_FORMAT_PCM || !desc->dwBufferBytes || format->nChannels < 1 ||
            format->nChannels > 2 || (format->wBitsPerSample != 8 && format->wBitsPerSample != 16))
            return DSERR_INVALIDPARAM;

        ALenum alFormat = format->nChannels == 1 ? (format->wBitsPerSample == 8 ? AL_FORMAT_MONO8 : AL_FORMAT_MONO16)
                                                 : (format->wBitsPerSample == 8 ? AL_FORMAT_STEREO8 : AL_FORMAT_STEREO16);
        sampleRate = format->nSamplesPerSec;
        blockAlign = format->nBlockAlign ? format->nBlockAlign : 1;
        size = desc->dwBufferBytes / blockAlign * blockAlign;
        data = (unsigned char *)calloc(1, size);
        if (!data)
            return DSERR_GENERIC;

        alGetError();
        alGenSources(1, &source);
        if (alGetError() != AL_NO_ERROR) {
            source = 0;
            return DSERR_GENERIC;
        }
        alGenBuffers(1, &alBuffer);
        pAlBufferCallbackSOFT(alBuffer, alFormat, sampleRate, Callback, this);
        alSourcei(source, AL_BUFFER, alBuffer);
        if (alGetError() != AL_NO_ERROR)
            return DSERR_GENERIC;

        if (caps & DSBCAPS_CTRL3D) {
            // at the listener until the game positions it, as DirectSound's 3D buffers start
            alSourcei(source, AL_SOURCE_RELATIVE, AL_FALSE);
            alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
        } else {
            // a 2D buffer (the stream's, the silence) goes to the speakers as it is
            alSourcei(source, AL_SOURCE_RELATIVE, AL_TRUE);
            alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
            alSourcei(source, AL_DIRECT_CHANNELS_SOFT, AL_TRUE);
        }
        alSourcef(source, AL_GAIN, 1.0f);
        return DS_OK;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void **object)
    {
        *object = NULL;
        if (primary && iid == IID_IDirectSound3DListener) {
            *object = static_cast<IDirectSound3DListener *>(new Listener);
            return DS_OK;
        }
        if (!primary && (caps & DSBCAPS_CTRL3D) && iid == IID_IDirectSound3DBuffer) {
            AddRef();
            *object = static_cast<IDirectSound3DBuffer *>(&facet);
            return DS_OK;
        }
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() { return __atomic_add_fetch(&refs, 1, __ATOMIC_ACQ_REL); }
    ULONG STDMETHODCALLTYPE Release()
    {
        ULONG left = __atomic_sub_fetch(&refs, 1, __ATOMIC_ACQ_REL);
        if (left == 0)
            delete this;
        return left;
    }

    HRESULT STDMETHODCALLTYPE GetCurrentPosition(LPDWORD play, LPDWORD write)
    {
        pthread_mutex_lock(&lock);
        DWORD position = cursor;
        pthread_mutex_unlock(&lock);
        if (play)
            *play = position;
        if (write)
            *write = position;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetVolume(LPLONG out)
    {
        *out = volume;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetStatus(LPDWORD status)
    {
        *status = 0;
        if (!source)
            return DS_OK;
        ALint state = AL_STOPPED;
        alGetSourcei(source, AL_SOURCE_STATE, &state);
        if (state == AL_PLAYING) {
            *status = DSBSTATUS_PLAYING | DSBSTATUS_LOCSOFTWARE;
            if (looping)
                *status |= DSBSTATUS_LOOPING;
        }
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Lock(DWORD offset, DWORD bytes, LPVOID *audio1, LPDWORD bytes1, LPVOID *audio2,
                                   LPDWORD bytes2, DWORD flags)
    {
        if (!data)
            return DSERR_INVALIDPARAM;
        if (flags & DSBLOCK_ENTIREBUFFER) {
            offset = 0;
            bytes = size;
        }
        if (offset >= size || bytes > size)
            return DSERR_INVALIDPARAM;
        DWORD first = size - offset < bytes ? size - offset : bytes;
        *audio1 = data + offset;
        *bytes1 = first;
        if (audio2) {
            *audio2 = first < bytes ? data : NULL;
            if (bytes2)
                *bytes2 = bytes - first;
        }
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Unlock(LPVOID, DWORD, LPVOID, DWORD) { return DS_OK; }
    // plays on from the cursor (a stopped buffer keeps its place, as DirectSound's does)
    HRESULT STDMETHODCALLTYPE Play(DWORD, DWORD, DWORD flags)
    {
        if (!source)
            return DSERR_INVALIDPARAM;
        ALint state = AL_STOPPED;
        alGetSourcei(source, AL_SOURCE_STATE, &state);
        pthread_mutex_lock(&lock);
        looping = (flags & DSBPLAY_LOOPING) != 0;
        if (state != AL_PLAYING)
            ended = false;
        pthread_mutex_unlock(&lock);
        if (state != AL_PLAYING)
            alSourcePlay(source);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCurrentPosition(DWORD position)
    {
        pthread_mutex_lock(&lock);
        cursor = position < size ? position / blockAlign * blockAlign : 0;
        ended = false;
        pthread_mutex_unlock(&lock);
        return DS_OK;
    }
    // the primary buffer's format: the device mixes at InitialisePrimaryBuffer's 48000 Hz from the start
    HRESULT STDMETHODCALLTYPE SetFormat(LPCWAVEFORMATEX) { return primary ? DS_OK : DSERR_INVALIDPARAM; }
    HRESULT STDMETHODCALLTYPE SetVolume(LONG value)
    {
        if (value < DSBVOLUME_MIN)
            value = DSBVOLUME_MIN;
        if (value > DSBVOLUME_MAX)
            value = DSBVOLUME_MAX;
        volume = value;
        if (source)
            alSourcef(source, AL_GAIN, GainFromVolume(value));
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFrequency(DWORD frequency)
    {
        if (source && sampleRate)
            alSourcef(source, AL_PITCH, frequency ? (float)frequency / (float)sampleRate : 1.0f);
        return DS_OK;
    }
    // DirectSound's Stop keeps the cursor where it is: a pause
    HRESULT STDMETHODCALLTYPE Stop()
    {
        if (source) {
            ALint state = AL_STOPPED;
            alGetSourcei(source, AL_SOURCE_STATE, &state);
            if (state == AL_PLAYING)
                alSourcePause(source);
        }
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE Restore() { return DS_OK; }
    HRESULT STDMETHODCALLTYPE SetFX(DWORD count, LPDSEFFECTDESC, LPDWORD) { return count ? DSERR_UNSUPPORTED : DS_OK; }
    HRESULT STDMETHODCALLTYPE GetObjectInPath(REFGUID, DWORD, REFGUID, LPVOID *out)
    {
        *out = NULL;
        return DSERR_UNSUPPORTED;
    }

    void SetPosition3D(float x, float y, float z)
    {
        if (source) {
            ToOpenAL(z);
            alSource3f(source, AL_POSITION, x, y, z);
        }
    }
};

// EAX's property sets (IKsPropertySet) are #4455's
HRESULT STDMETHODCALLTYPE Buffer3D::QueryInterface(REFIID, void **object)
{
    *object = NULL;
    return E_NOINTERFACE;
}
ULONG STDMETHODCALLTYPE Buffer3D::AddRef() { return owner->AddRef(); }
ULONG STDMETHODCALLTYPE Buffer3D::Release() { return owner->Release(); }
HRESULT STDMETHODCALLTYPE Buffer3D::SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD)
{
    owner->SetPosition3D(x, y, z);
    return DS_OK;
}

class Device : public IDirectSound8
{
    volatile LONG refs;
    ALCdevice *device;
    ALCcontext *context;

public:
    Device() : refs(1), device(NULL), context(NULL) {}
    ~Device()
    {
        alcMakeContextCurrent(NULL);
        if (context)
            alcDestroyContext(context);
        if (device)
            alcCloseDevice(device);
    }

    bool Open()
    {
        traceAudio = getenv("GTASA_PORT_TRACE") != NULL;
        device = alcOpenDevice(NULL);
        if (!device) {
            fprintf(stderr, "gta_sa: no OpenAL device: no sound\n");
            return false;
        }
        // PC's primary buffer: 48000 Hz (InitialisePrimaryBuffer(2, 48000, 16)), with basic stereo panning, as
        // DirectSound's software 3D (DS3DALG_DEFAULT) pans, and no HRTF
        ALCint attributes[8];
        int n = 0;
        attributes[n++] = ALC_FREQUENCY;
        attributes[n++] = 48000;
        attributes[n++] = ALC_HRTF_SOFT;
        attributes[n++] = ALC_FALSE;
        if (alcIsExtensionPresent(device, "ALC_SOFT_output_mode")) {
            attributes[n++] = ALC_OUTPUT_MODE_SOFT;
            attributes[n++] = ALC_STEREO_BASIC_SOFT;
        }
        attributes[n] = 0;
        context = alcCreateContext(device, attributes);
        if (!context || !alcMakeContextCurrent(context)) {
            fprintf(stderr, "gta_sa: no OpenAL context: no sound\n");
            return false;
        }
        if (!alIsExtensionPresent("AL_SOFT_callback_buffer") ||
            !(pAlBufferCallbackSOFT = (LPALBUFFERCALLBACKSOFT)alGetProcAddress("alBufferCallbackSOFT"))) {
            fprintf(stderr, "gta_sa: OpenAL has no AL_SOFT_callback_buffer (OpenAL Soft 1.21 or later): no sound\n");
            return false;
        }
        alListenerf(AL_GAIN, 1.0f);
        if (traceAudio) {
            ALCint frequency = 0;
            alcGetIntegerv(device, ALC_FREQUENCY, 1, &frequency);
            fprintf(stderr, "gta_sa: OpenAL %s on %s, %d Hz\n", alGetString(AL_VERSION),
                    alcGetString(device, ALC_ALL_DEVICES_SPECIFIER), frequency);
        }
        return true;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **object)
    {
        *object = NULL;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() { return __atomic_add_fetch(&refs, 1, __ATOMIC_ACQ_REL); }
    ULONG STDMETHODCALLTYPE Release()
    {
        ULONG left = __atomic_sub_fetch(&refs, 1, __ATOMIC_ACQ_REL);
        if (left == 0)
            delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE CreateSoundBuffer(LPCDSBUFFERDESC desc, IDirectSoundBuffer **out, LPUNKNOWN)
    {
        *out = NULL;
        Buffer *buffer = new Buffer;
        HRESULT result = buffer->Create(desc);
        if (FAILED(result)) {
            if (traceAudio)
                fprintf(stderr, "gta_sa: CreateSoundBuffer failed (0x%lx)\n", (unsigned long)result);
            buffer->Release();
            return result;
        }
        *out = buffer;
        return DS_OK;
    }
    // no free hardware 3D buffers: PC's software mixing (48 channels)
    HRESULT STDMETHODCALLTYPE GetCaps(LPDSCAPS caps)
    {
        DWORD size = caps->dwSize;
        memset(caps, 0, sizeof(*caps));
        caps->dwSize = size;
        caps->dwMinSecondarySampleRate = 100;
        caps->dwMaxSecondarySampleRate = 200000;
        caps->dwPrimaryBuffers = 1;
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND, DWORD) { return DS_OK; }
    HRESULT STDMETHODCALLTYPE GetSpeakerConfig(LPDWORD config)
    {
        *config = 4;  // DSSPEAKER_STEREO
        return DS_OK;
    }
};

}  // namespace

// EAX.DLL's: the device CAEAudioHardware::Initialise makes. A missing OpenAL device fails it, as a missing sound card
// fails DirectSound's
extern "C" HRESULT WINAPI EAXDirectSoundCreate8(GUID *, LPDIRECTSOUND8 *out, IUnknown *)
{
    Device *device = new Device;
    if (!device->Open()) {
        device->Release();
        *out = NULL;
        return DSERR_GENERIC;
    }
    *out = device;
    return DS_OK;
}

// DirectSound's: the same device, which the movies' sound renderer opens (port/linux/movie/dshow_ffmpeg.cpp), as
// DirectShow's plays through DirectSound. It is closed before CAEAudioHardware::Initialise opens the game's
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *, LPDIRECTSOUND8 *out, LPUNKNOWN)
{
    return EAXDirectSoundCreate8(NULL, out, NULL);
}
