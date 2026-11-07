.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern fZero:byte
extern unk_8a6264:byte
public CEventGunShotWhizzedBy__m14
public _ZNK22CEventGunShotWhizzedBy10AffectsPedEv
public loc_4b517d
public loc_4b51eb
public loc_4b5224
public loc_4b522e
public loc_4b5230
.text segment byte public use32 'CODE'
CEventGunShotWhizzedBy__m14:
_ZNK22CEventGunShotWhizzedBy10AffectsPedEv:
sub esp, 018h
push esi
push edi
mov edi, dword ptr [esp + 024h]
mov esi, ecx
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4b5230
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4b5230
fld dword ptr [esi + 024h]
lea ecx, [esp + 8]
fsub dword ptr [esi + 018h]
fstp dword ptr [esp + 8]
fld dword ptr [esi + 028h]
fsub dword ptr [esi + 01Ch]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esi + 02Ch]
fsub dword ptr [esi + 020h]
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_4b517d
lea eax, [edi + 4]
loc_4b517d:
fld dword ptr [eax]
fsub dword ptr [esi + 018h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 01Ch]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 020h]
fmul dword ptr [esp + 010h]
fxch st(1)
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 8]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4b522e
test ecx, ecx
fld dword ptr [esp + 8]
fmul st(0), st(1)
lea eax, [ecx + 030h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fld dword ptr [esp + 8]
fadd dword ptr [esi + 018h]
fld dword ptr [esp + 0Ch]
fadd dword ptr [esi + 01Ch]
fstp dword ptr [esp + 018h]
jne short loc_4b51eb
lea eax, [edi + 4]
loc_4b51eb:
fsubr dword ptr [eax]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr ds:[unk_8a6264]
fmul dword ptr ds:[unk_8a6264]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_4b5224
pop edi
mov eax, 1
pop esi
add esp, 018h
ret 4
loc_4b5224:
pop edi
xor eax, eax
pop esi
add esp, 018h
ret 4
loc_4b522e:
fstp st(0)
loc_4b5230:
pop edi
xor al, al
pop esi
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
