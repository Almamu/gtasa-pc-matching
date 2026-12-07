# 2026-12-05: a fire truck's water jet reaches as far at every frame rate (GTA_FIXES, fpsL, sa_modern#4956)

Part of sa_modern#4427 and sa_modern#4956, item J5 of fpsJ's static audit (the list is on sa_modern#4956). The reference for these fixes is 25 fps.

**Measured.** A scratch test block on `scene-hook.patch` (not committed): a fire truck (`firetruk`) on LS airport's
south runway, heading 265 degrees, CJ put in as its driver, its gun straight ahead (`GunOrientation` 0, `GunElevation`
0) and fired from 1 s (the pad's car gun forced) for 3 s, and a ped (`male01`) standing 8 m ahead of it. The jet's
farthest drop from the truck, and the ped's movement, logged every frame. The rate is held by `$GTASA_SCENE_FPS`;
uncapped is the headless i386 port's own rate (about 1,800-2,600 fps). The hit is when the ped has moved 0.5 m:

| rate | PC: the jet's reach | PC: ped hit at | PC: his top speed | fix: reach | fix: ped hit at | fix: top speed |
| --- | --- | --- | --- | --- | --- | --- |
| 25 fps | 33.8 m | 0.85 s | 7.6 m/s | 33.8 m | 0.85 s | 7.6 m/s |
| 30 fps | 32.6 m | 0.88 s | 7.6 m/s | 34.5 m | 1.01 s | 7.6 m/s |
| 60 fps | 15.8 m | never | - | 34.1 m | 0.91 s | 7.6 m/s |
| 140 fps | 8.4 m | never | - | 33.9 m | 0.89 s | 7.6 m/s |
| 300 fps | 5.4 m | never | - | 33.8 m | 0.91 s | 7.7 m/s |
| uncapped | 3.3 m | never | - | 33.8 m | 0.87 s | 7.6 m/s |

The SWAT van (`swatvan`, a slower jet): 26.8 m at 25 fps and 4.2 m at 300 fps on PC, 26.8 m at both with the fix. With the fix
its ped was blown away at 6.1 m/s at both rates; on PC at 300 fps the jet never reached him. With the gun aimed down at a ped 6 m ahead, PC's jet still reached him
at 60 fps (15.6 m of jet) but not at 300 (5.4 m). Once a ped is in the jet his speed is the same at every rate.

**Cause.** `CWaterCannon::Update_OncePerFrame` moves the ring of 32 drops (`aPoints`) on a slot whenever more than
`WATERCANNON_POINT_INTERVAL` (150 ms) has passed since `LastTimeElementStored`, and nothing but `Init` sets that, so from
150 ms on the ring moves a slot every frame (Android's text is the same). A drop lives 32 frames, flying at the jet's
speed a time step, so the jet is 32 frames long: 1.28 s of flight at 25 fps, 0.11 s at 300. The fire truck's and
the SWAT van's jets (player or AI) shrink with the frame rate, and from about 60 fps they don't reach what they used
to: peds are pushed (`PushPeds`) and fires put out only by the drops there are.

The pushes come every 4 frames (`WATERCANNON_PUSH_FRAME_MASK`), each a share of the gap to the jet's speed, which
fpsJ listed as the item. Measured with the jet fixed and the pushes left on PC's frames, and with both on 25 fps's
40 ms: the ped's hit, his top speed and his travel were the same either way at 140, 300 and uncapped, as the pushes
take him to the jet's speed in a few of them at any rate. So they're left as found.

**The change.** Under `#if defined(GTA_FIXES)`: the ring moves on a slot only on a frame that starts a new 40 ms of the
game clock (`WATERCANNON_DROP_INTERVAL_MS`, PC's 25 fps frame), the newest input written over the slot until then, so
a drop lives 1.28 s and the jet is as long as at 25 fps at every rate. At 25 fps nothing changes. The drops' fall and
flight were already per time step. Each drop puts fires out once a frame (`ExtinguishPointWithWater`); that's fpsH's
part of sa_modern#4956 (fire) and is left as found.
