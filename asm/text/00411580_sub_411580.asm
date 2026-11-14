.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __ftol2:near
extern unk_858bf4:byte
public _sub_411580
.text segment byte public use32 'CODE'
_sub_411580:
fld dword ptr [esp + 4]
fmul dword ptr ds:[unk_858bf4]
jmp near ptr __ftol2
db 090h
.text ends
end
