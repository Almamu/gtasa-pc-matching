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
_DATA segment byte public use32 'DATA'
dd offset sub_84a960
dd offset sub_84a980
dd offset sub_84a9a0
dd offset sub_84a9c0
dd offset sub_84a9e0
dd offset sub_84aa00
_DATA ends
end
