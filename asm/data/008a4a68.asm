.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84e220:near
extern sub_84e240:near
extern sub_84e260:near
extern sub_84e280:near
extern sub_84e2a0:near
extern sub_84e2c0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84e220
dd offset sub_84e240
dd offset sub_84e260
dd offset sub_84e280
dd offset sub_84e2a0
dd offset sub_84e2c0
_DATA ends
end
