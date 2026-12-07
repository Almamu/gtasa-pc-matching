# 2026-11-14: FAKEMATCH tags checked against the cleanup issues (solo72)

**Done.** Every `FAKEMATCH` in `src/` (`git grep -n -i fakematch -- src`, which catches `FAKEMATCH (#N)`, `FAKEMATCH #N`
and `/* ... */` forms) checked against every `cleanup` issue, open and closed (421 issues, 127 open before this pass, 125
after). There were 214 references to 128 issue numbers: 195 tags of the form `FAKEMATCH (#N)` and 19 mentions in prose
or history notes (`... FAKEMATCH #N ...`). No PRs were open, so nothing was off limits.

- **Tags pointing at closed issues:** sa_modern#2323 (train.cpp) and sa_modern#2426 (PedGeometryAnalyser.cpp). Both are history notes
  ("the three reference locals FAKEMATCH sa_modern#2323 had are gone"), and sa_modern#2435 removed both workarounds, so the issues stay
  closed. Of the two solo54 found, sa_modern#2055 is open and tagged in FightHitCar. sa_modern#544 was closed again by sa_modern#2468 (the
  onLeft local is gone) and has no reference left.
- **Tags pointing at something that isn't a cleanup issue** (listed for the maintainer):
  - sa_modern#1980 (Camera.cpp:389 (at 0147ad985), the gHandShaker pad for Process_DW_CamManCam) is a merged PR, not an issue. No
    cleanup issue covers that pad.
  - sa_modern#2011 (DoDoomAiming, SetupSuspensionLines) and sa_modern#2316 (rpmatfx.c) are open FAKEMATCH issues with no `cleanup` label.
- **Open cleanup issues with no tag:**
  - sa_modern#853: closed. sa_modern#990 removed the pad (e3f63a096).
  - sa_modern#967: closed. sa_modern#1845 made LastMaterialFlags static, and sa_modern#2461 made the five setters static.
  - sa_modern#2193: the workaround is still in TaskPlayer.cpp, described in comments with no tag. Its two comments now start
    `FAKEMATCH (sa_modern#2193):` (PlayerControlFighter, and CTaskSimpleSwim::ProcessControlInput). Comment text only, no
    line moved.
  - sa_modern#2086 (pad): listed. Its two pads, Stats.cpp's for ConstructStatLine and Init_overlay.cpp's for LoadHandlingData,
    are tagged sa_modern#1259 and sa_modern#1600. Either the tags move to sa_modern#2086, or sa_modern#2086 is closed as a duplicate.
- **Untagged `FAKEMATCH:` comments:** none. The six lines without a number are all prose ("would be a FAKEMATCH",
  "Never 0, so no FAKEMATCH: ...", "(FAKEMATCH" broken across a line before `sa_modern#563)`).
- **Pad issues:** sa_modern#1259, sa_modern#1602, sa_modern#1157, sa_modern#1600, sa_modern#2103 and sa_modern#2205 are open and tagged. sa_modern#2086 is open with no tag (above).
  sa_modern#1980 is a PR (above).

**Next.** The maintainer decides on sa_modern#1980 (open a cleanup issue for the Camera gHandShaker pad and renumber the tag),
sa_modern#2011 and sa_modern#2316 (add the `cleanup` label) and sa_modern#2086 (renumber the tags or close it as a duplicate).

## The table

Function names come from a brace-depth scan. "file scope, before F" means a tag above a function or on a pad.
"(mention)" means a prose or history reference, not a `FAKEMATCH (#N):` tag.

