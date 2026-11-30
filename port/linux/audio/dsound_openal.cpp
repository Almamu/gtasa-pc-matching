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
// EAX (#4455): a 3D buffer's IKsPropertySet takes the EAX 4.0 properties PC sets (InitialiseEAX, SetReverbAndDepth,
// UpdateEnvironmentWithSoundType) and puts them on OpenAL Soft's EFX: FXSlot0's reverb is an EAX reverb effect on one
// auxiliary slot, loaded with the EAX environment's preset (efx-presets.h, Creative's EAX presets in EFX's units) and
// its Room level, and a source's Room is its send to that slot. So PC's zone and interior reverbs play as on a card
// with EAX. GTASA_PORT_EAX=0 leaves it out, as a card without EAX: InitialiseEAX then leaves m_nDA8 at 2.
//
// The radio's bass EQ (#4631): SetFX's DirectSound ParamEq effects (CAEStreamingChannel::InitialiseEQ, SetBassEQ) are
// peaking biquads run on the buffer's samples as the source reads them, as DirectSound runs its effect DMOs on a
// buffer's data before mixing it. EFX has no peaking band below 200 Hz (its equalizer's low band is a shelf), so the
// EQ is done here and the sound stays on the source's dry path.
#include <prerelease/dsound.h>

#include <AL/al.h>
#include <AL/alc.h>
#include <AL/alext.h>
#include <AL/efx-presets.h>

#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
struct timespec deviceOpened;

// the trace's time: seconds since the device opened, which is where OpenAL Soft's wave writer starts its file
double TraceTime()
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)(now.tv_sec - deviceOpened.tv_sec) + (double)(now.tv_nsec - deviceOpened.tv_nsec) / 1e9;
}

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

// EAX 4.0's property ids (deps/eax40/include/eax.h's enums): the ones PC sets
enum
{
    EAXCONTEXT_PRIMARYFXSLOTID = 2,
    EAXREVERB_ENVIRONMENT = 2,
    EAXREVERB_ROOM = 5,
    EAXSOURCE_ROOM = 7,
    EAX_ENVIRONMENT_COUNT = 26,
};

// EAX's environments in eax.h's order (EAX_ENVIRONMENT_GENERIC to EAX_ENVIRONMENT_PSYCHOTIC), as OpenAL Soft's
// efx-presets.h gives Creative's presets
const EFXEAXREVERBPROPERTIES eaxPresets[EAX_ENVIRONMENT_COUNT] = {
    EFX_REVERB_PRESET_GENERIC,       EFX_REVERB_PRESET_PADDEDCELL,    EFX_REVERB_PRESET_ROOM,
    EFX_REVERB_PRESET_BATHROOM,      EFX_REVERB_PRESET_LIVINGROOM,    EFX_REVERB_PRESET_STONEROOM,
    EFX_REVERB_PRESET_AUDITORIUM,    EFX_REVERB_PRESET_CONCERTHALL,   EFX_REVERB_PRESET_CAVE,
    EFX_REVERB_PRESET_ARENA,         EFX_REVERB_PRESET_HANGAR,        EFX_REVERB_PRESET_CARPETEDHALLWAY,
    EFX_REVERB_PRESET_HALLWAY,       EFX_REVERB_PRESET_STONECORRIDOR, EFX_REVERB_PRESET_ALLEY,
    EFX_REVERB_PRESET_FOREST,        EFX_REVERB_PRESET_CITY,          EFX_REVERB_PRESET_MOUNTAINS,
    EFX_REVERB_PRESET_QUARRY,        EFX_REVERB_PRESET_PLAIN,         EFX_REVERB_PRESET_PARKINGLOT,
    EFX_REVERB_PRESET_SEWERPIPE,     EFX_REVERB_PRESET_UNDERWATER,    EFX_REVERB_PRESET_DRUGGED,
    EFX_REVERB_PRESET_DIZZY,         EFX_REVERB_PRESET_PSYCHOTIC,
};

