.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __iplInstNum
_BSS segment byte public use32 'BSS'
__iplInstNum:
db 8 dup (?)
_BSS ends
end
