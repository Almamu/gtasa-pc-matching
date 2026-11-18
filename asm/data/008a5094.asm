.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_851420:near
extern sub_851440:near
extern sub_851460:near
extern sub_851480:near
extern sub_8514a0:near
extern sub_8514c0:near
extern sub_8514e0:near
_DATA segment byte public use32 'DATA'
dd offset sub_851420
dd offset sub_851440
dd offset sub_851460
dd offset sub_851480
dd offset sub_8514a0
dd offset sub_8514c0
dd offset sub_8514e0
_DATA ends
end
