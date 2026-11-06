.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CGarage18IsEntityTouching3DEP7CEntity:near
extern _ZN7CGarage19IsPointInsideGarageE7CVectorf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern unk_858b38:byte
extern unk_858b8c:byte
public CGarage__PushOutVehicles
public loc_449248
public loc_449250
public loc_4492b0
public loc_4492fe
public loc_449319
public loc_44931c
public loc_4493b8
public loc_4493c5
public loc_4493cd
public loc_4493d5
.text segment byte public use32 'CODE'
CGarage__PushOutVehicles:
sub esp, 048h
push ebx
push ebp
mov ebp, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push esi
mov esi, dword ptr [ebp + 8]
test esi, esi
push edi
mov ebx, ecx
mov dword ptr [esp + 010h], ebp
je near ptr loc_4493d5
mov eax, esi
imul eax, eax, 0A18h
jmp short loc_449250
loc_449248:
mov eax, dword ptr [esp + 018h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_449250:
mov ecx, dword ptr [ebp + 4]
mov dl, byte ptr [esi + ecx*1 - 1]
dec esi
sub eax, 0A18h
test dl, dl
mov dword ptr [esp + 014h], esi
mov dword ptr [esp + 018h], eax
js near ptr loc_4493cd
mov edi, dword ptr [ebp]
add edi, eax
je near ptr loc_4493cd
cmp edi, dword ptr [esp + 05Ch]
je near ptr loc_4493cd
push edi
mov ecx, ebx
call near ptr _ZN7CGarage18IsEntityTouching3DEP7CEntity
test al, al
je near ptr loc_4493cd
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
mov ebp, dword ptr [eax + 02Ch]
xor esi, esi
cmp word ptr [ebp], si
jle near ptr loc_4493c5
jmp short loc_4492b0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4492b0:
mov ecx, dword ptr [ebp + 8]
mov eax, dword ptr [edi + 014h]
lea edx, [esi + esi*4]
lea edx, [ecx + edx*4]
push edx
push eax
lea eax, [esp + 054h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
add esp, 0Ch
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, ebx
call near ptr _ZN7CGarage19IsPointInsideGarageE7CVectorf
test al, al
jne near ptr loc_4493b8
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4492fe
lea ecx, [edi + 4]
loc_4492fe:
test eax, eax
fld dword ptr [ebx + 02Ch]
fadd dword ptr [ebx + 028h]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr [ecx]
fstp dword ptr [esp + 01Ch]
je short loc_449319
add eax, 030h
jmp short loc_44931c
loc_449319:
lea eax, [edi + 4]
loc_44931c:
fld dword ptr [ebx + 034h]
lea ecx, [esp + 01Ch]
fadd dword ptr [ebx + 030h]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr [eax + 4]
mov dword ptr [esp + 024h], 0
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b38]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b38]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b38]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 040h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 040h]
fadd dword ptr [edi + 044h]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fxch st(1)
fadd dword ptr [edi + 048h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fadd dword ptr [edi + 04Ch]
mov dword ptr [edi + 044h], ecx
mov dword ptr [edi + 048h], edx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [edi + 04Ch], eax
movsx esi, word ptr [ebp]
loc_4493b8:
movsx ecx, word ptr [ebp]
inc esi
cmp esi, ecx
jl near ptr loc_4492b0
loc_4493c5:
mov ebp, dword ptr [esp + 010h]
mov esi, dword ptr [esp + 014h]
loc_4493cd:
test esi, esi
jne near ptr loc_449248
loc_4493d5:
pop edi
pop esi
pop ebp
pop ebx
add esp, 048h
ret 4
db 090h
.text ends
end
