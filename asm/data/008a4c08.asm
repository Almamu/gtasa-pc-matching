.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84ef20:near
extern sub_84ef40:near
extern sub_84ef60:near
extern sub_84ef80:near
extern sub_84efa0:near
extern sub_84efc0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84ef20
dd offset sub_84ef40
dd offset sub_84ef60
dd offset sub_84ef80
dd offset sub_84efa0
dd offset sub_84efc0
_DATA ends
end
