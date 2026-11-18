.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public GxtErrorString
public gGxtString2
public gGxtString
public unk_c1b328
public unk_c1b32c
public unk_c1b330
public unk_c1b334
public unk_c1b338
public unk_c1b33c
public TheText
public unk_c1b362
public unk_c1b36c
_BSS segment byte public use32 'BSS'
GxtErrorString:
db 32 dup (?)
gGxtString2:
db 552 dup (?)
gGxtString:
db 552 dup (?)
unk_c1b328:
db 4 dup (?)
unk_c1b32c:
db 4 dup (?)
unk_c1b330:
db 4 dup (?)
unk_c1b334:
db 4 dup (?)
unk_c1b338:
db 4 dup (?)
unk_c1b33c:
db 4 dup (?)
TheText:
db 34 dup (?)
unk_c1b362:
db 10 dup (?)
unk_c1b36c:
db 2660 dup (?)
_BSS ends
end
