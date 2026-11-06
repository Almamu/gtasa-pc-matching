.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPedDamageResponseCalculator__dtor:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _eh_handler_653f90:near
extern fOne:byte
extern unk_858f34:byte
extern unk_864f98:byte
extern unk_86ebc4:byte
extern unk_86f134:byte
public _ZN25CTaskSimpleHurtPedWithCar10ProcessPedEP4CPed
public loc_654039
public loc_654059
public loc_6540c8
public loc_6540cb
public loc_6540d7
public loc_6540da
public loc_654125
.text segment byte public use32 'CODE'
_ZN25CTaskSimpleHurtPedWithCar10ProcessPedEP4CPed:
push -1
push offset _eh_handler_653f90
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 070h
push ebp
push esi
mov esi, dword ptr [esp + 088h]
push edi
mov edi, ecx
mov eax, dword ptr [edi + 8]
push eax
push esi
call near ptr _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical
mov ecx, dword ptr ds:[unk_86f134]
mov edx, dword ptr [edi + 8]
add esp, 8
push 0
push 3
push 031h
push ecx
push edx
lea ecx, [esp + 038h]
mov ebp, eax
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov eax, dword ptr [esi + 046Ch]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edx, dword ptr [edi + 8]
shr eax, 8
and eax, 0FFFFFF01h
push eax
push 0
push ebp
push 3
push 031h
push ecx
push edx
lea ecx, [esp + 054h]
mov dword ptr [esp + 0A0h], 0
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 03Ch]
mov byte ptr [esp + 088h], 1
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_654039
push 1
lea eax, [esp + 074h]
push eax
push esi
lea ecx, [esp + 030h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
loc_654039:
mov al, byte ptr [esp + 078h]
test al, al
mov byte ptr [edi + 010h], al
je short loc_654059
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 03Ch]
push ecx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
loc_654059:
mov ecx, dword ptr [esi + 046Ch]
and dword ptr [esi + 0470h], 0FFFFFFEFh
and ecx, 0FFFFFFFEh
mov dword ptr [esi + 046Ch], ecx
mov eax, dword ptr [edi + 8]
fld dword ptr [eax + 04Ch]
add eax, 044h
fmul dword ptr ds:[unk_858f34]
lea edx, [esi + 044h]
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_858f34]
fld dword ptr [eax]
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx + 8], eax
mov dword ptr [esi + 04Ch], 0
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_6540c8
add ecx, 030h
jmp short loc_6540cb
loc_6540c8:
lea ecx, [eax + 4]
loc_6540cb:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6540d7
add eax, 030h
jmp short loc_6540da
loc_6540d7:
lea eax, [esi + 4]
loc_6540da:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 0Ch]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [edi + 8]
fld dword ptr [ecx + 08Ch]
fmul dword ptr ds:[unk_864f98]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_654125
fstp st(0)
fld dword ptr ds:[fOne]
loc_654125:
fmul dword ptr ds:[unk_86ebc4]
sub esp, 0Ch
fld dword ptr [esp + 018h]
mov edx, esp
fmul st(0), st(1)
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
mov dword ptr [edx], eax
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
mov dword ptr [edx + 4], eax
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx + 8], eax
fstp st(0)
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
lea ecx, [esp + 038h]
mov byte ptr [esp + 084h], 0
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 024h]
mov dword ptr [esp + 084h], 0FFFFFFFFh
call near ptr CPedDamageResponseCalculator__dtor
mov ecx, dword ptr [esp + 07Ch]
pop edi
pop esi
mov al, 1
mov dword ptr fs:[0], ecx
pop ebp
add esp, 07Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
