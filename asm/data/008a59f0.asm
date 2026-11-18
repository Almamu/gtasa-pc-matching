.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_855f00:near
extern sub_855f20:near
extern sub_855f40:near
extern sub_855f60:near
extern sub_855f80:near
extern sub_855fa0:near
extern sub_855fc0:near
extern sub_855fd0:near
_DATA segment para public use32 'DATA'
dd offset sub_855f00
dd offset sub_855f20
dd offset sub_855f40
dd offset sub_855f60
dd offset sub_855f80
dd offset sub_855fa0
dd offset sub_855fc0
dd offset sub_855fd0
_DATA ends
end
