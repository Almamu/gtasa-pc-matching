.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84a7e0:near
extern sub_84a800:near
extern sub_84a820:near
extern sub_84a840:near
extern sub_84a860:near
extern sub_84a880:near
_DATA segment byte public use32 'DATA'
dd offset sub_84a7e0
dd offset sub_84a800
dd offset sub_84a820
dd offset sub_84a840
dd offset sub_84a860
dd offset sub_84a880
_DATA ends
end
