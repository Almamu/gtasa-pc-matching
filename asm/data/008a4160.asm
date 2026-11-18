.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_8499e0:near
extern sub_849a00:near
extern sub_849a20:near
extern sub_849a40:near
extern sub_849a60:near
extern sub_849a80:near
extern sub_849aa0:near
extern sub_849ac0:near
extern sub_849ae0:near
extern sub_849b00:near
extern sub_849b20:near
extern sub_849b40:near
_DATA segment para public use32 'DATA'
dd offset sub_8499e0
dd offset sub_849a00
dd offset sub_849a20
dd offset sub_849a40
dd offset sub_849a60
dd offset sub_849a80
dd offset sub_849aa0
dd offset sub_849ac0
dd offset sub_849ae0
dd offset sub_849b00
dd offset sub_849b20
dd offset sub_849b40
_DATA ends
end