// EAX's FXSlot0 on EFX: one auxiliary slot holding an EAX reverb, and a filter for the sources' sends
struct Efx
{
    bool on;
    ALuint slot, effect, filter;
    EFXEAXREVERBPROPERTIES reverb;  // FXSlot0's reverb as EAX last set it
    LPALGENEFFECTS GenEffects;
    LPALDELETEEFFECTS DeleteEffects;
    LPALEFFECTI Effecti;
    LPALEFFECTF Effectf;
    LPALEFFECTFV Effectfv;
    LPALGENAUXILIARYEFFECTSLOTS GenAuxiliaryEffectSlots;
    LPALDELETEAUXILIARYEFFECTSLOTS DeleteAuxiliaryEffectSlots;
    LPALAUXILIARYEFFECTSLOTI AuxiliaryEffectSloti;
    LPALGENFILTERS GenFilters;
    LPALDELETEFILTERS DeleteFilters;
    LPALFILTERI Filteri;
    LPALFILTERF Filterf;

    template <typename T> bool Get(T &function, const char *name)
    {
        function = (T)alGetProcAddress(name);
        return function != NULL;
    }

    // on the current context, if it has EFX's EAX reverb and EAX isn't turned off
    bool Open(ALCdevice *device)
    {
        on = false;
        const char *setting = getenv("GTASA_PORT_EAX");
        if (setting && setting[0] == '0')
            return false;
        if (!alcIsExtensionPresent(device, "ALC_EXT_EFX") || !Get(GenEffects, "alGenEffects") ||
            !Get(DeleteEffects, "alDeleteEffects") || !Get(Effecti, "alEffecti") || !Get(Effectf, "alEffectf") ||
            !Get(Effectfv, "alEffectfv") || !Get(GenAuxiliaryEffectSlots, "alGenAuxiliaryEffectSlots") ||
            !Get(DeleteAuxiliaryEffectSlots, "alDeleteAuxiliaryEffectSlots") ||
            !Get(AuxiliaryEffectSloti, "alAuxiliaryEffectSloti") || !Get(GenFilters, "alGenFilters") ||
            !Get(DeleteFilters, "alDeleteFilters") || !Get(Filteri, "alFilteri") || !Get(Filterf, "alFilterf"))
            return false;
        alGetError();
        GenAuxiliaryEffectSlots(1, &slot);
        GenEffects(1, &effect);
        GenFilters(1, &filter);
        Effecti(effect, AL_EFFECT_TYPE, AL_EFFECT_EAXREVERB);
        Filteri(filter, AL_FILTER_TYPE, AL_FILTER_LOWPASS);
        if (alGetError() != AL_NO_ERROR) {
            Close();
            return false;
        }
        on = true;
        // EAX's start: FXSlot0 holds the generic environment
        reverb = eaxPresets[0];
        Apply();
        return true;
    }

    void Close()
    {
        if (slot) {
            AuxiliaryEffectSloti(slot, AL_EFFECTSLOT_EFFECT, AL_EFFECT_NULL);
            DeleteAuxiliaryEffectSlots(1, &slot);
        }
        if (effect)
            DeleteEffects(1, &effect);
        if (filter)
            DeleteFilters(1, &filter);
        slot = effect = filter = 0;
        on = false;
    }

