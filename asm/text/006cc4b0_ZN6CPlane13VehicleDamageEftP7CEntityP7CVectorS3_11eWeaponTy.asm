.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CEntity11GetRwMatrixEv:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10FxSystem_c17SetLocalParticlesEh:near
extern _ZN10FxSystem_c4KillEv:near
extern _ZN10FxSystem_c4PlayEv:near
extern _ZN11CAutomobile13VehicleDamageEftP7CEntityP7CVectorS3_11eWeaponType:near
extern _ZN11CAutomobile28dmgDrawCarCollidingParticlesERK7CVectorf11eWeaponType:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN14CBouncingPanel8SetPanelEssf:near
extern _ZN14CDamageManager23ProgressAeroplaneDamageEh:near
extern _ZN8CVehicle22SetComponentVisibilityEP7RwFramej:near
extern _ZNK14CDamageManager22GetAeroplaneCompStatusEi:near
extern _rand:near
extern aFire_med:byte
extern fOne:byte
extern fZero:byte
extern g_fxMan:byte
extern random:near
extern sub_4aa730:near
extern sub_6d1280:near
extern unk_858b8c:byte
extern unk_858c4c:byte
extern unk_858c80:byte
extern unk_858c84:byte
extern unk_85f0a0:byte
extern unk_85f0fc:byte
extern unk_862d68:byte
extern unk_8d33e4:byte
extern unk_8d33e8:byte
extern unk_8d33ec:byte
public _ZN6CPlane13VehicleDamageEftP7CEntityP7CVectorS3_11eWeaponType
public loc_6cc509
public loc_6cc554
public loc_6cc5a0
public loc_6cc5f7
public loc_6cc632
public loc_6cc63c
public loc_6cc680
public loc_6cc688
public loc_6cc6b2
public loc_6cc6be
public loc_6cc6c8
public loc_6cc702
public loc_6cc73d
public loc_6cc754
public loc_6cc785
public loc_6cc7d3
public loc_6cc83b
public loc_6cc83d
public loc_6cc878
public loc_6cc887
public loc_6cc8c0
public loc_6cc8db
public loc_6cc8f4
public loc_6cc911
public loc_6cc966
public loc_6cca2e
public loc_6cca3b
public loc_6cca3c
.text segment byte public use32 'CODE'
_ZN6CPlane13VehicleDamageEftP7CEntityP7CVectorS3_11eWeaponType:
sub esp, 048h
mov eax, dword ptr ds:[unk_8d33e4]
push ebx
push esi
mov esi, ecx
mov ecx, dword ptr ds:[unk_8d33ec]
xor bl, bl
cmp word ptr [esi + 022h], 021Bh
mov dword ptr [esp + 010h], 03EAA7EFAh
mov dword ptr [esp + 0Ch], eax
mov dword ptr [esp + 8], ecx
jne short loc_6cc509
mov edx, dword ptr [esp + 068h]
mov eax, dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 060h]
push edx
mov edx, dword ptr [esp + 060h]
push eax
mov eax, dword ptr [esp + 060h]
push ecx
mov ecx, dword ptr [esp + 060h]
push edx
push eax
push ecx
mov ecx, esi
call near ptr _ZN11CAutomobile13VehicleDamageEftP7CEntityP7CVectorS3_11eWeaponType
pop esi
pop ebx
add esp, 048h
ret 018h
loc_6cc509:
test byte ptr [esi + 042Ah], 020h
je near ptr loc_6cca3c
test byte ptr [esi + 036h], 0F8h
push edi
je short loc_6cc554
test dword ptr [esi + 040h], 0400000h
je short loc_6cc554
mov edi, dword ptr [esi + 0DCh]
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
je short loc_6cc554
mov edi, dword ptr [esi + 0DCh]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne near ptr loc_6cca3b
loc_6cc554:
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_6cc5f7
fld dword ptr [esi + 08Ch]
mov edx, dword ptr [esi + 0D8h]
fdiv dword ptr ds:[unk_8d33e8]
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 014h], 03F800000h
fld st(0)
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_6cc5a0
fstp st(0)
fld dword ptr ds:[fOne]
loc_6cc5a0:
fmul dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0DCh]
lea eax, [esi + 0ECh]
mov dword ptr [esp + 064h], eax
fstp dword ptr [esp + 010h]
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jnp near ptr loc_6cca3b
test dword ptr [esi + 040h], 0100000h
jne near ptr loc_6cca3b
test ecx, ecx
je short loc_6cc63c
mov cl, byte ptr [ecx + 036h]
and cl, 7
cmp cl, 3
je near ptr loc_6cca3b
jmp short loc_6cc63c
loc_6cc5f7:
mov edi, dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 060h]
lea edx, [esp + 068h]
push edx
push edi
push eax
mov ecx, esi
mov byte ptr [esp + 074h], 0
call near ptr sub_6d1280
test al, al
je near ptr loc_6cca3b
cmp edi, 013h
je short loc_6cc632
cmp edi, 014h
je short loc_6cc632
cmp edi, 015h
je short loc_6cc632
cmp edi, 033h
jne near ptr loc_6cca3b
loc_6cc632:
mov bl, 1
mov dword ptr [esp + 058h], 0
loc_6cc63c:
mov edx, dword ptr [esi + 0384h]
fld dword ptr [esp + 058h]
fmul dword ptr [edx + 0C8h]
mov ecx, dword ptr [esi + 04C0h]
push 0
push -1
fstp dword ptr [esp + 068h]
mov dword ptr [esp + 070h], ecx
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp esi, eax
mov al, byte ptr [esi + 0429h]
jne short loc_6cc688
test al, al
fld dword ptr [esp + 060h]
js short loc_6cc680
fmul dword ptr ds:[unk_858b8c]
jmp short loc_6cc6c8
loc_6cc680:
fmul dword ptr ds:[unk_85f0a0]
jmp short loc_6cc6c8
loc_6cc688:
test al, al
js short loc_6cc6be
mov edi, dword ptr [esi + 0DCh]
test edi, edi
je short loc_6cc6b2
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne short loc_6cc6b2
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_862d68]
jmp short loc_6cc6c8
loc_6cc6b2:
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858c84]
jmp short loc_6cc6c8
loc_6cc6be:
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_85f0fc]
loc_6cc6c8:
fsubr dword ptr [esi + 04C0h]
fstp dword ptr [esi + 04C0h]
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_6cc702
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6cc702
mov dword ptr [esi + 04C0h], 03F800000h
loc_6cc702:
fld dword ptr [esp + 058h]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
je near ptr loc_6cca2e
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jp short loc_6cc73d
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_6cca2e
loc_6cc73d:
fld dword ptr [esp + 058h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
je short loc_6cc754
test bl, bl
je near ptr loc_6cca3b
loc_6cc754:
mov al, byte ptr [esi + 036h]
and al, 0F8h
cmp al, 028h
je near ptr loc_6cca3b
fld dword ptr [esi + 08Ch]
fcomp dword ptr ds:[unk_858c4c]
fnstsw ax
test ah, 041h
jne near ptr loc_6cca3b
mov edi, dword ptr [esi + 014h]
test edi, edi
lea eax, [edi + 030h]
jne short loc_6cc785
lea eax, [esi + 4]
loc_6cc785:
mov ecx, dword ptr [esp + 064h]
push ebp
push eax
push ecx
lea edx, [esp + 030h]
push edx
call near ptr CVector__Sub
push edi
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 060h]
push ecx
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [eax + 8]
add esp, 018h
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 064h], 0447A0000h
or edi, 0FFFFFFFFh
mov ebp, 0Ch
lea ebx, [esi + 0678h]
loc_6cc7d3:
mov eax, dword ptr [ebx]
test eax, eax
je short loc_6cc83d
mov ecx, dword ptr [eax + 040h]
add eax, 040h
mov dword ptr [esp + 01Ch], ecx
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 028h]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 024h], eax
fld dword ptr [esp + 020h]
lea ecx, [esp + 034h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 03Ch]
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 064h]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_6cc83b
fsqrt
mov edi, ebp
fstp dword ptr [esp + 064h]
jmp short loc_6cc83d
loc_6cc83b:
fstp st(0)
loc_6cc83d:
inc ebp
add ebx, 4
cmp ebp, 019h
jl short loc_6cc7d3
cmp edi, -1
pop ebp
jle near ptr loc_6cca3b
cmp edi, 010h
jne short loc_6cc887
call near ptr _rand
test al, 1
je short loc_6cc887
mov eax, dword ptr [esi + 068Ch]
test eax, eax
je short loc_6cc878
call near ptr _rand
test al, 1
je short loc_6cc878
mov edi, 011h
jmp short loc_6cc887
loc_6cc878:
mov eax, dword ptr [esi + 0690h]
test eax, eax
je short loc_6cc887
mov edi, 012h
loc_6cc887:
lea ebx, [esi + 05A0h]
push edi
mov ecx, ebx
call near ptr _ZN14CDamageManager23ProgressAeroplaneDamageEh
test al, al
je short loc_6cc911
push edi
mov ecx, ebx
call near ptr _ZNK14CDamageManager22GetAeroplaneCompStatusEi
cmp eax, 1
jne short loc_6cc8f4
cmp edi, 010h
jl short loc_6cc8f4
cmp edi, 016h
jg short loc_6cc8f4
xor eax, eax
lea ecx, [esi + 06ACh]
jmp short loc_6cc8c0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_6cc8c0:
mov dx, word ptr [ecx]
cmp dx, -1
je short loc_6cc8db
movsx edx, dx
cmp edx, edi
je short loc_6cc911
inc eax
add ecx, 020h
cmp eax, 3
jle short loc_6cc8c0
jmp short loc_6cc911
loc_6cc8db:
push 0BCA3D70Ah
push 0
shl eax, 5
push edi
lea ecx, [eax + esi*1 + 06ACh]
call near ptr _ZN14CBouncingPanel8SetPanelEssf
jmp short loc_6cc911
loc_6cc8f4:
push edi
mov ecx, ebx
call near ptr _ZNK14CDamageManager22GetAeroplaneCompStatusEi
cmp eax, 2
jne short loc_6cc911
push eax
mov eax, dword ptr [esi + edi*4 + 0648h]
push eax
mov ecx, esi
call near ptr _ZN8CVehicle22SetComponentVisibilityEP7RwFramej
loc_6cc911:
mov ecx, dword ptr [esp + 06Ch]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 058h]
mov edx, dword ptr [esp + 064h]
push ecx
push ecx
fstp dword ptr [esp]
push edx
mov ecx, esi
call near ptr _ZN11CAutomobile28dmgDrawCarCollidingParticlesERK7CVectorf11eWeaponType
mov eax, dword ptr [esi + edi*4 + 0648h]
mov ecx, dword ptr [eax + 040h]
add eax, 040h
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 09F8h]
test ecx, ecx
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], eax
je short loc_6cc966
call near ptr _ZN10FxSystem_c4KillEv
mov dword ptr [esi + 09F8h], 0
loc_6cc966:
mov ecx, esi
call near ptr _ZN7CEntity11GetRwMatrixEv
test eax, eax
je near ptr loc_6cca3b
push 0
push eax
lea ecx, [esp + 020h]
push ecx
push offset aFire_med
mov ecx, offset g_fxMan
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
test eax, eax
mov dword ptr [esi + 09F8h], eax
je near ptr loc_6cca3b
mov ecx, eax
call near ptr _ZN10FxSystem_c4PlayEv
fld dword ptr [esi + 044h]
fchs
fld dword ptr [esi + 048h]
fchs
fld dword ptr [esi + 04Ch]
fchs
fstp dword ptr [esp + 050h]
fxch st(1)
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 03Ch], edx
fmul dword ptr ds:[unk_858c80]
lea edx, [esp + 03Ch]
push edx
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 054h]
mov eax, dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858c80]
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 048h], ecx
mov ecx, dword ptr [esi + 09F8h]
call near ptr sub_4aa730
mov ecx, dword ptr [esi + 09F8h]
push 1
call near ptr _ZN10FxSystem_c17SetLocalParticlesEh
push 0FA0h
push 07D0h
call near ptr random
add esp, 8
pop edi
mov dword ptr [esi + 09FCh], eax
pop esi
pop ebx
add esp, 048h
ret 018h
loc_6cca2e:
mov eax, dword ptr [esi]
push 0
push esi
mov ecx, esi
call dword ptr [eax + 0A4h]
loc_6cca3b:
pop edi
loc_6cca3c:
pop esi
pop ebx
add esp, 048h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
