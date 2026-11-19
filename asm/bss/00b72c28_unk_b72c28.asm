.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_b72c28
public version_number
public gHorZ
public unk_b72c70
_BSS segment byte public use32 'BSS'
unk_b72c28:
db 64 dup (?)
version_number:
db 4 dup (?)
gHorZ:
db 4 dup (?)
unk_b72c70:
db 24 dup (?)
_BSS ends
end
