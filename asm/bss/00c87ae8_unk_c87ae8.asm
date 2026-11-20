.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_c87ae8
public frameList
public unk_c87af8
public unk_c87afc
public unk_c87b00
_BSS segment byte public use32 'BSS'
unk_c87ae8:
db 12 dup (?)
frameList:
db 4 dup (?)
unk_c87af8:
db 4 dup (?)
unk_c87afc:
db 4 dup (?)
unk_c87b00:
db 8 dup (?)
_BSS ends
end
