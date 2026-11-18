.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84c0e0:near
extern sub_84c100:near
extern sub_84c120:near
extern sub_84c140:near
extern sub_84c160:near
extern sub_84c180:near
extern sub_84c1a0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84c0e0
dd offset sub_84c100
dd offset sub_84c120
dd offset sub_84c140
dd offset sub_84c160
dd offset sub_84c180
dd offset sub_84c1a0
_DATA ends
end
