.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_c8cdbc
public unk_c8cdcc
public unk_c8cdd0
public unk_c8cdd4
public unk_c8cdd8
public unk_c8cddc
public unk_c8cde0
public trapDisplay
public unk_c8ce28
public triggerDisplay
public unk_c8cea8
_BSS segment byte public use32 'BSS'
unk_c8cdbc:
db 16 dup (?)
unk_c8cdcc:
db 4 dup (?)
unk_c8cdd0:
db 4 dup (?)
unk_c8cdd4:
db 4 dup (?)
unk_c8cdd8:
db 4 dup (?)
unk_c8cddc:
db 4 dup (?)
unk_c8cde0:
db 8 dup (?)
trapDisplay:
db 64 dup (?)
unk_c8ce28:
db 64 dup (?)
triggerDisplay:
db 64 dup (?)
unk_c8cea8:
db 192 dup (?)
_BSS ends
end
