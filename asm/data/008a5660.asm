.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_854250:near
extern sub_854270:near
extern sub_854290:near
extern sub_8542b0:near
extern sub_8542d0:near
extern sub_8542f0:near
_DATA segment para public use32 'DATA'
dd offset sub_854250
dd offset sub_854270
dd offset sub_854290
dd offset sub_8542b0
dd offset sub_8542d0
dd offset sub_8542f0
_DATA ends
end
