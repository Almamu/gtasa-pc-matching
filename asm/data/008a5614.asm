.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_853ff0:near
extern sub_854010:near
extern sub_854030:near
extern sub_854050:near
extern sub_854070:near
extern sub_854090:near
extern sub_8540b0:near
_DATA segment byte public use32 'DATA'
dd offset sub_853ff0
dd offset sub_854010
dd offset sub_854030
dd offset sub_854050
dd offset sub_854070
dd offset sub_854090
dd offset sub_8540b0
_DATA ends
end
