.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84b1e0:near
extern sub_84b200:near
extern sub_84b220:near
extern sub_84b240:near
extern sub_84b260:near
extern sub_84b280:near
extern unknown_libname_129:near
_DATA segment byte public use32 'DATA'
dd offset sub_84b1e0
dd offset sub_84b200
dd offset sub_84b220
dd offset sub_84b240
dd offset sub_84b260
dd offset sub_84b280
dd offset unknown_libname_129
_DATA ends
end
