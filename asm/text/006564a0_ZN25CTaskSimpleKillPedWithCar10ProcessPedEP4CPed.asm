.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPedDamageResponseCalculator__dtor:near
extern _CEvent_85AFA8__constructor:near
extern _CEvent_85AFA8__destructor:near
extern _Z19GetEventGlobalGroupv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN13CLocalisation13KnockDownPedsEv:near
extern _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical:near
extern _ZN21CAEVehicleAudioEntity13AddAudioEventEif:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK25CTaskSimpleKillPedWithCar15DamageCarBonnetEPK4CPed:near
extern _ZNK25CTaskSimpleKillPedWithCar16SetPlayerPadJoltEv:near
extern _eh_handler_6564a0:near
extern fOne:byte
extern fZero:byte
extern unk_858b1c:byte
extern unk_858c20:byte
extern unk_858fdc:byte
extern unk_859014:byte
extern unk_862cd0:byte
extern unk_862e1c:byte
extern unk_864f98:byte
extern unk_86f130:byte
public _ZN25CTaskSimpleKillPedWithCar10ProcessPedEP4CPed
public loc_6564d4
public loc_6564d7
public loc_6564e7
public loc_6565fc
public loc_656613
public loc_656617
public loc_65669b
public loc_6566ad
public loc_6566b6
public loc_65671c
public loc_65675a
public loc_65677b
public loc_656781
public loc_6567b2
public loc_6567b5
public loc_656824
public loc_656883
public loc_656887
public loc_6568a2
public loc_65693a
public loc_656947
public loc_656954
public loc_656961
public def_656933
public loc_656993
public loc_65699b
public loc_6569d9
public loc_6569dc
public loc_656a29
public jpt_656933
.text segment byte public use32 'CODE'
_ZN25CTaskSimpleKillPedWithCar10ProcessPedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_6564a0
push eax
mov dword ptr fs:[0], esp
sub esp, 0B4h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 0D0h]
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
mov ebp, ecx
je short loc_6564d4
add eax, 030h
jmp short loc_6564d7
loc_6564d4:
lea eax, [esi + 4]
loc_6564d7:
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ecx + 014h]
test edx, edx
lea edi, [edx + 030h]
jne short loc_6564e7
lea edi, [ecx + 4]
loc_6564e7:
fld dword ptr [eax]
push ecx
fsub dword ptr [edi]
push esi
fstp dword ptr [esp + 038h]
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 03Ch]
fld dword ptr [eax + 8]
mov eax, dword ptr [ecx + 014h]
fsub dword ptr [edi + 8]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 040h]
fmul dword ptr [eax + 8]
fld dword ptr [esp + 03Ch]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 040h]
fmul dword ptr [eax + 028h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [eax + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [eax + 020h]
faddp st(1), st(0)
fstp dword ptr [esp + 058h]
fld dword ptr [eax + 018h]
fmul dword ptr [ecx + 04Ch]
fld dword ptr [eax + 014h]
fmul dword ptr [ecx + 048h]
faddp st(1), st(0)
fld dword ptr [eax + 010h]
movsx eax, word ptr [ecx + 022h]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fmul dword ptr [ecx + 044h]
mov edx, dword ptr [eax + 014h]
mov edx, dword ptr [edx + 0Ch]
mov dword ptr [esp + 05Ch], edx
faddp st(1), st(0)
mov edx, dword ptr [eax + 014h]
mov edx, dword ptr [edx + 010h]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [eax + 014h]
mov eax, dword ptr [eax + 014h]
mov edx, dword ptr [edx + 4]
mov eax, dword ptr [eax + 014h]
mov dword ptr [esp + 02Ch], edx
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 028h], eax
call near ptr _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical
fld dword ptr [esp + 024h]
mov ecx, eax
fabs
add esp, 8
fld dword ptr [esp + 054h]
fmul dword ptr ds:[unk_862cd0]
mov dword ptr [esp + 03Ch], ecx
mov ebx, 031h
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_6566b6
fld dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], 3
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6565fc
mov dword ptr [esp + 01Ch], 1
loc_6565fc:
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_656613
fld dword ptr [esp + 028h]
jmp short loc_656617
loc_656613:
fld dword ptr [esp + 024h]
loc_656617:
fmul dword ptr ds:[unk_862e1c]
fabs
fld dword ptr [esp + 04Ch]
fabs
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_6568a2
mov eax, dword ptr [ebp + 8]
fld dword ptr [eax + 04Ch]
add eax, 044h
fmul dword ptr ds:[unk_858c20]
lea ecx, [esi + 044h]
fld dword ptr [eax + 4]
xor edi, edi
fmul dword ptr ds:[unk_858c20]
mov ebx, 032h
fld dword ptr [eax]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx], edx
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 8], edx
mov dword ptr [esi + 04Ch], edi
call near ptr _ZN13CLocalisation13KnockDownPedsEv
test al, al
je short loc_65669b
mov ecx, dword ptr [ebp + 8]
push edi
push 077h
add ecx, 0138h
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
loc_65669b:
mov eax, dword ptr [esp + 03Ch]
cmp eax, 1
je short loc_6566ad
cmp eax, 3
jne near ptr loc_6568a2
loc_6566ad:
mov dword ptr [esp + 03Ch], edi
jmp near ptr loc_6568a2
loc_6566b6:
fld dword ptr [esp + 050h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_656824
mov edx, dword ptr [ebp + 8]
mov ecx, dword ptr [edx + 014h]
fld dword ptr [ecx + 018h]
mov dword ptr [esp + 01Ch], 4
fcomp dword ptr ds:[unk_858fdc]
mov ebx, 031h
fnstsw ax
test ah, 5
jp short loc_65671c
fld dword ptr [esp + 024h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 028h]
faddp st(1), st(0)
fadd dword ptr [edi + 8]
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_65677b
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 024h]
jmp short loc_656781
loc_65671c:
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_65675a
fld dword ptr [esp + 028h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 028h]
faddp st(1), st(0)
fadd dword ptr [edi + 8]
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
je short loc_656781
fsub dword ptr [esp + 024h]
jmp short loc_656781
loc_65675a:
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 028h]
fadd dword ptr [edi + 8]
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_65677b
fld dword ptr [esp + 028h]
jmp short loc_656781
loc_65677b:
fld dword ptr [esp + 024h]
fchs
loc_656781:
fld dword ptr [edx + 04Ch]
lea eax, [edx + 044h]
fld dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fdivp st(1), st(0)
je short loc_6567b2
add ecx, 030h
jmp short loc_6567b5
loc_6567b2:
lea ecx, [esi + 4]
loc_6567b5:
fxch st(1)
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
fdiv st(0), st(1)
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 020h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
lea ecx, [esi + 044h]
fmul dword ptr [esp + 020h]
push esi
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
mov dword ptr [ecx], edx
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], eax
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
mov ecx, ebp
call near ptr _ZNK25CTaskSimpleKillPedWithCar15DamageCarBonnetEPK4CPed
jmp short loc_6568a2
loc_656824:
mov eax, dword ptr [ebp + 8]
fld dword ptr [eax + 04Ch]
add eax, 044h
fmul dword ptr ds:[unk_858c20]
mov dword ptr [esp + 01Ch], 5
fld dword ptr [eax + 4]
mov ebx, 032h
fmul dword ptr ds:[unk_858c20]
fld dword ptr [eax]
lea eax, [esi + 044h]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [eax], edx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], edx
xor eax, eax
cmp ecx, 1
mov dword ptr [esi + 04Ch], eax
je short loc_656883
cmp ecx, 3
jne short loc_656887
loc_656883:
mov dword ptr [esp + 03Ch], eax
loc_656887:
call near ptr _ZN13CLocalisation13KnockDownPedsEv
test al, al
je short loc_6568a2
mov ecx, dword ptr [ebp + 8]
push 0
push 077h
add ecx, 0138h
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
loc_6568a2:
mov eax, dword ptr [ebp + 8]
push eax
push esi
lea ecx, [esp + 074h]
call near ptr _CEvent_85AFA8__constructor
lea ecx, [esp + 06Ch]
push 0
push ecx
mov dword ptr [esp + 0D4h], 0
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
mov edx, dword ptr ds:[unk_86f130]
mov eax, dword ptr [ebp + 8]
push 0
push 9
push ebx
push edx
push eax
lea ecx, [esp + 06Ch]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov ecx, dword ptr [esi + 046Ch]
mov edx, dword ptr [esp + 03Ch]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr ecx, 8
and ecx, 0FFFFFF01h
push ecx
mov ecx, dword ptr [ebp + 8]
push 0
push edx
push 9
push ebx
push eax
push ecx
lea ecx, [esp + 09Ch]
mov byte ptr [esp + 0E8h], 1
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
mov edi, dword ptr [esp + 01Ch]
lea eax, [edi - 1]
cmp eax, 4
mov byte ptr [esp + 0CCh], 2
db 077h,039h ; ja 0x65696c
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x656ac4]
dd offset jpt_656933
loc_65693a:
mov dword ptr [esp + 0A0h], 9
jmp short def_656933
loc_656947:
mov dword ptr [esp + 0A0h], 4
jmp short def_656933
loc_656954:
mov dword ptr [esp + 0A0h], 5
jmp short def_656933
loc_656961:
mov dword ptr [esp + 0A0h], 6
def_656933:
push esi
lea ecx, [esp + 084h]
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_656993
push 1
lea edx, [esp + 0BCh]
push edx
push esi
lea ecx, [esp + 064h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
jmp short loc_65699b
loc_656993:
mov byte ptr [esp + 0C2h], 1
loc_65699b:
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 084h]
push ecx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, ebp
call near ptr _ZNK25CTaskSimpleKillPedWithCar16SetPlayerPadJoltEv
mov ecx, dword ptr [esi + 046Ch]
mov eax, dword ptr [esi + 0470h]
and ecx, 0FFFFFFFEh
cmp edi, 4
mov dword ptr [esi + 046Ch], ecx
jne short loc_6569d9
or eax, 010h
jmp short loc_6569dc
loc_6569d9:
and eax, 0FFFFFFEFh
loc_6569dc:
mov ecx, dword ptr [esp + 038h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esi + 0470h], eax
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 048h], ecx
lea ecx, [esp + 040h]
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebp + 8]
fld dword ptr [ecx + 08Ch]
fmul dword ptr ds:[unk_864f98]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_656a29
fstp st(0)
fld dword ptr ds:[fOne]
loc_656a29:
fmul dword ptr ds:[unk_859014]
sub esp, 0Ch
fld dword ptr [esp + 04Ch]
mov edx, esp
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
mov dword ptr [edx], eax
fmul st(0), st(1)
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
mov dword ptr [edx + 4], eax
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
mov dword ptr [edx + 8], eax
fstp st(0)
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
lea ecx, [esp + 080h]
mov byte ptr [esp + 0CCh], 1
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 058h]
mov byte ptr [esp + 0CCh], 0
call near ptr CPedDamageResponseCalculator__dtor
lea ecx, [esp + 06Ch]
mov dword ptr [esp + 0CCh], 0FFFFFFFFh
call near ptr _CEvent_85AFA8__destructor
mov ecx, dword ptr [esp + 0C4h]
pop edi
pop esi
pop ebp
mov al, 1
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0C0h
ret 4
nop
jpt_656933:
dd offset loc_656954
dd offset def_656933
dd offset loc_656961
dd offset loc_656947
dd offset loc_65693a
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
