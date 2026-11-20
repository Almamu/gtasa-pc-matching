.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public matrix2
public unk_c02d4c
public unk_c02d58
public unk_c02d5c
public unk_c02d60
public unk_c02d74
public matrix
public unk_c02d8c
public unk_c02d98
public unk_c02d9c
public unk_c02da0
public unk_c02db4
_BSS segment byte public use32 'BSS'
matrix2:
db 20 dup (?)
unk_c02d4c:
db 12 dup (?)
unk_c02d58:
db 4 dup (?)
unk_c02d5c:
db 4 dup (?)
unk_c02d60:
db 20 dup (?)
unk_c02d74:
db 4 dup (?)
matrix:
db 20 dup (?)
unk_c02d8c:
db 12 dup (?)
unk_c02d98:
db 4 dup (?)
unk_c02d9c:
db 4 dup (?)
unk_c02da0:
db 20 dup (?)
unk_c02db4:
db 4 dup (?)
_BSS ends
end
