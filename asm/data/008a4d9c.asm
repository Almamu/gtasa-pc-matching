.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84fc20:near
extern sub_84fc40:near
extern sub_84fc60:near
extern sub_84fc80:near
extern sub_84fca0:near
extern sub_84fcc0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84fc20
dd offset sub_84fc40
dd offset sub_84fc60
dd offset sub_84fc80
dd offset sub_84fca0
dd offset sub_84fcc0
_DATA ends
end
