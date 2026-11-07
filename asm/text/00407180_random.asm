.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __ftol2:near
extern _rand:near
extern unk_858b14:byte
public random
public _ZN8CGeneral22GetRandomNumberInRangeEii
.text segment byte public use32 'CODE'
random:
_ZN8CGeneral22GetRandomNumberInRangeEii:
push ecx
push esi
call near ptr _rand
mov esi, dword ptr [esp + 0Ch]
and eax, 0FFFFh
mov dword ptr [esp + 4], eax
mov eax, dword ptr [esp + 010h]
fild dword ptr [esp + 4]
sub eax, esi
mov dword ptr [esp + 010h], eax
fmul dword ptr ds:[unk_858b14]
fimul dword ptr [esp + 010h]
call near ptr __ftol2
add eax, esi
pop esi
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
