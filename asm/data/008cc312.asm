.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?gszMovieToolAction@@3QBDB:byte
extern ?gszMovieToolDeleteActor@@3QBDB:byte
extern ?gszMovieToolDeleteVehicle@@3QBDB:byte
extern ?gszMovieToolDoNothing@@3QBDB:byte
extern ?gszMovieToolEnd@@3QBDB:byte
extern ?gszMovieToolFlee@@3QBDB:byte
extern ?gszMovieToolGetInCar@@3QBDB:byte
extern ?gszMovieToolGetOutCar@@3QBDB:byte
extern ?gszMovieToolGiveWeapon@@3QBDB:byte
extern ?gszMovieToolGotoWait@@3QBDB:byte
extern ?gszMovieToolGoto@@3QBDB:byte
extern ?gszMovieToolKill@@3QBDB:byte
extern ?gszMovieToolLoadMovie@@3QBDB:byte
extern ?gszMovieToolMoveActor@@3QBDB:byte
extern ?gszMovieToolMoveVehicle@@3QBDB:byte
extern ?gszMovieToolNewActor@@3QBDB:byte
extern ?gszMovieToolNewVehicle@@3QBDB:byte
extern ?gszMovieToolPlayMovie@@3QBDB:byte
extern ?gszMovieToolPositionCamera@@3QBDB:byte
extern ?gszMovieToolSaveMovie@@3QBDB:byte
extern ?gszMovieToolSelectActor@@3QBDB:byte
extern ?gszMovieToolSelectCameraMode@@3QBDB:byte
extern ?gszMovieToolSelectVehicle@@3QBDB:byte
extern ?gszMovieToolSelected@@3QBDB:byte
extern ?gszMovieToolSetCameraTarget@@3QBDB:byte
extern ?gszMovieToolWait@@3QBDB:byte
_DATA segment byte public use32 'DATA'
db 00h,00h,00h,00h,00h,00h
dd offset ?gszMovieToolDoNothing@@3QBDB
dd offset ?gszMovieToolNewActor@@3QBDB
dd offset ?gszMovieToolMoveActor@@3QBDB
dd offset ?gszMovieToolSelectActor@@3QBDB
dd offset ?gszMovieToolDeleteActor@@3QBDB
dd offset ?gszMovieToolNewVehicle@@3QBDB
dd offset ?gszMovieToolMoveVehicle@@3QBDB
dd offset ?gszMovieToolSelectVehicle@@3QBDB
dd offset ?gszMovieToolDeleteVehicle@@3QBDB
dd offset ?gszMovieToolGiveWeapon@@3QBDB
dd offset ?gszMovieToolGoto@@3QBDB
dd offset ?gszMovieToolGotoWait@@3QBDB
dd offset ?gszMovieToolGetInCar@@3QBDB
dd offset ?gszMovieToolGetOutCar@@3QBDB
dd offset ?gszMovieToolKill@@3QBDB
dd offset ?gszMovieToolFlee@@3QBDB
dd offset ?gszMovieToolWait@@3QBDB
dd offset ?gszMovieToolPositionCamera@@3QBDB
dd offset ?gszMovieToolSetCameraTarget@@3QBDB
dd offset ?gszMovieToolSelectCameraMode@@3QBDB
dd offset ?gszMovieToolSaveMovie@@3QBDB
dd offset ?gszMovieToolLoadMovie@@3QBDB
dd offset ?gszMovieToolPlayMovie@@3QBDB
dd offset ?gszMovieToolEnd@@3QBDB
dd offset ?gszMovieToolAction@@3QBDB
dd offset ?gszMovieToolSelected@@3QBDB
_DATA ends
end
