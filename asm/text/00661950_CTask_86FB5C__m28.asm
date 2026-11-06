.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager22GetAnimationBlockIndexEPKc:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern aGangs:byte
extern sub_65e7f0:near
extern unk_b5d4b0:byte
public CTask_86FB5C__m28
public loc_661969
public loc_66197f
public loc_661982
public loc_661a19
public loc_661a31
public loc_661a51
.text segment byte public use32 'CODE'
CTask_86FB5C__m28:
sub esp, 0Ch
push ebx
mov ebx, dword ptr [esp + 014h]
mov eax, dword ptr [ebx + 014h]
test eax, eax
push esi
push edi
mov esi, ecx
lea edi, [eax + 030h]
jne short loc_661969
lea edi, [ebx + 4]
loc_661969:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_66197f
lea eax, [ecx + 030h]
jmp short loc_661982
loc_66197f:
add eax, 4
loc_661982:
fld dword ptr [eax]
lea ecx, [esp + 0Ch]
fsub dword ptr [edi]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
mov dword ptr [esp + 014h], 0
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 0Ch]
push 0
push 0
push eax
push ecx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [ebx + 055Ch]
mov al, byte ptr [esi + 0Dh]
add esp, 014h
test al, al
jne short loc_661a31
call near ptr sub_65e7f0
test al, al
je short loc_661a51
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
mov ecx, eax
shl ecx, 5
mov dl, byte ptr [ecx + unk_b5d4b0]
mov bl, 1
add esp, 4
db 03Ah,0D3h ; cmp dl, bl
je short loc_661a19
add eax, 063E7h
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
mov eax, dword ptr [esi + 8]
add esp, 8
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_661a19:
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov eax, dword ptr [esi + 8]
add esp, 4
pop edi
mov byte ptr [esi + 0Dh], bl
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_661a31:
call near ptr sub_65e7f0
test al, al
jne short loc_661a51
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov byte ptr [esi + 0Dh], 0
add esp, 8
loc_661a51:
mov eax, dword ptr [esi + 8]
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h
.text ends
end
