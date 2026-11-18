.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84aea0:near
extern sub_84aec0:near
extern sub_84aee0:near
extern sub_84af00:near
extern sub_84af20:near
extern sub_84af40:near
_DATA segment para public use32 'DATA'
dd offset sub_84aea0
dd offset sub_84aec0
dd offset sub_84aee0
dd offset sub_84af00
dd offset sub_84af20
dd offset sub_84af40
_DATA ends
end
