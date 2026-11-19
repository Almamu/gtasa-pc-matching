.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_853480:near
extern sub_8534a0:near
extern sub_8534c0:near
extern sub_8534e0:near
extern sub_853500:near
extern sub_853520:near
extern sub_853540:near
_DATA segment byte public use32 'DATA'
dd offset sub_853480
dd offset sub_8534a0
dd offset sub_8534c0
dd offset sub_8534e0
dd offset sub_853500
dd offset sub_853520
dd offset sub_853540
_DATA ends
end
