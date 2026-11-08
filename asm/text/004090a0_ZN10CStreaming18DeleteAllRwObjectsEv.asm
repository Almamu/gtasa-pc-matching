.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld11ms_aSectorsE:byte
extern _floor:near
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7d0bc:byte
extern unk_b992c0:byte
public _ZN10CStreaming18DeleteAllRwObjectsEv
public loc_4090b1
public loc_4090b6
public loc_409110
public loc_409125
public loc_409133
public loc_409149
public loc_409160
public loc_409172
public loc_409176
public loc_409190
public loc_4091a2
public loc_4091a6
public loc_4091b4
public loc_4091c0
public loc_4091d0
public loc_4091e2
public loc_4091e6
.text segment byte public use32 'CODE'
_ZN10CStreaming18DeleteAllRwObjectsEv:
mov eax, dword ptr ds:[unk_b6f03c]
sub esp, 014h
test eax, eax
je short loc_4090b1
add eax, 030h
jmp short loc_4090b6
loc_4090b1:
mov eax, offset unk_b6f02c
loc_4090b6:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 8], ecx
fld dword ptr [esp + 8]
fmul dword ptr ds:[unk_858b38]
sub esp, 8
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
fstp st(0)
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
fstp st(0)
push ebx
push ebp
xor eax, eax
push esi
mov dword ptr [esp + 010h], eax
push edi
mov edi, edi
loc_409110:
xor ecx, ecx
xor edi, edi
mov ebp, eax
and ebp, 0Fh
test eax, eax
setle cl
dec ecx
and ecx, eax
mov dword ptr [esp + 010h], ecx
loc_409125:
mov ecx, dword ptr [esp + 010h]
cmp ecx, 077h
jl short loc_409133
mov ecx, 077h
loc_409133:
xor ebx, ebx
test edi, edi
setle bl
dec ebx
and ebx, edi
mov eax, ebx
cmp eax, 077h
jl short loc_409149
mov eax, 077h
loc_409149:
imul eax, eax, 078h
add eax, ecx
mov esi, dword ptr [eax*8 + _ZN6CWorld11ms_aSectorsE]
test esi, esi
je short loc_409176
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_409160:
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 01Ch]
test ah, 024h
mov esi, dword ptr [esi + 4]
jne short loc_409172
mov edx, dword ptr [ecx]
call dword ptr [edx + 020h]
loc_409172:
test esi, esi
jne short loc_409160
loc_409176:
mov eax, edi
and eax, 0Fh
shl eax, 4
add eax, ebp
lea eax, [eax + eax*2]
mov esi, dword ptr [eax*4 + unk_b992c0]
test esi, esi
je short loc_4091a6
mov edi, edi
loc_409190:
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 01Ch]
test ah, 024h
mov esi, dword ptr [esi + 4]
jne short loc_4091a2
mov edx, dword ptr [ecx]
call dword ptr [edx + 020h]
loc_4091a2:
test esi, esi
jne short loc_409190
loc_4091a6:
mov ecx, dword ptr [esp + 010h]
cmp ecx, 077h
jl short loc_4091b4
mov ecx, 077h
loc_4091b4:
mov eax, ebx
cmp eax, 077h
jl short loc_4091c0
mov eax, 077h
loc_4091c0:
imul eax, eax, 078h
add eax, ecx
mov esi, dword ptr [eax*8 + unk_b7d0bc]
test esi, esi
je short loc_4091e6
loc_4091d0:
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 01Ch]
test ah, 024h
mov esi, dword ptr [esi + 4]
jne short loc_4091e2
mov eax, dword ptr [ecx]
call dword ptr [eax + 020h]
loc_4091e2:
test esi, esi
jne short loc_4091d0
loc_4091e6:
inc edi
cmp edi, 078h
jl near ptr loc_409125
mov eax, dword ptr [esp + 014h]
inc eax
cmp eax, 078h
mov dword ptr [esp + 014h], eax
jl near ptr loc_409110
pop edi
pop esi
pop ebp
pop ebx
add esp, 014h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
