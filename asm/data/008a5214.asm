.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_852020:near
extern sub_852040:near
extern sub_852060:near
extern sub_852080:near
extern sub_8520a0:near
extern sub_8520c0:near
extern sub_8520e0:near
extern sub_852110:near
_DATA segment byte public use32 'DATA'
dd offset sub_852020
dd offset sub_852040
dd offset sub_852060
dd offset sub_852080
dd offset sub_8520a0
dd offset sub_8520c0
dd offset sub_8520e0
dd offset sub_852110
_DATA ends
end
