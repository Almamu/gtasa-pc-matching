.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_853d00:near
extern sub_853d20:near
extern sub_853d40:near
extern sub_853d60:near
extern sub_853d80:near
extern sub_853da0:near
extern sub_853dc0:near
extern sub_853df0:near
extern unknown_libname_132:near
_DATA segment byte public use32 'DATA'
dd offset sub_853d00
dd offset sub_853d20
dd offset sub_853d40
dd offset sub_853d60
dd offset sub_853d80
dd offset sub_853da0
dd offset sub_853dc0
dd offset sub_853df0
dd offset unknown_libname_132
_DATA ends
end