    // the reverb's parameters to the effect, and the effect again to the slot, which copies it
    void Apply()
    {
        const EFXEAXREVERBPROPERTIES &r = reverb;
        Effectf(effect, AL_EAXREVERB_DENSITY, r.flDensity);
        Effectf(effect, AL_EAXREVERB_DIFFUSION, r.flDiffusion);
        Effectf(effect, AL_EAXREVERB_GAIN, r.flGain);
        Effectf(effect, AL_EAXREVERB_GAINHF, r.flGainHF);
        Effectf(effect, AL_EAXREVERB_GAINLF, r.flGainLF);
        Effectf(effect, AL_EAXREVERB_DECAY_TIME, r.flDecayTime);
        Effectf(effect, AL_EAXREVERB_DECAY_HFRATIO, r.flDecayHFRatio);
        Effectf(effect, AL_EAXREVERB_DECAY_LFRATIO, r.flDecayLFRatio);
        Effectf(effect, AL_EAXREVERB_REFLECTIONS_GAIN, r.flReflectionsGain);
        Effectf(effect, AL_EAXREVERB_REFLECTIONS_DELAY, r.flReflectionsDelay);
        Effectfv(effect, AL_EAXREVERB_REFLECTIONS_PAN, r.flReflectionsPan);
        Effectf(effect, AL_EAXREVERB_LATE_REVERB_GAIN, r.flLateReverbGain);
        Effectf(effect, AL_EAXREVERB_LATE_REVERB_DELAY, r.flLateReverbDelay);
        Effectfv(effect, AL_EAXREVERB_LATE_REVERB_PAN, r.flLateReverbPan);
        Effectf(effect, AL_EAXREVERB_ECHO_TIME, r.flEchoTime);
        Effectf(effect, AL_EAXREVERB_ECHO_DEPTH, r.flEchoDepth);
        Effectf(effect, AL_EAXREVERB_MODULATION_TIME, r.flModulationTime);
        Effectf(effect, AL_EAXREVERB_MODULATION_DEPTH, r.flModulationDepth);
        Effectf(effect, AL_EAXREVERB_AIR_ABSORPTION_GAINHF, r.flAirAbsorptionGainHF);
        Effectf(effect, AL_EAXREVERB_HFREFERENCE, r.flHFReference);
        Effectf(effect, AL_EAXREVERB_LFREFERENCE, r.flLFReference);
        Effectf(effect, AL_EAXREVERB_ROOM_ROLLOFF_FACTOR, r.flRoomRolloffFactor);
        Effecti(effect, AL_EAXREVERB_DECAY_HFLIMIT, r.iDecayHFLimit);
        AuxiliaryEffectSloti(slot, AL_EFFECTSLOT_EFFECT, (ALint)effect);
    }

    // a source's EAX Room (its send to FXSlot0, in mB): EAX's default 0 sends it as it is
    void SetSend(ALuint source, LONG room)
    {
        if (room >= 0) {
            alSource3i(source, AL_AUXILIARY_SEND_FILTER, (ALint)slot, 0, AL_FILTER_NULL);
            return;
        }
        Filterf(filter, AL_LOWPASS_GAIN, GainFromVolume(room));
        Filterf(filter, AL_LOWPASS_GAINHF, 1.0f);
        alSource3i(source, AL_AUXILIARY_SEND_FILTER, (ALint)slot, 0, (ALint)filter);
    }
} efx;

// DirectSound's ParamEq (GUID_DSFX_STANDARD_PARAMEQ): a peaking band, its centre in Hz, its width in semitones and its
// gain in dB, in the DMO's ranges and with its defaults
struct EqBand
{
    DSFXParamEq params;
    float b0, b1, b2, a1, a2;  // normalised by a0
    float z1[2], z2[2];        // transposed direct form II, per channel

    void Reset(DWORD sampleRate)
    {
        params.fCenter = 8000.0f;
        params.fBandwidth = 12.0f;
        params.fGain = 0.0f;
        z1[0] = z1[1] = z2[0] = z2[1] = 0.0f;
        Design(sampleRate);
    }

    // the cookbook's peaking EQ (R. Bristow-Johnson), with the bandwidth in octaves
    void Design(DWORD sampleRate)
    {
        float A = powf(10.0f, params.fGain / 40.0f);
        float w0 = 2.0f * (float)M_PI * params.fCenter / (float)sampleRate;
        float octaves = params.fBandwidth / 12.0f;
        float alpha = sinf(w0) * sinhf(logf(2.0f) / 2.0f * octaves * w0 / sinf(w0));
        float a0 = 1.0f + alpha / A;
        b0 = (1.0f + alpha * A) / a0;
        b1 = -2.0f * cosf(w0) / a0;
        b2 = (1.0f - alpha * A) / a0;
        a1 = b1;
        a2 = (1.0f - alpha / A) / a0;
    }

    float Run(int channel, float x)
    {
        float y = b0 * x + z1[channel];
        z1[channel] = b1 * x - a1 * y + z2[channel];
        z2[channel] = b2 * x - a2 * y;
        return y;
    }
};

