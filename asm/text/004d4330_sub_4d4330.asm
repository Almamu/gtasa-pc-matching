.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Znwj:near
extern _eh_handler_4d4330:near
extern dummy_4CEB70:near
extern ClumpOffset:byte
extern sub_4cea50:near
extern sub_4ceb40:near
extern sub_4cefc0:near
extern sub_4d41c0:near
public sub_4d4330
public loc_4d4378
public loc_4d437a
public loc_4d43b5
public loc_4d43c9
public loc_4d43d2
public loc_4d43de
public loc_4d43fb
.text segment byte public use32 'CODE'
sub_4d4330:
push -1
push offset _eh_handler_4d4330
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebx
push esi
push edi
push 03Ch
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov edi, dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 020h]
mov dword ptr [esp + 018h], 0
je short loc_4d4378
push edi
push ebx
mov ecx, eax
call near ptr sub_4cefc0
mov esi, eax
jmp short loc_4d437a
loc_4d4378:
xor esi, esi
loc_4d437a:
mov ax, word ptr [esp + 028h]
mov ecx, esi
mov dword ptr [esp + 018h], 0FFFFFFFFh
mov word ptr [esi + 02Eh], ax
call near ptr sub_4cea50
push edi
call near ptr sub_4d41c0
mov dl, byte ptr [esi + 02Eh]
mov ecx, dword ptr ds:[ClumpOffset]
mov edi, dword ptr [ecx + ebx*1]
shr dl, 5
add esp, 4
test dl, 1
je short loc_4d43c9
mov eax, dword ptr [edi]
test eax, eax
je short loc_4d43c9
loc_4d43b5:
mov dl, byte ptr [eax + 02Ah]
lea ecx, [eax - 4]
shr dl, 5
test dl, 1
jne short loc_4d43fb
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d43b5
loc_4d43c9:
mov ecx, esi
push 0
call near ptr dummy_4CEB70
loc_4d43d2:
mov ecx, dword ptr [edi]
test ecx, ecx
lea eax, [esi + 4]
je short loc_4d43de
mov dword ptr [ecx + 4], eax
loc_4d43de:
mov ecx, dword ptr [edi]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 4], edi
mov dword ptr [edi], eax
pop edi
mov eax, esi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 010h
ret
loc_4d43fb:
test eax, eax
je short loc_4d43c9
push ecx
mov ecx, esi
call near ptr sub_4ceb40
or byte ptr [esi + 02Eh], 1
jmp short loc_4d43d2
db 090h,090h,090h
.text ends
end
