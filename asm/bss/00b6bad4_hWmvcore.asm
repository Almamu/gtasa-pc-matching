.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public hWmvcore
public _wmvcoreLoaded
_BSS segment byte public use32 'BSS'
hWmvcore:
db 4 dup (?)
_wmvcoreLoaded:
db 4 dup (?)
_BSS ends
end
