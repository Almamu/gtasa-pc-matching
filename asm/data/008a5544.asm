.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_853960:near
extern sub_853980:near
extern sub_8539a0:near
extern sub_8539c0:near
extern sub_8539e0:near
extern sub_853a00:near
extern sub_853a20:near
extern sub_853a40:near
extern sub_853a60:near
extern sub_853a80:near
extern sub_853aa0:near
extern sub_853ac0:near
_DATA segment byte public use32 'DATA'
dd offset sub_853960
dd offset sub_853980
dd offset sub_8539a0
dd offset sub_8539c0
dd offset sub_8539e0
dd offset sub_853a00
dd offset sub_853a20
dd offset sub_853a40
dd offset sub_853a60
dd offset sub_853a80
dd offset sub_853aa0
dd offset sub_853ac0
_DATA ends
end
