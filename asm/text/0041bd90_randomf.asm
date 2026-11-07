.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _rand:near
extern unk_858c7c:byte
public randomf
public _ZN8CGeneral22GetRandomNumberInRangeEff
.text segment byte public use32 'CODE'
randomf:
_ZN8CGeneral22GetRandomNumberInRangeEff:
push ecx
call near ptr _rand
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 8]
fmulp st(1), st(0)
fadd dword ptr [esp + 8]
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
