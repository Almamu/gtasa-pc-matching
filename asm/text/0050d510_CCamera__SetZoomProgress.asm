.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern fOne:byte
extern unk_858b8c:byte
extern unk_859070:byte
extern unk_8595ec:byte
extern unk_85a994:byte
public _ZN7CCamera14ProcessFOVLerpEf
public loc_50d562
.text segment byte public use32 'CODE'
_ZN7CCamera14ProcessFOVLerpEf:
mov al, byte ptr [ecx + 0CB4h]
test al, al
mov byte ptr [ecx + 0CB5h], 1
je short loc_50d562
fld dword ptr [esp + 4]
fmul dword ptr ds:[unk_85a994]
fsubr dword ptr ds:[unk_859070]
fmul dword ptr ds:[unk_8595ec]
fsin
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [ecx + 0CB0h]
fsub dword ptr [ecx + 0CACh]
fmulp st(1), st(0)
fadd dword ptr [ecx + 0CACh]
fstp dword ptr [ecx + 0CB8h]
ret 4
loc_50d562:
fld dword ptr [ecx + 0CB0h]
fsub dword ptr [ecx + 0CACh]
fmul dword ptr [esp + 4]
fadd dword ptr [ecx + 0CACh]
fstp dword ptr [ecx + 0CB8h]
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
