.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84c370:near
extern sub_84c390:near
extern sub_84c3b0:near
extern sub_84c3d0:near
extern sub_84c3f0:near
extern sub_84c410:near
_DATA segment byte public use32 'DATA'
dd offset sub_84c370
dd offset sub_84c390
dd offset sub_84c3b0
dd offset sub_84c3d0
dd offset sub_84c3f0
dd offset sub_84c410
_DATA ends
end
