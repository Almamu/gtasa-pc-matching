.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_849090:near
extern sub_8490b0:near
extern sub_8490d0:near
extern sub_8490f0:near
extern sub_849110:near
extern sub_849130:near
_DATA segment byte public use32 'DATA'
dd offset sub_849090
dd offset sub_8490b0
dd offset sub_8490d0
dd offset sub_8490f0
dd offset sub_849110
dd offset sub_849130
_DATA ends
end
