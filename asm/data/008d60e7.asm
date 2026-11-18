.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aChest:byte
extern aHead_0:byte
extern aLegl:byte
extern aLegr:byte
extern aMidsection:byte
extern aUarml:byte
extern aUarmr:byte
_DATA segment byte public use32 'DATA'
db 00h
dd offset aHead_0
dd offset aChest
dd offset aMidsection
dd offset aUarml
dd offset aUarmr
dd offset aLegl
dd offset aLegr
_DATA ends
end
