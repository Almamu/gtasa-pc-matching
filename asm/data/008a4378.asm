.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84aae0:near
extern sub_84ab00:near
extern sub_84ab20:near
extern sub_84ab40:near
extern sub_84ab60:near
extern sub_84ab80:near
_DATA segment byte public use32 'DATA'
dd offset sub_84aae0
dd offset sub_84ab00
dd offset sub_84ab20
dd offset sub_84ab40
dd offset sub_84ab60
dd offset sub_84ab80
_DATA ends
end
