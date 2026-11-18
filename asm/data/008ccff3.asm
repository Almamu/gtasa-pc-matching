.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aAction:byte
extern aDeleteActor:byte
extern aDeleteVehicle:byte
extern aDoNothing:byte
extern aEnd:byte
extern aFlee:byte
extern aGetInCar:byte
extern aGetOutCar:byte
extern aGiveWeapon:byte
extern aGotoWait:byte
extern aGoto_0:byte
extern aKill:byte
extern aLoadMovie:byte
extern aMoveActor:byte
extern aMoveVehicle:byte
extern aNewActor:byte
extern aNewVehicle:byte
extern aPlayMovie:byte
extern aPositionCamera:byte
extern aSaveMovie:byte
extern aSelectActor:byte
extern aSelectCameraMode:byte
extern aSelectVehicle:byte
extern aSelected:byte
extern aSetCameraTarget:byte
extern aWait:byte
public gfLaRiotsLightMult
public gfTommyFatness
_DATA segment byte public use32 'DATA'
db 00h,00h,00h,00h,00h
dd offset aDoNothing
dd offset aNewActor
dd offset aMoveActor
dd offset aSelectActor
dd offset aDeleteActor
dd offset aNewVehicle
dd offset aMoveVehicle
dd offset aSelectVehicle
dd offset aDeleteVehicle
dd offset aGiveWeapon
dd offset aGoto_0
dd offset aGotoWait
dd offset aGetInCar
dd offset aGetOutCar
dd offset aKill
dd offset aFlee
dd offset aWait
dd offset aPositionCamera
dd offset aSetCameraTarget
dd offset aSelectCameraMode
dd offset aSaveMovie
dd offset aLoadMovie
dd offset aPlayMovie
dd offset aEnd
dd offset aAction
dd offset aSelected
gfLaRiotsLightMult:
db 00h,00h,080h,03Fh
gfTommyFatness:
db 00h,00h,080h,03Fh
_DATA ends
end
