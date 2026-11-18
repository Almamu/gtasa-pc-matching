.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _3dMarker_init:near
extern sub_855250:near
extern sub_855270:near
extern sub_855290:near
extern sub_8552b0:near
extern sub_8552d0:near
extern sub_8552f0:near
_DATA segment byte public use32 'DATA'
dd offset sub_855250
dd offset sub_855270
dd offset sub_855290
dd offset sub_8552b0
dd offset sub_8552d0
dd offset sub_8552f0
dd offset _3dMarker_init
_DATA ends
end
