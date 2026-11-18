.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_849f80:near
extern sub_849fa0:near
extern sub_849fc0:near
extern sub_849fe0:near
extern sub_84a000:near
extern sub_84a020:near
extern sub_84a040:near
extern sub_84a060:near
extern sub_84a080:near
_DATA segment para public use32 'DATA'
dd offset sub_849f80
dd offset sub_849fa0
dd offset sub_849fc0
dd offset sub_849fe0
dd offset sub_84a000
dd offset sub_84a020
dd offset sub_84a040
dd offset sub_84a060
dd offset sub_84a080
_DATA ends
end
