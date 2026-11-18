.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84f380:near
extern sub_84f3a0:near
extern sub_84f3c0:near
extern sub_84f3e0:near
extern sub_84f400:near
extern sub_84f420:near
_DATA segment byte public use32 'DATA'
dd offset sub_84f380
dd offset sub_84f3a0
dd offset sub_84f3c0
dd offset sub_84f3e0
dd offset sub_84f400
dd offset sub_84f420
_DATA ends
end
