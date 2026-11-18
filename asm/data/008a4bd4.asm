.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84ed80:near
extern sub_84eda0:near
extern sub_84edc0:near
extern sub_84ede0:near
extern sub_84ee00:near
extern sub_84ee20:near
extern sub_84ee40:near
_DATA segment byte public use32 'DATA'
dd offset sub_84ed80
dd offset sub_84eda0
dd offset sub_84edc0
dd offset sub_84ede0
dd offset sub_84ee00
dd offset sub_84ee20
dd offset sub_84ee40
_DATA ends
end
