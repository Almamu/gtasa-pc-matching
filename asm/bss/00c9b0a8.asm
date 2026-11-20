.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_c9b0c0
public unk_c9b100
_BSS segment byte public use32 'BSS'
db 24 dup (?)
unk_c9b0c0:
db 64 dup (?)
unk_c9b100:
db 1984 dup (?)
_BSS ends
end
