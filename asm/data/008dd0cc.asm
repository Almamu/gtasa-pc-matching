.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aColor:byte
extern aPosition:byte
extern aPsize:byte
extern aUnknown_0:byte
extern aVoid_0:byte
_DATA segment byte public use32 'DATA'
dd offset aUnknown_0
dd offset aColor
dd offset aPosition
dd offset aPsize
dd offset aVoid_0
_DATA ends
end
