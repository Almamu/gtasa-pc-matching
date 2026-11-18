.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_854410:near
extern sub_854430:near
extern sub_854450:near
extern sub_854470:near
extern sub_854490:near
extern sub_8544b0:near
_DATA segment byte public use32 'DATA'
dd offset sub_854410
dd offset sub_854430
dd offset sub_854450
dd offset sub_854470
dd offset sub_854490
dd offset sub_8544b0
_DATA ends
end
