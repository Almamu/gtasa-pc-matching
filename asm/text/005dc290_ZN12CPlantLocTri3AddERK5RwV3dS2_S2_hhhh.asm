.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __ftol2:near
extern _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt:near
extern _rand:near
extern getPlantDensity:near
extern sub_5db590:near
extern unk_858c7c:byte
extern unk_859040:byte
extern unk_862e2c:byte
extern unk_c03984:byte
extern unk_c03988:byte
extern unk_c03994:byte
public _ZN12CPlantLocTri3AddERK5RwV3dS2_S2_hhhh
public loc_5dc40d
public loc_5dc4d0
public loc_5dc4dc
public loc_5dc4fb
.text segment byte public use32 'CODE'
_ZN12CPlantLocTri3AddERK5RwV3dS2_S2_hhhh:
sub esp, 024h
mov eax, dword ptr [esp + 028h]
push ebx
push ebp
push esi
mov esi, ecx
push edi
mov ecx, eax
mov edi, dword ptr [ecx]
mov edx, esi
mov dword ptr [edx], edi
mov edi, dword ptr [ecx + 4]
mov dword ptr [edx + 4], edi
mov ecx, dword ptr [ecx + 8]
mov edi, dword ptr [esp + 03Ch]
mov dword ptr [edx + 8], ecx
mov ebx, edi
mov ecx, dword ptr [ebx]
mov edx, dword ptr [ebx + 4]
mov ebx, dword ptr [ebx + 8]
lea ebp, [esi + 0Ch]
mov dword ptr [ebp], ecx
mov dword ptr [ebp + 4], edx
mov dword ptr [ebp + 8], ebx
mov ebp, dword ptr [esp + 040h]
mov ebx, ebp
mov ecx, dword ptr [ebx]
mov edx, dword ptr [ebx + 4]
mov ebx, dword ptr [ebx + 8]
mov dword ptr [esp + 030h], ebx
lea ebx, [esi + 018h]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [ebx + 8], edx
mov dl, byte ptr [esp + 048h]
mov bl, byte ptr [esi + 048h]
mov cl, byte ptr [esp + 044h]
mov byte ptr [esi + 047h], dl
mov dl, byte ptr [esp + 050h]
and dl, 1
shl dl, 1
and bl, 0F8h
or dl, bl
mov bl, byte ptr [esp + 04Ch]
mov byte ptr [esi + 046h], cl
and bl, 1
or dl, bl
mov byte ptr [esi + 048h], dl
mov edx, dword ptr [ebp]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [edi]
mov dword ptr [esp + 010h], edx
fld dword ptr [esp + 010h]
mov edx, dword ptr [edi + 4]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
fadd dword ptr [esp + 01Ch]
mov edx, dword ptr [eax + 4]
fld dword ptr [esp + 014h]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], edx
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 024h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
fxch st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 02Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
mov edi, dword ptr [esp + 01Ch]
lea eax, [esi + 024h]
fstp st(0)
mov edx, eax
fld dword ptr [esp + 030h]
mov dword ptr [edx], edi
fadd dword ptr [esp + 018h]
mov edi, dword ptr [esp + 020h]
mov dword ptr [edx + 4], edi
fstp dword ptr [esp + 024h]
mov edi, dword ptr [esp + 024h]
mov dword ptr [edx + 8], edi
fld dword ptr [eax]
fmul dword ptr ds:[unk_859040]
fstp dword ptr [eax]
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_859040]
fstp dword ptr [eax + 4]
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_859040]
fstp dword ptr [eax + 8]
fld dword ptr [eax]
fsub dword ptr [esi]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 8]
mov al, byte ptr [esi + 048h]
test al, 2
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fmul dword ptr ds:[unk_862e2c]
fstp dword ptr [esi + 030h]
je short loc_5dc40d
test al, 1
je near ptr loc_5dc4dc
loc_5dc40d:
movzx ax, cl
push eax
call near ptr _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt
mov edi, eax
add esp, 4
mov eax, esi
call near ptr getPlantDensity
fld st(0)
fmul dword ptr [edi + 020h]
call near ptr __ftol2
fld st(0)
fmul dword ptr [edi + 048h]
mov ebx, eax
call near ptr __ftol2
fmul dword ptr [edi + 070h]
mov ebp, eax
call near ptr __ftol2
movzx ecx, ax
movzx edx, bp
mov dword ptr [esp + 048h], eax
movzx eax, bx
add ecx, edx
add ecx, eax
test ecx, ecx
jle short loc_5dc4d0
call near ptr _rand
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esi + 034h]
call near ptr _rand
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esi + 038h]
call near ptr _rand
mov cx, word ptr [esp + 048h]
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
mov word ptr [esi + 040h], bx
mov word ptr [esi + 042h], bp
mov word ptr [esi + 044h], cx
fmul dword ptr ds:[unk_858c7c]
push esi
fstp dword ptr [esi + 03Ch]
movzx edx, word ptr [edi]
lea eax, [edx*4 + unk_c03988]
push eax
push offset unk_c03984
call near ptr sub_5db590
add esp, 0Ch
pop edi
mov eax, esi
pop esi
pop ebp
pop ebx
add esp, 024h
ret 01Ch
loc_5dc4d0:
mov al, byte ptr [esi + 048h]
test al, 2
je short loc_5dc4fb
and al, 0FEh
mov byte ptr [esi + 048h], al
loc_5dc4dc:
push esi
push offset unk_c03994
push offset unk_c03984
call near ptr sub_5db590
add esp, 0Ch
pop edi
mov eax, esi
pop esi
pop ebp
pop ebx
add esp, 024h
ret 01Ch
loc_5dc4fb:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 024h
ret 01Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