enum
{
    MAX_FX = 8,
    DSFXR_LOCSOFTWARE = 2,
    DSFXR_UNKNOWN = 5,
};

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
    // SetFX's ParamEq bands, run in order on the samples the source reads (16-bit buffers only), under lock
    WORD channels, bits;
    DWORD fxCount;
    EqBand fx[MAX_FX];

    void RunFX(unsigned char *samples, ALsizei bytes)
    {
        short *sample = (short *)samples;
        ALsizei count = bytes / 2;
        for (ALsizei i = 0; i < count; i++) {
            int channel = channels == 2 ? (i & 1) : 0;
            float value = sample[i];
            for (DWORD band = 0; band < fxCount; band++)
                value = fx[band].Run(channel, value);
            sample[i] = value >= 32767.0f ? 32767 : value <= -32768.0f ? -32768 : (short)lrintf(value);
        }
    }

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
        if (buffer->fxCount)
            buffer->RunFX(to, given);
        pthread_mutex_unlock(&buffer->lock);
        return given;
    }

public:
    Buffer()
        : refs(1), primary(false), caps(0), source(0), alBuffer(0), data(NULL), size(0), sampleRate(0), blockAlign(1),
          volume(DSBVOLUME_MAX), cursor(0), looping(false), ended(false), channels(1), bits(16), fxCount(0)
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
        channels = format->nChannels;
        bits = format->wBitsPerSample;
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
            // and, with EAX, sending to FXSlot0 at EAX's default Room of 0 (a 2D buffer has no EAX)
            if (efx.on)
                efx.SetSend(source, 0);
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
    // DirectSound's effects on a buffer made with DSBCAPS_CTRLFX, set while it isn't playing; only the ParamEq
    // (CAEStreamingChannel's), each starting at the DMO's defaults (8000 Hz, 12 semitones, 0 dB: flat)
    HRESULT STDMETHODCALLTYPE SetFX(DWORD count, LPDSEFFECTDESC effects, LPDWORD results)
    {
        if (primary || !(caps & DSBCAPS_CTRLFX) || count > MAX_FX || (count && !effects) || bits != 16)
            return DSERR_INVALIDPARAM;
        ALint state = AL_STOPPED;
        alGetSourcei(source, AL_SOURCE_STATE, &state);
        if (state == AL_PLAYING)
            return DSERR_INVALIDCALL;
        for (DWORD i = 0; i < count; i++) {
            if (effects[i].guidDSFXClass != GUID_DSFX_STANDARD_PARAMEQ) {
                if (results) {
                    for (DWORD j = 0; j < count; j++)
                        results[j] = DSFXR_UNKNOWN;
                }
                return DSERR_UNSUPPORTED;
            }
        }
        pthread_mutex_lock(&lock);
        fxCount = count;
        for (DWORD i = 0; i < count; i++) {
            fx[i].Reset(sampleRate);
            if (results)
                results[i] = DSFXR_LOCSOFTWARE;
        }
        pthread_mutex_unlock(&lock);
        return DS_OK;
    }
    HRESULT STDMETHODCALLTYPE GetObjectInPath(REFGUID object, DWORD index, REFGUID iid, LPVOID *out);

    // IDirectSoundFXParamEq::SetAllParameters on band `index`: out of the DMO's ranges (80 Hz to 16 kHz and below a
    // third of the rate, 1 to 36 semitones, -15 to +15 dB) is refused and the band kept, as the DMO does
    HRESULT SetEq(DWORD index, LPCDSFXParamEq params)
    {
        if (!params || params->fCenter < 80.0f || params->fCenter > 16000.0f ||
            params->fCenter > (float)sampleRate / 3.0f || params->fBandwidth < 1.0f || params->fBandwidth > 36.0f ||
            params->fGain < -15.0f || params->fGain > 15.0f)
            return E_INVALIDARG;
        pthread_mutex_lock(&lock);
        if (index < fxCount) {
            fx[index].params = *params;
            fx[index].Design(sampleRate);
        }
        pthread_mutex_unlock(&lock);
        if (traceAudio)
            fprintf(stderr, "gta_sa: %.2f s: ParamEq %u: %.0f Hz, %.0f semitones, %+.2f dB\n", TraceTime(),
                    (unsigned)index, params->fCenter, params->fBandwidth, params->fGain);
        return DS_OK;
    }

    ALuint Source() const { return source; }

    void SetPosition3D(float x, float y, float z)
    {
        if (source) {
            ToOpenAL(z);
            alSource3f(source, AL_POSITION, x, y, z);
        }
    }
};

