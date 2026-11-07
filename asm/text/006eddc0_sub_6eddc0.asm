.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern sub_6e8780:near
extern sub_6ecf00:near
extern unk_8594ec:byte
extern unk_872168:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public sub_6eddc0
public loc_6ede71
public loc_6ede91
public loc_6ede9c
public loc_6edfef
public loc_6ee078
.text segment byte public use32 'CODE'
sub_6eddc0:
sub esp, 0Ch
mov edx, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 014h]
push ebx
mov ebx, dword ptr [esp + 044h]
push ebp
mov ebp, dword ptr [esp + 030h]
push esi
mov esi, dword ptr [esp + 050h]
push edi
mov edi, dword ptr [esp + 020h]
lea eax, [edi + ebp*1]
add eax, ebx
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
mov eax, dword ptr [esp + 028h]
add ecx, edx
add ecx, esi
fmul dword ptr ds:[unk_8594ec]
mov dword ptr [esp + 020h], ecx
mov esi, ebp
sub esi, edi
fstp dword ptr [esp + 010h]
push offset unk_b6fa74
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], esi
lea ecx, [esp + 014h]
mov dword ptr [esp + 01Ch], eax
fmul dword ptr ds:[unk_8594ec]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_872168]
fstp dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 024h]
push ebx
push ecx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_6ede71
mov al, byte ptr ds:[unk_b6f998]
test al, al
je near ptr loc_6ee078
push offset unk_b6fabc
push ebx
lea edx, [esp + 018h]
push edx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je near ptr loc_6ee078
loc_6ede71:
mov eax, esi
cdq
sub eax, edx
mov esi, eax
sar esi, 1
mov ebx, esi
xor edx, edx
imul ebx, esi
mov eax, 1
lea ecx, [esi + 1]
cmp ecx, eax
mov dword ptr [esp + 020h], edx
jl short loc_6ede9c
loc_6ede91:
add edx, eax
inc eax
cmp eax, ecx
jle short loc_6ede91
mov dword ptr [esp + 020h], edx
loc_6ede9c:
lea eax, [ebx + ebx*2]
cmp eax, 01000h
jge near ptr loc_6edfef
cmp edx, 0800h
jge near ptr loc_6edfef
mov eax, dword ptr [esp + 05Ch]
push esi
push edx
mov edx, dword ptr [esp + 060h]
push ebx
push 0
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 080h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 070h]
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 074h]
push ecx
mov ecx, dword ptr [esp + 064h]
push edx
mov edx, dword ptr [esp + 06Ch]
sub esp, 010h
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 080h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 060h]
push eax
mov eax, dword ptr [esp + 068h]
push ebp
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 080h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 074h]
push ecx
push edi
call near ptr sub_6e8780
mov edx, dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 0B0h]
add esp, 058h
push esi
push edx
mov edx, dword ptr [esp + 064h]
push ebx
push 1
sub esp, 010h
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 080h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esp + 070h]
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 074h]
push eax
mov eax, dword ptr [esp + 064h]
push ecx
mov ecx, dword ptr [esp + 06Ch]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 080h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 084h]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
mov edx, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 060h]
push edx
push ebp
sub esp, 010h
mov eax, esp
mov edx, dword ptr [esp + 07Ch]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 080h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 074h]
push eax
push edi
call near ptr sub_6e8780
add esp, 058h
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret
loc_6edfef:
mov edx, dword ptr [esp + 058h]
mov eax, dword ptr [esp + 05Ch]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 070h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 074h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 060h]
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 064h]
push ecx
mov ecx, dword ptr [esp + 054h]
push edx
mov edx, dword ptr [esp + 05Ch]
sub esp, 010h
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 070h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 074h]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 050h]
push eax
mov eax, dword ptr [esp + 058h]
push ebp
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 070h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 074h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 064h]
mov eax, esi
cdq
sub eax, edx
push ecx
sar eax, 1
lea edx, [edi + eax*2]
push edi
push edx
call near ptr sub_6ecf00
add esp, 04Ch
loc_6ee078:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret
.text ends
end
