.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84a240:near
extern sub_84a260:near
extern sub_84a280:near
extern sub_84a2a0:near
extern sub_84a2c0:near
extern sub_84a2e0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84a240
dd offset sub_84a260
dd offset sub_84a280
dd offset sub_84a2a0
dd offset sub_84a2c0
dd offset sub_84a2e0
_DATA ends
end
