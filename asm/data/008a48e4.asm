.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern HandShaker_init:near
extern camera_init:near
extern sub_84d610:near
extern sub_84d630:near
extern sub_84d650:near
extern sub_84d670:near
extern sub_84d690:near
extern sub_84d6b0:near
extern sub_84d720:near
extern sub_84d740:near
extern sub_84d750:near
extern sub_84d770:near
_DATA segment byte public use32 'DATA'
dd offset sub_84d610
dd offset sub_84d630
dd offset sub_84d650
dd offset sub_84d670
dd offset sub_84d690
dd offset sub_84d6b0
dd offset HandShaker_init
dd offset camera_init
dd offset sub_84d720
dd offset sub_84d740
dd offset sub_84d750
dd offset sub_84d770
_DATA ends
end
