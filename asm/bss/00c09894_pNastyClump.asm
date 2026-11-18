.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public pNastyClump
public unk_c0989c
public unk_c098a0
public unk_c098a4
public unk_c098a8
public unk_c098ac
public unk_c098b0
_BSS segment byte public use32 'BSS'
pNastyClump:
db 8 dup (?)
unk_c0989c:
db 4 dup (?)
unk_c098a0:
db 4 dup (?)
unk_c098a4:
db 4 dup (?)
unk_c098a8:
db 4 dup (?)
unk_c098ac:
db 4 dup (?)
unk_c098b0:
db 8 dup (?)
_BSS ends
end
