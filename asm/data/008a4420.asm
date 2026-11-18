.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84b020:near
extern sub_84b040:near
extern sub_84b060:near
extern sub_84b080:near
extern sub_84b0a0:near
extern sub_84b0c0:near
_DATA segment para public use32 'DATA'
dd offset sub_84b020
dd offset sub_84b040
dd offset sub_84b060
dd offset sub_84b080
dd offset sub_84b0a0
dd offset sub_84b0c0
_DATA ends
end
