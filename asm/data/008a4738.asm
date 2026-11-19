.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84c8e0:near
extern sub_84c900:near
extern sub_84c920:near
extern sub_84c940:near
extern sub_84c960:near
extern sub_84c980:near
extern sub_84c9a0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84c8e0
dd offset sub_84c900
dd offset sub_84c920
dd offset sub_84c940
dd offset sub_84c960
dd offset sub_84c980
dd offset sub_84c9a0
_DATA ends
end
