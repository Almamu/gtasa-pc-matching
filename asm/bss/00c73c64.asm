.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_BSS segment byte public use32 'BSS'
db 60 dup (?)
_BSS ends
end
