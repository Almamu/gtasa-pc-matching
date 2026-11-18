.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_bbc8c8
public _playerImgEntries
public unk_bc1288
public unk_bc128c
_BSS segment byte public use32 'BSS'
unk_bbc8c8:
db 1280 dup (?)
_playerImgEntries:
db 17600 dup (?)
unk_bc1288:
db 4 dup (?)
unk_bc128c:
db 4 dup (?)
_BSS ends
end
