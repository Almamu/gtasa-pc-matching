.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_855a00:near
extern sub_855a20:near
extern sub_855a40:near
extern sub_855a60:near
extern sub_855a80:near
extern sub_855aa0:near
_DATA segment byte public use32 'DATA'
dd offset sub_855a00
dd offset sub_855a20
dd offset sub_855a40
dd offset sub_855a60
dd offset sub_855a80
dd offset sub_855aa0
_DATA ends
end
