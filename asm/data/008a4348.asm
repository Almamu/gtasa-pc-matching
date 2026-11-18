.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84a960:near
extern sub_84a980:near
extern sub_84a9a0:near
extern sub_84a9c0:near
extern sub_84a9e0:near
extern sub_84aa00:near
extern sub_84aa20:near
extern sub_84aa40:near
extern sub_84aa60:near
extern sub_84aa80:near
extern sub_84aaa0:near
extern sub_84aac0:near
extern sub_84aae0:near
extern sub_84ab00:near
extern sub_84ab20:near
extern sub_84ab40:near
extern sub_84ab60:near
extern sub_84ab80:near
_DATA segment byte public use32 'DATA'
dd offset sub_84a960
dd offset sub_84a980
dd offset sub_84a9a0
dd offset sub_84a9c0
dd offset sub_84a9e0
dd offset sub_84aa00
dd offset sub_84aa20
dd offset sub_84aa40
dd offset sub_84aa60
dd offset sub_84aa80
dd offset sub_84aaa0
dd offset sub_84aac0
dd offset sub_84aae0
dd offset sub_84ab00
dd offset sub_84ab20
dd offset sub_84ab40
dd offset sub_84ab60
dd offset sub_84ab80
_DATA ends
end
