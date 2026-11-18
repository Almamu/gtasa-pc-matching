.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84a480:near
extern sub_84a4a0:near
extern sub_84a4c0:near
extern sub_84a4e0:near
extern sub_84a500:near
extern sub_84a520:near
extern sub_84a540:near
_DATA segment para public use32 'DATA'
dd offset sub_84a480
dd offset sub_84a4a0
dd offset sub_84a4c0
dd offset sub_84a4e0
dd offset sub_84a500
dd offset sub_84a520
dd offset sub_84a540
_DATA ends
end
