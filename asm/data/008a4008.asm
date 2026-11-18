.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_848f10:near
extern sub_848f30:near
extern sub_848f50:near
extern sub_848f70:near
extern sub_848f90:near
extern sub_848fb0:near
_DATA segment byte public use32 'DATA'
dd offset sub_848f10
dd offset sub_848f30
dd offset sub_848f50
dd offset sub_848f70
dd offset sub_848f90
dd offset sub_848fb0
_DATA ends
end
