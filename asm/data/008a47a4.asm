.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84cc40:near
extern sub_84cc60:near
extern sub_84cc80:near
extern sub_84cca0:near
extern sub_84ccc0:near
extern sub_84cce0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84cc40
dd offset sub_84cc60
dd offset sub_84cc80
dd offset sub_84cca0
dd offset sub_84ccc0
dd offset sub_84cce0
_DATA ends
end
