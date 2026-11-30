# The units of src/ the Linux port replaces as a whole (docs/linux-port.md#inventory). They're left out of the
# port's libraries and kept in gtasa_survey (not built by default), so tools/compile-report.py still measures them.
# A unit leaves this list when it compiles on Linux under PLATFORM_LINUX or has its replacement in platform/.
set(GTASA_PLATFORM_UNITS
  # the window, messages, registry, DirectInput devices, video modes, movies (QuickTime): the PC platform layer
  src/Game/win/osw.cpp
  # overlapped Win32 reads on a CdStream thread: becomes a pthread reader
  src/Game/IOP/cdstream/eecdstream_osw.cpp
  # Winsock, never used by the single-player game
  src/Game/Network/NetworkPC.cpp
  # DirectSound and EAX: becomes OpenAL (Android's OALManagement layer, with PC's rates and mixing)
  src/Game/Audio/AEAudioHardwarePC.cpp
  src/Game/Audio/AEAudioChannel.cpp
  src/Game/Audio/AEStaticChannel_PC.cpp
  src/Game/Audio/AEStreamingChannel.cpp
  src/Game/Audio/AESmoothFadeThread.cpp
  # user tracks' Windows decoders (WMA via the WMF SDK, QuickTime) and the shell's folders
  src/Game/Audio/AEWMADecoder.cpp
  src/Game/Audio/AudioFileQT.cpp
  src/Game/Audio/AEUserRadioTrackManager.cpp
  # DirectInput's device caps in the pad and controller config code
  src/Game/Core/ControllerConfig.cpp
  src/Game/Core/Pad.cpp
  # the PC menu's mouse and cursor calls
  src/Game/FrontEnd/Frontend_PC.cpp
  # Direct3D 9 in the game: its pipelines, rasters, texture dictionaries, texture pool, camera, stencil shadows
  src/Game/Pipes/MBR/CustomBuildingDNPipeline.cpp
  src/Game/Pipes/MBR/CustomBuildingPipeline.cpp
  src/Game/Pipes/MBR/CustomCarEnvMapPipeline.cpp
  src/Game/Pipes/MBR/CustomPipelinesCommon.cpp
  src/Game/RwStuff/d3d9raster.c
  src/Game/RwStuff/d3d9texdic.c
  src/Game/RwStuff/TexturePool.cpp
  src/Game/RwStuff/RwCam.cpp
  src/Game/Renderer/StencilShadows.cpp
  src/Game/Core/Main.cpp
  # units that include DirectX SDK headers by path only for where the matching build places their GUIDs: they
  # need a PLATFORM_LINUX guard in src/ (docs/linux-port.md#phase-1)
  src/Game/Buildings/Building.cpp
  src/Game/Control/carctrl.cpp
  src/Game/Control/conversations.cpp
  src/Game/Control/gamelogic.cpp
  # RenderWare's Direct3D 9 driver and its plugins' D3D9 pipelines: becomes Android's GL driver (RWMBR driver/mbr,
  # rq/, rq/es2, gl2toes2) under PC's rules
  src/RenderWare/driver/d3d9/D3D9lights.c
  src/RenderWare/driver/d3d9/D3D9pipe.c
  src/RenderWare/driver/d3d9/d3d92drend.c
  src/RenderWare/driver/d3d9/d3d9convrt.c
  src/RenderWare/driver/d3d9/d3d9device.c
  src/RenderWare/driver/d3d9/d3d9dxttex.c
  src/RenderWare/driver/d3d9/d3d9rendst.c
  src/RenderWare/driver/d3d9/d3d9vertexbuffer.c
  src/RenderWare/driver/d3d9/d3d9vertexdeclaration.c
  src/RenderWare/driver/d3d9/d3d9vertexshader.c
  src/RenderWare/driver/d3d9/d3d9vertexshaderutils.c
  src/RenderWare/driver/d3d9/nodeD3D9AtomicAllInOne.c
  src/RenderWare/driver/d3d9/nodeD3D9SubmitNoLight.c
  src/RenderWare/driver/d3d9/nodeD3D9WorldSectorAllInOne.c
  src/RenderWare/plugin/anisot/rpanisot.c
  src/RenderWare/plugin/matfx/d3d9/effectPipesD3D9.c
  src/RenderWare/plugin/skin2/d3d9/skind3d9.c
  src/RenderWare/plugin/skin2/d3d9/skind3d9generic.c
  src/RenderWare/plugin/skin2/d3d9/skind3d9instance.c
  src/RenderWare/plugin/skin2/d3d9/skind3d9pipesshared.c
  src/RenderWare/plugin/skin2/d3d9/ssematbl.c
  src/RenderWare/plugin/skin2/d3d9/x86matbl.c
  src/RenderWare/src/badevice.c
  src/RenderWare/world/pipe/p2/mbr/native.c
  # x86 __asm (CPUID, SSE matrix maths): C forms or GCC inline asm
  src/RenderWare/driver/common/cpuext.c
  src/RenderWare/driver/common/ssematml.c
)
