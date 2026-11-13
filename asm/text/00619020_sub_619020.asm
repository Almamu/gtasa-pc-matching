.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_c16ebc:byte
public _sub_619020
.text segment byte public use32 'CODE'
_sub_619020:
mov eax, dword ptr [esp + 4]
lea eax, [eax*4 + unk_c16ebc]
ret
db 090h,090h,090h,090h
.text ends
end
