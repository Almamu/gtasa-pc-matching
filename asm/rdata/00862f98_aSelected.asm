.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aSelected
public aAction
public aEnd
public aPlayMovie
public aLoadMovie
public aSaveMovie
public aSelectCameraMode
public aSetCameraTarget
public aPositionCamera
public aWait
public aFlee
public aKill
public aGetOutCar
public aGetInCar
public aGotoWait
public aGoto_0
public aGiveWeapon
public aDeleteVehicle
public aSelectVehicle
public aMoveVehicle
public aNewVehicle
public aDeleteActor
public aSelectActor
public aMoveActor
public aNewActor
public aDoNothing
.rdata segment byte public use32 READONLY 'CONST'
aSelected:
db 053h,065h,06Ch,065h,063h,074h,065h,064h,00h,00h,00h,00h
aAction:
db 041h,063h,074h,069h,06Fh,06Eh,00h,00h
aEnd:
db 045h,04Eh,044h,00h
aPlayMovie:
db 050h,06Ch,061h,079h,020h,04Dh,06Fh,076h,069h,065h,00h,00h
aLoadMovie:
db 04Ch,06Fh,061h,064h,020h,04Dh,06Fh,076h,069h,065h,00h,00h
aSaveMovie:
db 053h,061h,076h,065h,020h,04Dh,06Fh,076h,069h,065h,00h,00h
aSelectCameraMode:
db 053h,065h,06Ch,065h,063h,074h,020h,043h,061h,06Dh,065h,072h,061h,020h,04Dh,06Fh
db 064h,065h,00h,00h
aSetCameraTarget:
db 053h,065h,074h,020h,043h,061h,06Dh,065h,072h,061h,020h,054h,061h,072h,067h,065h
db 074h,00h,00h,00h
aPositionCamera:
db 050h,06Fh,073h,069h,074h,069h,06Fh,06Eh,020h,043h,061h,06Dh,065h,072h,061h,00h
aWait:
db 057h,061h,069h,074h,00h,00h,00h,00h
aFlee:
db 046h,06Ch,065h,065h,00h,00h,00h,00h
aKill:
db 04Bh,069h,06Ch,06Ch,00h,00h,00h,00h
aGetOutCar:
db 047h,065h,074h,020h,04Fh,075h,074h,020h,043h,061h,072h,00h
aGetInCar:
db 047h,065h,074h,020h,049h,06Eh,020h,043h,061h,072h,00h,00h
aGotoWait:
db 047h,06Fh,074h,06Fh,020h,028h,077h,061h,069h,074h,029h,00h
aGoto_0:
db 047h,06Fh,074h,06Fh,00h,00h,00h,00h
aGiveWeapon:
db 047h,069h,076h,065h,020h,057h,065h,061h,070h,06Fh,06Eh,00h
aDeleteVehicle:
db 044h,065h,06Ch,065h,074h,065h,020h,056h,065h,068h,069h,063h,06Ch,065h,00h,00h
aSelectVehicle:
db 053h,065h,06Ch,065h,063h,074h,020h,056h,065h,068h,069h,063h,06Ch,065h,00h,00h
aMoveVehicle:
db 04Dh,06Fh,076h,065h,020h,056h,065h,068h,069h,063h,06Ch,065h,00h,00h,00h,00h
aNewVehicle:
db 04Eh,065h,077h,020h,056h,065h,068h,069h,063h,06Ch,065h,00h
aDeleteActor:
db 044h,065h,06Ch,065h,074h,065h,020h,041h,063h,074h,06Fh,072h,00h,00h,00h,00h
aSelectActor:
db 053h,065h,06Ch,065h,063h,074h,020h,041h,063h,074h,06Fh,072h,00h,00h,00h,00h
aMoveActor:
db 04Dh,06Fh,076h,065h,020h,041h,063h,074h,06Fh,072h,00h,00h
aNewActor:
db 04Eh,065h,077h,020h,041h,063h,074h,06Fh,072h,00h,00h,00h
aDoNothing:
db 064h,06Fh,02Dh,06Eh,06Fh,074h,068h,069h,06Eh,067h,00h,00h
.rdata ends
end