| Issue | State | Tags (file:line, function) | Action |
|---|---|---|---|
| sa_modern#454 | open | Game/Core/Ropes.cpp:638 (at 0147ad985) CRope::Update<br>Game/Peds/PedGeometryAnalyser.cpp:1421 (at 0147ad985) CPedGeometryAnalyser::LiesInsideBoundingBox<br>Game/Peds/PedGeometryAnalyser.cpp:1455 (at 0147ad985) CPedGeometryAnalyser::IsEntityBlockingTarget | OK |
| sa_modern#457 | open | RenderWare/tool/bmp/rtbmp.c:56 (at 0147ad985) file scope, before RtBMPImageRead | OK |
| sa_modern#459 | open | RenderWare/bacamera.c:47 (at 0147ad985) CameraUpdateZShiftScale | OK |
| sa_modern#492 | open | Game/Peds/CopPed.cpp:175 (at 0147ad985) CCopPed::AddCriminalToKill | OK |
| sa_modern#529 | open | RenderWare/plugin/skin2/rpskin.c:299 (at 0147ad985) SkinAtomicConstructor | OK |
| sa_modern#533 | open | Game/Animation/AnimBlendClumpData.h:81 (at 0147ad985) file scope | OK |
| sa_modern#563 | open | RenderWare/driver/d3d9/d3d9vertexdeclaration.c:342 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstV3d<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:562 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstV3dComp<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:813 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstV3dMorph (mention)<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1077 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstV2d<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1321 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstIndices<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1392 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstIndicesRemap<br>RenderWare/world/bageomet.c:538 (at 0147ad985) file scope, before RpGeometryCreate (mention)<br>RenderWare/world/bageomet.c:1034 (at 0147ad985) file scope, before RpGeometryStreamRead | OK |
| sa_modern#614 | open | Game/Pipes/CarFXRenderer.cpp:126 (at 0147ad985) CCarFXRenderer::InitialiseDirtTexture | OK |
| sa_modern#628 | open | Game/ModelInfo/ClumpModelInfo.cpp:148 (at 0147ad985) CClumpModelInfo::SetClump | OK |
| sa_modern#775 | open | Game/SaveLoad/GenericGameStorage_overlap.cpp:700 (at 0147ad985) CGenericGameStorage::GetCurrentVersionNumber | OK |
| sa_modern#795 | open | Game/Clothes/ClothesBuilder.cpp:64 (at 0147ad985) file scope, before WriteRaster<br>Game/Clothes/ClothesBuilder.cpp:1283 (at 0147ad985) CClothesBuilder::ConstructTextures | OK |
| sa_modern#798 | open | Game/Renderer/clouds.cpp:860 (at 0147ad985) CClouds::VolumetricClouds_Create | OK |
| sa_modern#802 | open | Game/Audio/AEPoliceScannerAudioEntity.cpp:1 (at 0147ad985) file scope | OK |
| sa_modern#811 | open | Game/FrontEnd/Frontend_PC.cpp:2343 (at 0147ad985) CMenuManager::UserInput | OK |
| sa_modern#821 | open | RenderWare/plcore/resmem.c:33 (at 0147ad985) file scope, before splitBlock | OK |
| sa_modern#831 | open | Game/Renderer/Shadows.cpp:625 (at 0147ad985) CShadows::StoreShadowForPedObject | OK |
| sa_modern#837 | open | Game/Pipes/MBR/CustomCarEnvMapPipeline.cpp:624 (at 0147ad985) file scope, before D3D9Render<br>Game/Pipes/MBR/CustomCarEnvMapPipeline.cpp:789 (at 0147ad985) file scope, before CCustomCarEnvMapPipeline::CustomPipeRenderCB (mention) | OK |
| sa_modern#853 | closed (by solo72) | (none) | Closed: sa_modern#990 (e3f63a096) removed the pad, and the note at AEPoliceScannerAudioEntity.cpp:5 (at 0147ad985) records it. |
| sa_modern#877 | open | Game/Vehicles/boat.cpp:181 (at 0147ad985) CBoat::PreRender | OK |
| sa_modern#878 | open | Game/Pipes/PC_PlantsMgr.cpp:175 (at 0147ad985) CPlantMgr::UpdateAmbientColor | OK |
| sa_modern#967 | closed (by solo72) | (none) | Closed: sa_modern#1845 made LastMaterialFlags static, and sa_modern#2461 made the five setters static and removed their tags. |
| sa_modern#973 | open | Game/Core/TimeCycle.h:230 (at 0147ad985) file scope | OK |
| sa_modern#983 | open | Game/Task/TaskCar.cpp:2248 (at 0147ad985) CTaskComplexLeaveCar::CreateNextSubTask | OK |
| sa_modern#993 | open | RenderWare/driver/d3d9/d3d9device.c:601 (at 0147ad985) D3D9System<br>RenderWare/driver/d3d9/d3d9device.c:781 (at 0147ad985) D3D9DeviceSystemStop | OK |
| sa_modern#1032 | open | RenderWare/driver/d3d9/D3D9lights.c:487 (at 0147ad985) rwD3D9LightsEnable | OK |
| sa_modern#1038 | open | Game/Task/TaskCarUtils.cpp:395 (at 0147ad985) CCarEnterExit::IsCarQuickJackPossible | OK |
| sa_modern#1062 | open | Game/Control/replay.cpp:128 (at 0147ad985) file scope, before sub_45b170<br>Game/Control/replay.cpp:186 (at 0147ad985) file scope, before sub_45b4d0<br>Game/Control/replay.cpp:243 (at 0147ad985) file scope, before sub_45c940<br>Game/Control/replay.cpp:409 (at 0147ad985) file scope, before CPacketVehicleUpdate::sub_45BF70<br>Game/Control/replay.cpp:639 (at 0147ad985) file scope, before CReplay::ProcessPedUpdate<br>Game/Control/replay.cpp:1360 (at 0147ad985) file scope, before CReplay::RecordThisFrame<br>Game/Control/replay.cpp:2025 (at 0147ad985) file scope, before CReplay::PlayBackThisFrameInterpolation | OK |
| sa_modern#1067 | open | Game/Peds/PedIntelligence.cpp:2050 (at 0147ad985) CPedStuckChecker::TestPedStuck | OK |
| sa_modern#1075 | open | Game/Vehicles/Automobile.cpp:4801 (at 0147ad985) CAutomobile::SpawnFlyingComponent | OK |
| sa_modern#1082 | open | Game/Peds/Population.cpp:1637 (at 0147ad985) CPopulation::PickRiotRoadBlockCar<br>Game/Peds/Population.cpp:1651 (at 0147ad985) CPopulation::PickRiotRoadBlockCar | OK |
| sa_modern#1118 | open | Game/Control/script.cpp:2780 (at 0147ad985) CRunningScript::ProcessCommands0To99 | OK |
| sa_modern#1153 | open | Game/Core/Physical.cpp:604 (at 0147ad985) CPhysical::ApplyCollision | OK |
| sa_modern#1157 | open | Game/Core/Camera.cpp:362 (at 0147ad985) file scope, before CEntity::GetBoundRadius<br>Game/EventHandler/EventHandler.cpp:1 (at 0147ad985) file scope | Pad issue: open and tagged. |
| sa_modern#1162 | open | Game/Vehicles/Vehicle.cpp:2935 (at 0147ad985) CVehicle::SpecialEntityCalcCollisionSteps | OK |
| sa_modern#1163 | open | Game/Vehicles/Vehicle.cpp:3339 (at 0147ad985) CVehicle::AddWaterSplashParticles | OK |
| sa_modern#1164 | open | Game/Weapons/Weapon.cpp:1825 (at 0147ad985) CWeapon::TakePhotograph | OK |
| sa_modern#1208 | open | Game/Peds/PlayerPed.cpp:2648 (at 0147ad985) CPlayerPed::ProcessControl | OK |
| sa_modern#1223 | open | Game/Core/Camera.cpp:9481 (at 0147ad985) CCam::Process_DW_CamManCam<br>Game/Core/Camera.cpp:10152 (at 0147ad985) CCam::Process_DW_BirdyCam | OK |
| sa_modern#1233 | open | Game/EventHandler/EventHandler.cpp:3177 (at 0147ad985) CEventHandler::ComputePedCollisionWithPlayerResponse | OK |
| sa_modern#1259 | open | Game/Core/Stats.cpp:49 (at 0147ad985) file scope | Pad issue: open and tagged. |
| sa_modern#1270 | open | Game/Renderer/glass.cpp:251 (at 0147ad985) CGlass::FindWindowSectorList | OK |
| sa_modern#1273 | open | Game/Control/script3.cpp:770 (at 0147ad985) CRunningScript::ProcessCommands700To799<br>Game/Control/script3.cpp:810 (at 0147ad985) CRunningScript::ProcessCommands700To799 | OK |
| sa_modern#1328 | open | Game/Control/carctrl.cpp:516 (at 0147ad985) file scope, before CCarCtrl::FindPercDependingOnDistToLink<br>Game/Control/carctrl.cpp:2949 (at 0147ad985) file scope, before CCarCtrl::GetAIHeliToAttackPlayer | OK |
| sa_modern#1525 | open | Game/Renderer/StencilShadows.cpp:543 (at 0147ad985) file scope, before ListEntitiesInList<br>Game/Renderer/StencilShadows.cpp:670 (at 0147ad985) file scope, before sub_710ba0 | OK |
| sa_modern#1600 | open | Game/Core/Init_overlay.cpp:1 (at 0147ad985) file scope | Pad issue: open and tagged. |
| sa_modern#1602 | open | Game/Peds/PedGroup.cpp:1 (at 0147ad985) file scope, before PedGroupMembership::CPedGroupMembership | Pad issue: open and tagged. |
| sa_modern#1622 | open | Game/FrontEnd/hud.cpp:1470 (at 0147ad985) CHud::DrawPlayerInfo | OK |
| sa_modern#1640 | open | Game/Vehicles/Automobile.cpp:2607 (at 0147ad985) CAutomobile::ProcessSwingingDoor | OK |
| sa_modern#1684 | open | Game/Peds/PedGeometryAnalyser.cpp:1236 (at 0147ad985) CPedGeometryAnalyser::CanPedJumpObstacle | OK |
| sa_modern#1689 | open | Game/Vehicles/Automobile.cpp:3582 (at 0147ad985) CAutomobile::VehicleDamage | OK |
| sa_modern#1691 | open | Game/Pipes/MBR/CustomCarEnvMapPipeline.cpp:1106 (at 0147ad985) CCustomCarEnvMapPipeline::SetFxEnvTexture<br>Game/Vehicles/Vehicle.cpp:6162 (at 0147ad985) CVehicle::BladeColSectorList<br>Game/Vehicles/Vehicle.cpp:6486 (at 0147ad985) CVehicle::DoBoatSplashes | OK |
| sa_modern#1751 | open | Game/Event/EventSources.cpp:26 (at 0147ad985) CEventSource::ComputeEventSourceType<br>Game/Task/TaskBasic.cpp:3294 (at 0147ad985) CTaskComplexUsePairedAttractor::CreateSubTask<br>Game/Task/TaskSecondary.cpp:331 (at 0147ad985) CTaskSimpleAffectSecondaryBehaviour::ProcessPed | OK |
| sa_modern#1766 | open | Game/Control/pathfind.cpp:936 (at 0147ad985) CPathFind::GeneratePedCreationCoors<br>Game/Core/Camera.cpp:1434 (at 0147ad985) CCam::Process_Editor<br>Game/Core/Camera.cpp:3891 (at 0147ad985) CCam::Process_DW_PlaneCam2<br>Game/Core/World.cpp:818 (at 0147ad985) file scope, before CWorld::GetIsLineOfSightClear (mention)<br>Game/Core/World.cpp:904 (at 0147ad985) CWorld::GetIsLineOfSightClear<br>Game/Core/World.cpp:997 (at 0147ad985) CWorld::GetIsLineOfSightClear<br>Game/Core/World.cpp:3680 (at 0147ad985) file scope, before CWorld::ProcessLineOfSight (mention)<br>Game/Core/World.cpp:3762 (at 0147ad985) CWorld::ProcessLineOfSight<br>Game/Core/World.cpp:3851 (at 0147ad985) CWorld::ProcessLineOfSight<br>Game/Core/cutscenecamera.cpp:203 (at 0147ad985) FindSplinePathPositionFloat<br>Game/FrontEnd/hud.cpp:1183 (at 0147ad985) CHud::DrawCrossHairs<br>Game/FrontEnd/hud.cpp:2031 (at 0147ad985) CHud::DrawSubtitles<br>Game/FrontEnd/hud.cpp:2382 (at 0147ad985) file scope, before CHud::DrawHelpText<br>Game/FrontEnd/loadingscreen.cpp:184 (at 0147ad985) CLoadingScreen::GetClockTime<br>Game/Task/TaskGoTo.cpp:2839 (at 0147ad985) CTaskComplexWanderStandard::LookForChatPartners<br>Game/Vehicles/Vehicle.cpp:3897 (at 0147ad985) CVehicle::ProcessBoatControl<br>Game/Vehicles/Vehicle.cpp:6871 (at 0147ad985) CVehicle::AddSingleWheelParticles<br>Game/Weapons/Weapon.cpp:1568 (at 0147ad985) CWeapon::DoBulletImpact<br>Game/Weapons/Weapon.cpp:1760 (at 0147ad985) CWeapon::DoBulletImpact | OK |
| sa_modern#1772 | open | RenderWare/driver/common/cpuext.c:417 (at 0147ad985) file scope, before _rwCPUHave3DNow | OK |
| sa_modern#1790 | open | Game/Task/TaskSeekEntity.cpp:25 (at 0147ad985) file scope, before CEntitySeekPosCalculatorXYOffset::ComputeEntitySeekPos | OK |
| sa_modern#1803 | open | Game/Control/replay.cpp:1369 (at 0147ad985) CReplay::RecordThisFrame<br>Game/win/osw.cpp:2282 (at 0147ad985) diPadInit | OK |
| sa_modern#1855 | open | Game/Core/Camera.cpp:6960 (at 0147ad985) file scope, before CCamera::ImproveNearClip | OK |
| sa_modern#1877 | open | RenderWare/world/baclump.c:741 (at 0147ad985) _rpAtomicResyncInterpolatedSphere | OK |
| sa_modern#1893 | open | RenderWare/batextur.c:229 (at 0147ad985) RwTextureCreate | OK |
| sa_modern#1936 | open | RenderWare/tool/slerp/rtslerp.c:170 (at 0147ad985) RtSlerpGetMatrix | OK |
| sa_modern#1937 | open | RenderWare/plcore/bavector.c:162 (at 0147ad985) file scope, before VectorMultPoint (mention)<br>RenderWare/plcore/bavector.c:171 (at 0147ad985) VectorMultPoint<br>RenderWare/plcore/bavector.c:186 (at 0147ad985) VectorMultPoint<br>RenderWare/plcore/bavector.c:196 (at 0147ad985) file scope, before VectorMultVectors (mention)<br>RenderWare/plcore/bavector.c:207 (at 0147ad985) VectorMultVectors<br>RenderWare/plcore/bavector.c:238 (at 0147ad985) VectorMultVector | OK |
| sa_modern#1973 | open | RenderWare/plugin/skin2/d3d9/skind3d9instance.c:35 (at 0147ad985) file scope, before rxD3D9SkinInstance | OK |
| sa_modern#1980 | PR | Game/Core/Camera.cpp:389 (at 0147ad985) file scope, before CEntity::GetBoundRadius | Not an issue: sa_modern#1980 is a merged PR (the Camera pad it replaced). No cleanup issue exists for the gHandShaker pad. Listed for the maintainer. |
| sa_modern#1985 | open | Game/Vehicles/Automobile.cpp:6759 (at 0147ad985) file scope, before DotProductUnbracketed | OK |
| sa_modern#2011 | open, no cleanup label | Game/Vehicles/Automobile.cpp:3105 (at 0147ad985) CAutomobile::SetupSuspensionLines<br>Game/Weapons/Weapon.cpp:2761 (at 0147ad985) CWeapon::DoDoomAiming | Open, but not labelled `cleanup`. Listed for the maintainer. |
| sa_modern#2012 | open | Game/Objects/BreakObject.cpp:361 (at 0147ad985) BreakObject_c::SetBreakInfo | OK |
| sa_modern#2035 | open | Game/RwStuff/RwCam.cpp:533 (at 0147ad985) file scope, before GetTexturePoolsMemoryUsed | OK |
| sa_modern#2038 | open | Game/Renderer/specialfx.cpp:881 (at 0147ad985) file scope, before CCheckpoints::Update | OK |
| sa_modern#2045 | open | RenderWare/batextur.c:550 (at 0147ad985) file scope, before _rwTextureOpen | OK |
| sa_modern#2055 | open | Game/Task/TaskAttack.cpp:667 (at 0147ad985) CTaskSimpleFight::FightHitCar | OK |
| sa_modern#2086 | open | (none) | Pad issue. Both of its pads are tagged sa_modern#1259 (Stats.cpp) and sa_modern#1600 (Init_overlay.cpp), whose own functions no longer need them. Listed for the maintainer: either move the tags to sa_modern#2086, or close sa_modern#2086 as a duplicate. |
| sa_modern#2099 | open | Game/Core/Entity.cpp:831 (at 0147ad985) CEntity::PreRender | OK |
| sa_modern#2101 | open | Game/Vehicles/train.cpp:1614 (at 0147ad985) CTrain::DoTrainGenerationAndRemoval | OK |
| sa_modern#2103 | open | Game/Control/carctrl.cpp:332 (at 0147ad985) CCarCtrl::ChoosePoliceCarModel<br>Game/Core/Camera.cpp:609 (at 0147ad985) file scope, before CCam::Using3rdPersonMouseCam<br>Game/Core/Camera.cpp:9906 (at 0147ad985) CCam::Process_DW_HeliChaseCam<br>Game/Interiors/InteriorGroup.cpp:755 (at 0147ad985) InteriorGroup_c::SetupHousePeds | Pad issue: open and tagged. |
| gtasa-windows-matching#1 | open | Game/Control/carctrl.cpp:4213 (at 0147ad985) file scope, before CCarCtrl::PickNextNodeToChaseCar (mention)<br>Game/Control/carctrl.cpp:4432 (at 0147ad985) CCarCtrl::PickNextNodeToFollowPath | OK |
| sa_modern#2113 | open | Game/FrontEnd/Frontend.cpp:3098 (at 0147ad985) CMenuManager::ProcessFileActions | OK |
| sa_modern#2116 | open | Game/Core/Physical.cpp:2108 (at 0147ad985) CPhysical::ApplyCollision | OK |
| sa_modern#2129 | open | Game/Control/carctrl.cpp:3211 (at 0147ad985) CCarCtrl::GenerateCarCreationCoors2 | OK |
| sa_modern#2145 | open | Game/Task/TaskAttack.cpp:2548 (at 0147ad985) CTaskSimpleUseGun::ProcessPed | OK |
| sa_modern#2149 | open | Game/Control/carctrl.cpp:3623 (at 0147ad985) CCarCtrl::TestCollisionBetween2MovingRects | OK |
| sa_modern#2151 | open | Game/Peds/PedGeometryAnalyser.cpp:500 (at 0147ad985) CPedGeometryAnalyser::ComputeRouteRoundEntityBoundingBox<br>Game/Peds/PedGeometryAnalyser.cpp:687 (at 0147ad985) CPedGeometryAnalyser::ComputeRouteRoundEntityBoundingBox | OK |
| sa_modern#2155 | open | Game/Vehicles/Bike.cpp:709 (at 0147ad985) file scope, before CBike::ProcessControl (mention)<br>Game/Vehicles/Bike.cpp:1215 (at 0147ad985) CBike::ProcessControl | OK |
| sa_modern#2163 | open | Game/Peds/Ped.cpp:3096 (at 0147ad985) CPed::ProcessEntityCollision | OK |
| sa_modern#2165 | open | Game/Vehicles/Vehicle.cpp:5965 (at 0147ad985) CVehicle::DoHeadLightBeam | OK |
| sa_modern#2167 | open | RenderWare/driver/d3d9/d3d9rendst.c:437 (at 0147ad985) file scope, before nlined_7fcac0<br>RenderWare/driver/d3d9/d3d9rendst.c:578 (at 0147ad985) rwD3D9RenderStateOpen<br>RenderWare/driver/d3d9/d3d9rendst.c:713 (at 0147ad985) rwD3D9RenderStateReset | OK |
| sa_modern#2181 | open | Game/Control/pedpath.cpp:255 (at 0147ad985) CPedPath::CalcPedRoute | OK |
| sa_modern#2182 | open | Game/Control/pedpath.cpp:338 (at 0147ad985) CPedPath::CalcPedRoute | OK |
| sa_modern#2193 | open | Game/Task/TaskPlayer.cpp:1001 (at 0147ad985) CTaskSimplePlayerOnFoot::PlayerControlFighter<br>Game/Task/TaskPlayer.cpp:1558 (at 0147ad985) CTaskSimpleSwim::ProcessControlInput | Tags added at both sites (PlayerControlFighter and CTaskSimpleSwim::ProcessControlInput). The workaround was already described in untagged comments. |
| sa_modern#2194 | open | Game/Core/Pad.cpp:1443 (at 0147ad985) CPad::GetWeapon | OK |
| sa_modern#2197 | open | Game/FrontEnd/hud.cpp:1116 (at 0147ad985) CHud::DrawCrossHairs<br>Game/FrontEnd/hud.cpp:1183 (at 0147ad985) CHud::DrawCrossHairs<br>Game/FrontEnd/hud.cpp:1247 (at 0147ad985) CHud::DrawCrossHairs | OK |
| sa_modern#2205 | open | Game/Core/Camera.cpp:628 (at 0147ad985) file scope, before CCam::Using3rdPersonMouseCam | Pad issue: open and tagged. |
| sa_modern#2206 | open | Game/Renderer/specialfx.cpp:1924 (at 0147ad985) CBrightLights::Render | OK |
| sa_modern#2216 | open | Game/Core/Camera.cpp:8668 (at 0147ad985) CCam::Process_AimWeapon | OK |
| sa_modern#2237 | open | Game/Task/TaskFlee.cpp:412 (at 0147ad985) file scope, before CTaskComplexSmartFleePoint::ControlSubTask | OK |
| sa_modern#2238 | open | Game/ModelInfo/VehicleModelInfo.cpp:237 (at 0147ad985) file scope, before CVehicleModelInfo::CreateInstance | OK |
| sa_modern#2239 | open | Game/Core/Camera.cpp:1140 (at 0147ad985) CCam::Process_Cam_TwoPlayer_InCarAndShooting | OK |
| sa_modern#2244 | open | Game/Renderer/occlusion.cpp:546 (at 0147ad985) file scope, before CEntity::IsEntityOccluded | OK |
| sa_modern#2246 | open | Game/Core/Camera.cpp:7579 (at 0147ad985) file scope, before CCamera::TryToStartNewCamMode | OK |
| sa_modern#2251 | open | Game/Vehicles/Automobile.cpp:8441 (at 0147ad985) CPed::MakeTyresMuddySectorList | OK |
| sa_modern#2252 | open | Game/win/osw.cpp:3278 (at 0147ad985) WinMain | OK |
| sa_modern#2264 | open | Game/Task/TaskGoTo.cpp:1425 (at 0147ad985) file scope, before CTaskComplexFollowNodeRoute::CalcGoToTaskType (mention)<br>Game/Task/TaskGoTo.cpp:1435 (at 0147ad985) CTaskComplexFollowNodeRoute::CalcGoToTaskType | OK |
| sa_modern#2265 | open | RenderWare/driver/d3d9/d3d9vertexdeclaration.c:812 (at 0147ad985) file scope, before rpD3D9VertexDeclarationInstV3dMorph<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1004 (at 0147ad985) rpD3D9VertexDeclarationInstV3dMorph<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1021 (at 0147ad985) rpD3D9VertexDeclarationInstV3dMorph<br>RenderWare/driver/d3d9/d3d9vertexdeclaration.c:1059 (at 0147ad985) rpD3D9VertexDeclarationInstV3dMorph | OK |
| sa_modern#2269 | open | Game/Weapons/Weapon.cpp:2713 (at 0147ad985) CWeapon::FireSniper | OK |
| sa_modern#2275 | open | RenderWare/plcore/bamatrix.c:19 (at 0147ad985) file scope, before MatrixMultiply | OK |
| sa_modern#2287 | open | RenderWare/plcore/bamatrix.c:572 (at 0147ad985) file scope, before RwMatrixRotateOneMinusCosineSine | OK |
| sa_modern#2291 | open | RenderWare/bacamera.c:212 (at 0147ad985) file scope, before CameraBuildPerspViewMatrix<br>RenderWare/bacamera.c:374 (at 0147ad985) file scope, before CameraBuildParallelViewMatrix | OK |
| sa_modern#2302 | open | Game/Audio/AEVehicleAudioEntity.cpp:7384 (at 0147ad985) CAEVehicleAudioEntity::ProcessAIHeli<br>Game/Audio/AEVehicleAudioEntity.cpp:7449 (at 0147ad985) CAEVehicleAudioEntity::ProcessAIHeli | OK |
| gtasa-windows-matching#2 | open | Game/Peds/Ped.cpp:1132 (at 0147ad985) file scope, before CPed::PositionPedOutOfCollision (mention)<br>Game/Peds/Ped.cpp:1312 (at 0147ad985) CPed::PositionPedOutOfCollision | OK |
| sa_modern#2316 | open, no cleanup label | RenderWare/plugin/matfx/rpmatfx.c:481 (at 0147ad985) file scope, before MatFXMaterialCopy (mention)<br>RenderWare/plugin/matfx/rpmatfx.c:720 (at 0147ad985) file scope, before MatFXMaterialStreamRead | Open, but not labelled `cleanup`. Listed for the maintainer. |
| sa_modern#2323 | closed | Game/Vehicles/train.cpp:319 (at 0147ad985) file scope, before CTrain::ProcessControl (mention)<br>Game/Vehicles/train.cpp:322 (at 0147ad985) file scope, before CTrain::ProcessControl (mention) | Closed by sa_modern#2435, which removed the workaround. Both mentions are history notes, not tags. Nothing to do. |
| sa_modern#2325 | open | RenderWare/plcore/bavector.c:116 (at 0147ad985) file scope, before VectorMultPoints | OK |
| sa_modern#2329 | open | Game/Audio/AEVehicleAudioEntity.cpp:5020 (at 0147ad985) file scope, before CAEVehicleAudioEntity::ProcessDummyJet<br>Game/Audio/AEVehicleAudioEntity.cpp:6169 (at 0147ad985) file scope, before CAEVehicleAudioEntity::ProcessPlayerJet | OK |
| sa_modern#2331 | open | Game/FrontEnd/Radar.cpp:1980 (at 0147ad985) CRadar::DrawEntityBlip | OK |
| sa_modern#2335 | open | Game/Audio/AEPedSpeechAudioEntity.cpp:564 (at 0147ad985) CAEPedSpeechAudioEntity::RequestPedConversation | OK |
| sa_modern#2340 | open | Game/Audio/AESoundManager.cpp:565 (at 0147ad985) file scope, before CAESoundManager::Service (mention)<br>Game/Audio/AESoundManager.cpp:842 (at 0147ad985) CAESoundManager::Service<br>Game/Audio/AESoundManager.cpp:857 (at 0147ad985) CAESoundManager::Service | OK |
| sa_modern#2344 | open | Game/Collision/Collision.cpp:2307 (at 0147ad985) file scope, before CCollision::ProcessColModels (mention)<br>Game/Collision/Collision.cpp:2597 (at 0147ad985) CCollision::ProcessColModels<br>Game/Collision/Collision.cpp:2627 (at 0147ad985) CCollision::ProcessColModels | OK |
| sa_modern#2345 | open | Game/Vehicles/Bike.cpp:711 (at 0147ad985) file scope, before CBike::ProcessControl (mention)<br>Game/Vehicles/Bike.cpp:726 (at 0147ad985) CBike::ProcessControl | OK |
| sa_modern#2351 | open | Game/Control/script7.cpp:95 (at 0147ad985) CRunningScript::ProcessCommands1200To1299 | OK |
| sa_modern#2356 | open | Game/Peds/PlayerPed.cpp:693 (at 0147ad985) file scope, before CPlayerPed::ProcessAnimGroups | OK |
| sa_modern#2371 | open | Game/Vehicles/Planes.cpp:897 (at 0147ad985) file scope (mention)<br>Game/Vehicles/Planes.cpp:962 (at 0147ad985) CPlane::PreRender<br>Game/Vehicles/Planes.cpp:1166 (at 0147ad985) CPlane::PreRender | OK |
| sa_modern#2387 | open | Game/Effects/fxEmitter.cpp:376 (at 0147ad985) FxEmitterBP_c::Render<br>Game/FrontEnd/Frontend_PC.cpp:902 (at 0147ad985) CMenuManager::DrawContollerScreenExtraText<br>Game/Peds/PedGeometryAnalyser.cpp:1393 (at 0147ad985) CPedGeometryAnalyser::ComputeClearTarget<br>Game/Peds/PedIntelligence.cpp:1831 (at 0147ad985) CInterestingEvents::Add | OK |
| sa_modern#2390 | open | Game/Pipes/MBR/CustomCarEnvMapPipeline.cpp:1447 (at 0147ad985) CCustomCarEnvMapPipeline::pluginEnvMatStreamWriteCB | OK |
| sa_modern#2396 | open | Game/Vehicles/door.cpp:142 (at 0147ad985) CDoor::Process | OK |
| sa_modern#2397 | open | Game/Renderer/Coronas.cpp:335 (at 0147ad985) CCoronas::Render<br>Game/Renderer/font.cpp:1223 (at 0147ad985) CFont::ParseToken<br>Game/Task/TaskAttack.cpp:7049 (at 0147ad985) CTaskSimpleGangDriveBy::AimGun | OK |
| sa_modern#2403 | open | Game/Weapons/Weapon.cpp:1770 (at 0147ad985) CWeapon::DoBulletImpact | OK |
| sa_modern#2426 | closed | Game/Peds/PedGeometryAnalyser.cpp:198 (at 0147ad985) file scope, before CPedGeometryAnalyser::ComputeEntityBoundingBoxCornersUncached (mention) | Closed by sa_modern#2435, which removed the workaround. The mention is a history note in a draft. Nothing to do. |
| sa_modern#2429 | open | Game/Control/carctrl.cpp:1710 (at 0147ad985) CCarCtrl::FlyAIPlaneInCertainDirection | OK |
| sa_modern#2433 | open | Game/Audio/AERadioTrackManager.cpp:1320 (at 0147ad985) CAERadioTrackManager::UpdateRadioVolumes | OK |
| sa_modern#2437 | open | Game/Peds/Ped.cpp:3231 (at 0147ad985) CPed::ProcessEntityCollision | OK |
| sa_modern#2443 | open | Game/Collision/Collision.cpp:2563 (at 0147ad985) CCollision::ProcessColModels<br>Game/Vehicles/Bike.cpp:1243 (at 0147ad985) CBike::ProcessControl | OK |
| sa_modern#2448 | open | Game/Control/script6.cpp:928 (at 0147ad985) CRunningScript::ProcessCommands1100To1199 | OK |
| gtasa-windows-matching#3 | open | RenderWare/driver/d3d9/d3d9rendst.c:1429 (at 0147ad985) file scope, before wD3D9SetRenderStateInline | OK |
