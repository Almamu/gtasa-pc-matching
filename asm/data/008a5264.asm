.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_8522c0:near
extern sub_8522e0:near
extern sub_852300:near
extern sub_852320:near
extern sub_852340:near
extern sub_852360:near
_DATA segment byte public use32 'DATA'
dd offset sub_8522c0
dd offset sub_8522e0
dd offset sub_852300
dd offset sub_852320
dd offset sub_852340
dd offset sub_852360
_DATA ends
end
