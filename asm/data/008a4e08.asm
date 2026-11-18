.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84ff80:near
extern sub_84ffa0:near
extern sub_84ffc0:near
extern sub_84ffe0:near
extern sub_850000:near
extern sub_850020:near
extern sub_850040:near
_DATA segment byte public use32 'DATA'
dd offset sub_84ff80
dd offset sub_84ffa0
dd offset sub_84ffc0
dd offset sub_84ffe0
dd offset sub_850000
dd offset sub_850020
dd offset sub_850040
_DATA ends
end
