# 2026-12-05: passengers' remarks and drugged peds' chat come as often at every frame rate (GTA_FIXES, fpsM, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, from fpsJ's audit's "cosmetic" list (claimed by fpsM). The reference is 25 fps.

**Measured.** The headless i386 null-renderer port with the scene hook and a scratch test block (not committed), at
origin/main. Frames of exactly 1000/R ms of game time for 25/30/60/140/300 fps; uncapped on the real clock (about
1,700-3,400 fps here). The fix columns come from the measuring tree's runtime switch, with the same arithmetic as this
branch. CJ in the scene's Infernus, parked, with a Grove Street gang ped (`fam1`) put in as its passenger, and a drugged
gang ped (`fam2`, `bDruggedUp`) standing by, 1400 s of game time (uncapped 300 s). A line said is counted when its
context's next play time moves (`gGlobalSpeechContextNextPlayTime`): the passenger's `CAR_SLOW` (a parked car) and the
drugged ped's `DRUGGED_CHAT`.

| rate | PC: passenger remarks/min | PC: drugged chat/min | fix: passenger remarks/min | fix: drugged chat/min |
| --- | --- | --- | --- | --- |
| 25 fps | 0.09 | 0.09 | 0.09 | 0.09 |
| 30 fps | 0.13 | 0.09 | 0.09 | 0.09 |
| 60 fps | 0.26 | 0.21 | 0.09 | 0.09 |
| 140 fps | 0.26 | 0.51 | 0.09 | 0.09 |
| 300 fps | 1.07 | 1.07 | 0.09 | 0.09 |
| uncapped (~2,900 fps) | 5.4 | 2.8 | 0.2 | 0 (300 s) |

16384 frames are 11 minutes at 25 fps and 55 s at 300 fps. The contexts' own gaps (7 s for the car remarks, 20 s for
drugged chat) only bound them uncapped.

**Cause.** `CTaskSimpleCarDrive::ProcessPed` lets a player's passenger remark when `(m_FrameCounter + RandomSeed) %
16384 == 0` (`CAR_DRIVE_PASSENGER_REMARK_FRAMES`), and `CPed::ProcessControl` lets a drugged ped chat on the same test.

**The change.** The count is in 40 ms steps of the game clock (`SPEECH_FRAME_MS`, PC's 25 fps frame, in
GlobalSpeechContexts.h), tested on a frame that starts a new one: `(GetTimeInMilliseconds() / 40 + RandomSeed) % 16384
== 0`. At 25 fps the rate is PC's (every frame starts one step; the phase is the clock's rather than the frame
counter's).

**Checked and left alone.** Ped chat's `m_FrameCounter & 63` gate (`CAEPedSpeechAudioEntity::AddSayEvent`, wandering
peds' `CONTEXT_GLOBAL_CHAT`): with six Grove Street peds wandering by the camera for 240 s, 1.5, 1.75, 0.75, 1.5 and 1.5
chats a minute at 25/30/60/140/300 fps (3.0 uncapped in 120 s); one ped alone 0-0.5 a minute with no trend. CHAT's own
15-16 s gap between any two chats (`gSpeechContextLookup`) bounds it, so I left the gate as it is.

**Gates.** build.py matches; try-func 0 failed; `--nonmatching --fixes` and `--nonmatching --link-only` built;
check-relocation 0 bytes unexplained; count windows intact; securom --check-tool byte for byte.
