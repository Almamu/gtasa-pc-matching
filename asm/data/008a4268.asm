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
extern sub_84a300:near
extern sub_84a320:near
extern sub_84a340:near
extern sub_84a360:near
extern sub_84a380:near
extern sub_84a3a0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84a240
dd offset sub_84a260
dd offset sub_84a280
dd offset sub_84a2a0
dd offset sub_84a2c0
dd offset sub_84a2e0
dd offset sub_84a300
dd offset sub_84a320
dd offset sub_84a340
dd offset sub_84a360
dd offset sub_84a380
dd offset sub_84a3a0
_DATA ends
end