// a band of SetFX's ParamEq (GetObjectInPath): its references are the buffer's
class ParamEq : public IDirectSoundFXParamEq
{
    volatile LONG refs;
    Buffer *owner;
    DWORD index;

public:
    ParamEq(Buffer *buffer, DWORD band) : refs(1), owner(buffer), index(band) { owner->AddRef(); }
    ~ParamEq() { owner->Release(); }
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
    HRESULT STDMETHODCALLTYPE SetAllParameters(LPCDSFXParamEq params) { return owner->SetEq(index, params); }
};

HRESULT STDMETHODCALLTYPE Buffer::GetObjectInPath(REFGUID object, DWORD index, REFGUID iid, LPVOID *out)
{
    *out = NULL;
    if (object != GUID_All_Objects && object != GUID_DSFX_STANDARD_PARAMEQ)
        return DSERR_OBJECTNOTFOUND;
    if (iid != IID_IDirectSoundFXParamEq)
        return E_NOINTERFACE;
    pthread_mutex_lock(&lock);
    DWORD count = fxCount;
    pthread_mutex_unlock(&lock);
    if (index >= count)
        return DSERR_OBJECTNOTFOUND;
    *out = static_cast<IDirectSoundFXParamEq *>(new ParamEq(this, index));
    return DS_OK;
}

// EAX 4.0 through a 3D buffer (eax.h's property sets): the context's primary slot, FXSlot0's reverb environment and
// Room, and the source's Room; anything else PC doesn't set and is refused
class PropertySet : public IKsPropertySet
{
    volatile LONG refs;
    Buffer *owner;

public:
    explicit PropertySet(Buffer *buffer) : refs(1), owner(buffer) { owner->AddRef(); }
    ~PropertySet() { owner->Release(); }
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
    HRESULT STDMETHODCALLTYPE Set(REFGUID set, ULONG id, LPVOID, ULONG, LPVOID data, ULONG length)
    {
        // EAX's deferred flag: the settings are applied as they come, as the listener's are
        id &= ~0x80000000u;
        if (!efx.on || !data)
            return E_INVALIDARG;
        if (set == EAXPROPERTYID_EAX40_Context && id == EAXCONTEXT_PRIMARYFXSLOTID && length >= sizeof(GUID))
            // the only slot there is
            return *(const GUID *)data == EAXPROPERTYID_EAX40_FXSlot0 ? DS_OK : E_INVALIDARG;
        if (set == EAXPROPERTYID_EAX40_FXSlot0 && id == EAXREVERB_ENVIRONMENT && length >= 4) {
            unsigned environment = *(const unsigned *)data;
            if (environment >= EAX_ENVIRONMENT_COUNT)
                return E_INVALIDARG;
            // as EAX does, the environment sets every reverb parameter to its preset, its Room among them
            efx.reverb = eaxPresets[environment];
            efx.Apply();
            if (traceAudio)
                fprintf(stderr, "gta_sa: %.2f s: EAX environment %u\n", TraceTime(), environment);
            return DS_OK;
        }
        if (set == EAXPROPERTYID_EAX40_FXSlot0 && id == EAXREVERB_ROOM && length >= 4) {
            LONG room = *(const LONG *)data;
            if (room < -10000 || room > 0)
                return E_INVALIDARG;
            efx.reverb.flGain = GainFromVolume(room);
            efx.Apply();
            if (traceAudio)
                fprintf(stderr, "gta_sa: %.2f s: EAX room %ld mB\n", TraceTime(), (long)room);
            return DS_OK;
        }
        if (set == EAXPROPERTYID_EAX40_Source && id == EAXSOURCE_ROOM && length >= 4) {
            LONG room = *(const LONG *)data;
            if (room < -10000 || room > 1000)
                return E_INVALIDARG;
            efx.SetSend(owner->Source(), room);
            return DS_OK;
        }
        return E_NOTIMPL;
    }
};

