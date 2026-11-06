.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z15FindPlayerCoorsi:near
extern _Z23FindPlayerCentreOfWorldi:near
extern _ZN7CVector9NormaliseEv:near
extern _raceCheckpoints:byte
extern unk_858ca0:byte
extern unk_c7f15c:byte
extern unk_c7f188:byte
extern unk_c7f858:byte
extern unk_c7f85c:byte
extern unk_c7f888:byte
public CCheckpoints__PlaceMarker
public loc_722c94
public loc_722ca3
public loc_722cb3
public loc_722cd8
public loc_722d72
public loc_722d7a
public loc_722d81
public loc_722d95
public loc_722da6
public loc_722db0
public loc_722dcd
public loc_722dd0
public loc_722def
public loc_722df2
public loc_722e11
public loc_722e14
public loc_722e39
public loc_722e3c
public loc_722e61
public loc_722e67
public loc_722e8c
public loc_722e92
public loc_722eb7
public loc_722ebd
public loc_722ee2
public loc_722ee8
public loc_722f07
public loc_722fa9
.text segment byte public use32 'CODE'
CCheckpoints__PlaceMarker:
sub esp, 03Ch
push ebx
push ebp
push esi
push edi
push 0
call near ptr _Z23FindPlayerCentreOfWorldi
mov ebp, dword ptr [esp + 05Ch]
mov edx, dword ptr [eax + 4]
fld dword ptr [ebp + 4]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
fsub dword ptr [esp + 024h]
fld dword ptr [ebp]
mov dword ptr [esp + 020h], ecx
fsub dword ptr [esp + 020h]
mov eax, dword ptr [eax + 8]
add esp, 4
mov dword ptr [esp + 024h], eax
fld st(0)
xor esi, esi
fmul st(0), st(1)
xor ecx, ecx
fld st(2)
mov eax, offset unk_c7f15c
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 058h]
loc_722c94:
mov dl, byte ptr [eax - 2]
test dl, dl
je short loc_722ca3
mov edx, dword ptr [eax]
cmp edx, dword ptr [esp + 050h]
je short loc_722cb3
loc_722ca3:
add eax, 038h
inc ecx
cmp eax, offset unk_c7f85c
jl short loc_722c94
jmp near ptr loc_722d7a
loc_722cb3:
mov eax, dword ptr [esp + 054h]
imul ecx, ecx, 038h
add ecx, offset _raceCheckpoints
db 066h,03Dh,03h,00h ; cmp ax, 3
mov esi, ecx
je short loc_722cd8
db 066h,03Dh,05h,00h ; cmp ax, 5
je short loc_722cd8
db 066h,03Dh,07h,00h ; cmp ax, 7
jne near ptr loc_722d72
loc_722cd8:
mov eax, dword ptr [ebp + 4]
mov edx, dword ptr [ebp]
mov dword ptr [esp + 010h], eax
mov ecx, eax
lea eax, [esp + 01Ch]
push -1
push eax
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [ebp]
lea edx, [esp + 030h]
push -1
push edx
mov edi, eax
mov dword ptr [esp + 024h], ecx
call near ptr _Z15FindPlayerCoorsi
mov ebx, eax
lea eax, [esp + 044h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 028h]
fsub dword ptr [eax + 4]
lea ecx, [esp + 058h]
push -1
push ecx
fstp dword ptr [esp + 038h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 030h]
fsub dword ptr [eax + 4]
add esp, 020h
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fsub dword ptr [ebx]
fld dword ptr [esp + 014h]
fsub dword ptr [edi]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_722d72
xor edx, edx
cmp word ptr [esp + 054h], 7
sete dl
lea edx, [edx + edx*1 + 6]
mov dword ptr [esp + 054h], edx
loc_722d72:
test esi, esi
jne near ptr loc_722f07
loc_722d7a:
xor ecx, ecx
mov eax, offset _raceCheckpoints
loc_722d81:
cmp word ptr [eax], 0101h
je short loc_722d95
add eax, 038h
inc ecx
cmp eax, offset unk_c7f858
jl short loc_722d81
jmp short loc_722da6
loc_722d95:
imul ecx, ecx, 038h
add ecx, offset _raceCheckpoints
mov esi, ecx
jne near ptr loc_722f07
loc_722da6:
mov ecx, offset unk_c7f188
jmp short loc_722db0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_722db0:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx]
fnstsw ax
test ah, 5
jp short loc_722dd0
test esi, esi
je short loc_722dcd
fld dword ptr [ecx]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722dd0
loc_722dcd:
lea esi, [ecx - 030h]
loc_722dd0:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 038h]
fnstsw ax
test ah, 5
jp short loc_722df2
test esi, esi
je short loc_722def
fld dword ptr [ecx + 038h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722df2
loc_722def:
lea esi, [ecx + 8]
loc_722df2:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 070h]
fnstsw ax
test ah, 5
jp short loc_722e14
test esi, esi
je short loc_722e11
fld dword ptr [ecx + 070h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722e14
loc_722e11:
lea esi, [ecx + 040h]
loc_722e14:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 0A8h]
fnstsw ax
test ah, 5
jp short loc_722e3c
test esi, esi
je short loc_722e39
fld dword ptr [ecx + 0A8h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722e3c
loc_722e39:
lea esi, [ecx + 078h]
loc_722e3c:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 0E0h]
fnstsw ax
test ah, 5
jp short loc_722e67
test esi, esi
je short loc_722e61
fld dword ptr [ecx + 0E0h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722e67
loc_722e61:
lea esi, [ecx + 0B0h]
loc_722e67:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 0118h]
fnstsw ax
test ah, 5
jp short loc_722e92
test esi, esi
je short loc_722e8c
fld dword ptr [ecx + 0118h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722e92
loc_722e8c:
lea esi, [ecx + 0E8h]
loc_722e92:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 0150h]
fnstsw ax
test ah, 5
jp short loc_722ebd
test esi, esi
je short loc_722eb7
fld dword ptr [ecx + 0150h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722ebd
loc_722eb7:
lea esi, [ecx + 0120h]
loc_722ebd:
fld dword ptr [esp + 058h]
fcomp dword ptr [ecx + 0188h]
fnstsw ax
test ah, 5
jp short loc_722ee8
test esi, esi
je short loc_722ee2
fld dword ptr [ecx + 0188h]
fcomp dword ptr [esi + 030h]
fnstsw ax
test ah, 041h
jne short loc_722ee8
loc_722ee2:
lea esi, [ecx + 0158h]
loc_722ee8:
add ecx, 01C0h
cmp ecx, offset unk_c7f888
jl near ptr loc_722db0
test esi, esi
je near ptr loc_722fa9
mov word ptr [esi], 0101h
loc_722f07:
mov eax, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 060h]
mov dl, byte ptr [esp + 064h]
mov dword ptr [esi + 030h], eax
mov al, byte ptr [esp + 068h]
mov byte ptr [esi + 8], dl
mov dl, byte ptr [esp + 070h]
mov dword ptr [esi + 02Ch], ecx
mov cl, byte ptr [esp + 06Ch]
mov byte ptr [esi + 9], al
mov ax, word ptr [esp + 07Ch]
mov byte ptr [esi + 0Bh], dl
mov byte ptr [esi + 0Ah], cl
mov word ptr [esi + 0Eh], ax
mov edx, dword ptr [ebp]
lea eax, [esi + 010h]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 05Ch]
mov ebx, dword ptr [edx]
lea ecx, [esi + 01Ch]
mov edi, ecx
mov dword ptr [edi], ebx
mov ebx, dword ptr [edx + 4]
mov dword ptr [edi + 4], ebx
mov edx, dword ptr [edx + 8]
mov dword ptr [edi + 8], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [esi + 4], edx
mov dx, word ptr [esp + 054h]
mov word ptr [esi], dx
mov dx, word ptr [esp + 074h]
mov word ptr [esi + 0Ch], dx
mov edx, dword ptr [esp + 078h]
mov byte ptr [esi + 2], 1
mov dword ptr [esi + 028h], edx
fld dword ptr [ecx]
fsub dword ptr [eax]
fstp dword ptr [ecx]
fld dword ptr [ecx + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [ecx + 4]
fld dword ptr [ecx + 8]
fsub dword ptr [eax + 8]
fstp dword ptr [ecx + 8]
call near ptr _ZN7CVector9NormaliseEv
loc_722fa9:
pop edi
mov eax, esi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
