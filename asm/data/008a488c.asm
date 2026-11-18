.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84d350:near
extern sub_84d370:near
extern sub_84d390:near
extern sub_84d3b0:near
extern sub_84d3d0:near
extern sub_84d3f0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84d350
dd offset sub_84d370
dd offset sub_84d390
dd offset sub_84d3b0
dd offset sub_84d3d0
dd offset sub_84d3f0
_DATA ends
end