// a 3D buffer's IKsPropertySet: EAX, when there is EFX to put it on
HRESULT STDMETHODCALLTYPE Buffer3D::QueryInterface(REFIID iid, void **object)
{
    *object = NULL;
    if (iid == IID_IKsPropertySet && efx.on) {
        *object = static_cast<IKsPropertySet *>(new PropertySet(owner));
        return DS_OK;
    }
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
    bool eax;  // this device has EAX on EFX (the game's, not the movies')

public:
    Device() : refs(1), device(NULL), context(NULL), eax(false) {}
    ~Device()
    {
        if (eax)
            efx.Close();
        alcMakeContextCurrent(NULL);
        if (context)
            alcDestroyContext(context);
        if (device)
            alcCloseDevice(device);
    }

    bool Open(bool withEax)
    {
        traceAudio = getenv("GTASA_PORT_TRACE") != NULL;
        clock_gettime(CLOCK_MONOTONIC, &deviceOpened);
        device = alcOpenDevice(NULL);
        if (!device) {
            fprintf(stderr, "gta_sa: no OpenAL device: no sound\n");
            return false;
        }
        // PC's primary buffer: 48000 Hz (InitialisePrimaryBuffer(2, 48000, 16)), with basic stereo panning, as
        // DirectSound's software 3D (DS3DALG_DEFAULT) pans, and no HRTF
        ALCint attributes[10];
        int n = 0;
        attributes[n++] = ALC_FREQUENCY;
        attributes[n++] = 48000;
        attributes[n++] = ALC_HRTF_SOFT;
        attributes[n++] = ALC_FALSE;
        if (alcIsExtensionPresent(device, "ALC_SOFT_output_mode")) {
            attributes[n++] = ALC_OUTPUT_MODE_SOFT;
            attributes[n++] = ALC_STEREO_BASIC_SOFT;
        }
        // EAX's sources send to one slot, FXSlot0
        if (withEax && alcIsExtensionPresent(device, "ALC_EXT_EFX")) {
            attributes[n++] = ALC_MAX_AUXILIARY_SENDS;
            attributes[n++] = 1;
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
        if (withEax)
            eax = efx.Open(device);
        if (traceAudio) {
            ALCint frequency = 0;
            alcGetIntegerv(device, ALC_FREQUENCY, 1, &frequency);
            fprintf(stderr, "gta_sa: OpenAL %s on %s, %d Hz, %s\n", alGetString(AL_VERSION),
                    alcGetString(device, ALC_ALL_DEVICES_SPECIFIER), frequency,
                    eax ? "EAX on EFX" : "no EAX");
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

// a missing OpenAL device fails it, as a missing sound card fails DirectSound's
HRESULT CreateDevice(LPDIRECTSOUND8 *out, bool withEax)
{
    Device *device = new Device;
    if (!device->Open(withEax)) {
        device->Release();
        *out = NULL;
        return DSERR_GENERIC;
    }
    *out = device;
    return DS_OK;
}
}  // namespace

// EAX.DLL's: the device CAEAudioHardware::Initialise makes, with EAX on EFX
extern "C" HRESULT WINAPI EAXDirectSoundCreate8(GUID *, LPDIRECTSOUND8 *out, IUnknown *)
{
    return CreateDevice(out, true);
}

// DirectSound's: the same device, which the movies' sound renderer opens (port/linux/movie/dshow_ffmpeg.cpp), as
// DirectShow's plays through DirectSound. It is closed before CAEAudioHardware::Initialise opens the game's
extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *, LPDIRECTSOUND8 *out, LPUNKNOWN)
{
    return CreateDevice(out, false);
}
