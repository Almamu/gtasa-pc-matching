.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_bc1290
public unk_bc12bc
public _playerImg
public n
_BSS segment para public use32 'BSS'
unk_bc1290:
db 44 dup (?)
unk_bc12bc:
db 4 dup (?)
_playerImg:
db 16 dup (?)
n:
db 4 dup (?)
_BSS ends
end
