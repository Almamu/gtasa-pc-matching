.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_8497a0:near
extern sub_8497c0:near
extern sub_8497e0:near
extern sub_849800:near
extern sub_849820:near
extern sub_849840:near
_DATA segment byte public use32 'DATA'
dd offset sub_8497a0
dd offset sub_8497c0
dd offset sub_8497e0
dd offset sub_849800
dd offset sub_849820
dd offset sub_849840
_DATA ends
end
