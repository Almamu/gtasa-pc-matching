.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_853480:near
extern sub_8534a0:near
extern sub_8534c0:near
extern sub_8534e0:near
extern sub_853500:near
extern sub_853520:near
extern sub_853540:near
extern sub_853580:near
extern sub_8535a0:near
extern sub_8535c0:near
extern sub_8535e0:near
extern sub_853600:near
extern sub_853620:near
extern sub_853640:near
extern sub_853660:near
extern sub_853680:near
extern sub_8536a0:near
extern sub_8536c0:near
extern sub_8536e0:near
_DATA segment byte public use32 'DATA'
dd offset sub_853480
dd offset sub_8534a0
dd offset sub_8534c0
dd offset sub_8534e0
dd offset sub_853500
dd offset sub_853520
dd offset sub_853540
dd offset sub_853580
dd offset sub_8535a0
dd offset sub_8535c0
dd offset sub_8535e0
dd offset sub_853600
dd offset sub_853620
dd offset sub_853640
dd offset sub_853660
dd offset sub_853680
dd offset sub_8536a0
dd offset sub_8536c0
dd offset sub_8536e0
_DATA ends
end
