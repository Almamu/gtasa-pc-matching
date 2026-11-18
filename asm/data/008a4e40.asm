.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_850140:near
extern sub_850160:near
extern sub_850180:near
extern sub_8501a0:near
extern sub_8501c0:near
extern sub_8501e0:near
_DATA segment para public use32 'DATA'
dd offset sub_850140
dd offset sub_850160
dd offset sub_850180
dd offset sub_8501a0
dd offset sub_8501c0
dd offset sub_8501e0
_DATA ends
end
