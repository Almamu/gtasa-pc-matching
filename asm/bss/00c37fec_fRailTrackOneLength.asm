.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public fRailTrackOneLength
_BSS segment byte public use32 'BSS'
fRailTrackOneLength:
db 4 dup (?)
_BSS ends
end
