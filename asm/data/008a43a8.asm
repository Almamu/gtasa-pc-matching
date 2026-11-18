.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84ac60:near
extern sub_84ac80:near
extern sub_84aca0:near
extern sub_84acc0:near
extern sub_84ace0:near
extern sub_84ad00:near
_DATA segment byte public use32 'DATA'
dd offset sub_84ac60
dd offset sub_84ac80
dd offset sub_84aca0
dd offset sub_84acc0
dd offset sub_84ace0
dd offset sub_84ad00
_DATA ends
end
