.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __iplInst
public unk_bd00e0
public unk_bd00e4
public unk_bd00e8
public unk_bd00ec
public unk_bd00f0
public unk_bd00f4
_BSS segment para public use32 'BSS'
__iplInst:
db 16384 dup (?)
unk_bd00e0:
db 4 dup (?)
unk_bd00e4:
db 4 dup (?)
unk_bd00e8:
db 4 dup (?)
unk_bd00ec:
db 4 dup (?)
unk_bd00f0:
db 4 dup (?)
unk_bd00f4:
db 4 dup (?)
_BSS ends
end
