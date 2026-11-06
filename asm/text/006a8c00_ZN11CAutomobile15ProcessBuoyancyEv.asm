.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPedDamageResponseCalculator__dtor:near
extern CVector__Magnitude:near
extern CVector__Scale_1:near
extern _CEvent_85B2E0__destructor:near
extern _ZN10CPlayerPed18HandlePlayerBreathEbf:near
extern _ZN10CTimeCycle17GetAmbientRed_ObjEv:near
extern _ZN10CTimeCycle18GetAmbientBlue_ObjEv:near
extern _ZN10CTimeCycle19GetAmbientGreen_ObjEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN14SurfaceInfos_c7IsWaterEj:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK4CPed8IsPlayerEv:near
extern __CIpow:near
extern _eh_handler_6a8c00:near
extern _rand:near
extern _scaleVector:near
extern fMinusOne:byte
extern fOne:byte
extern g_blendDistInv_:byte
extern g_surfaceInfos:byte
extern gravity:byte
extern mod_Buoyancy:byte
extern sub_4afcf0:near
extern unk_858b18:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858cc8:byte
extern unk_858ce8:byte
extern unk_858ef4:byte
extern unk_858f40:byte
extern unk_858fcc:byte
extern unk_859000:byte
extern unk_870fd0:byte
extern unk_871244:byte
extern unk_871248:byte
extern unk_87124c:byte
extern unk_969152:byte
public _ZN11CAutomobile15ProcessBuoyancyEv
public loc_6a8c88
public loc_6a8cb2
public loc_6a8cb8
public loc_6a8cfb
public loc_6a8cfd
public loc_6a8d10
public loc_6a8d3b
public loc_6a8d3f
public loc_6a8d76
public loc_6a8db2
public loc_6a8e1f
public loc_6a8e23
public loc_6a8e9e
public loc_6a8eaf
public loc_6a8eb7
public loc_6a8f2a
public loc_6a8f67
public loc_6a8f77
public loc_6a8fb3
public loc_6a9029
public loc_6a9048
public loc_6a9079
public loc_6a90aa
public loc_6a90cd
public loc_6a90fd
public loc_6a9205
public loc_6a9228
public loc_6a924e
public loc_6a92c2
public loc_6a92ca
public loc_6a9306
public loc_6a9330
public loc_6a935b
public loc_6a9456
public loc_6a946f
public loc_6a948f
public loc_6a9501
public loc_6a9509
public loc_6a954c
public loc_6a956c
public loc_6a95a6
public loc_6a95dd
public loc_6a9653
public loc_6a9660
.text segment byte public use32 'CODE'
_ZN11CAutomobile15ProcessBuoyancyEv:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_6a8c00
push eax
mov dword ptr fs:[0], esp
sub esp, 0E4h
push ebx
push ebp
push esi
push edi
mov esi, ecx
call near ptr _ZN10CTimeCycle17GetAmbientRed_ObjEv
fstp st(0)
call near ptr _ZN10CTimeCycle19GetAmbientGreen_ObjEv
fstp st(0)
call near ptr _ZN10CTimeCycle18GetAmbientBlue_ObjEv
fstp st(0)
call near ptr _rand
mov edx, dword ptr [esi + 0A0h]
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 04Ch]
push ecx
push edx
push esi
mov ecx, offset mod_Buoyancy
call near ptr _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_
test al, al
je near ptr loc_6a956c
mov eax, dword ptr [esi + 0594h]
xor ebp, ebp
cmp eax, 4
jne short loc_6a8c88
fld dword ptr [esi + 04Ch]
fcomp dword ptr ds:[fMinusOne]
fnstsw ax
test ah, 5
jp short loc_6a8c88
mov eax, dword ptr [esi]
push ebp
push esi
mov ecx, esi
call dword ptr [eax + 0A4h]
loc_6a8c88:
mov eax, dword ptr [esi + 040h]
fld dword ptr ds:[unk_858c58]
mov edi, 08000000h
or eax, edi
mov dword ptr [esi + 040h], eax
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov ecx, eax
fnstsw ax
test ah, 041h
jne short loc_6a8cb2
fld dword ptr ds:[unk_858c58]
jmp short loc_6a8cb8
loc_6a8cb2:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_6a8cb8:
fmul dword ptr [esi + 08Ch]
fmul dword ptr ds:[gravity]
fdivr dword ptr [esp + 030h]
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 08Ch]
fmul dword ptr ds:[gravity]
fcom dword ptr [esi + 0A0h]
fnstsw ax
test ah, 041h
jne short loc_6a8cfb
fdiv dword ptr [esi + 0A0h]
fmul dword ptr [esp + 010h]
fmul dword ptr ds:[unk_87124c]
fstp dword ptr [esp + 010h]
jmp short loc_6a8cfd
loc_6a8cfb:
fstp st(0)
loc_6a8cfd:
test cl, 1
je short loc_6a8d10
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
loc_6a8d10:
fld dword ptr [esp + 010h]
fmul dword ptr ds:[g_blendDistInv_]
fsubr dword ptr ds:[fOne]
fld dword ptr ds:[unk_858b8c]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_6a8d3b
fstp st(0)
mov dword ptr [esp + 014h], 03F000000h
jmp short loc_6a8d3f
loc_6a8d3b:
fstp dword ptr [esp + 014h]
loc_6a8d3f:
fld dword ptr [esp + 014h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
cmp word ptr [esi + 022h], 021Bh
fstp dword ptr [esp + 014h]
jne short loc_6a8d76
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne short loc_6a8d76
test byte ptr [esi + 042Bh], 040h
je short loc_6a8db2
loc_6a8d76:
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 044h]
fstp dword ptr [esi + 044h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fstp dword ptr [esi + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 050h]
fstp dword ptr [esi + 050h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 054h]
fstp dword ptr [esi + 054h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 058h]
fstp dword ptr [esi + 058h]
loc_6a8db2:
mov ecx, dword ptr [esi + 0384h]
mov eax, dword ptr [ecx + 0CCh]
xor bl, bl
test eax, 02000000h
je near ptr loc_6a8eb7
fld dword ptr [esi + 084Ch]
fcomp dword ptr ds:[unk_858fcc]
fnstsw ax
test ah, 041h
jne near ptr loc_6a8eb7
mov ax, word ptr [esi + 022h]
cmp ax, 01BFh
je near ptr loc_6a8e9e
cmp ax, 01A1h
je near ptr loc_6a8e9e
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859000]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_6a8e1f
fstp st(0)
mov dword ptr [esp + 024h], 03F800000h
jmp short loc_6a8e23
loc_6a8e1f:
fstp dword ptr [esp + 024h]
loc_6a8e23:
fld dword ptr [esp + 030h]
mov edx, dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b18]
push edx
fld dword ptr [esp + 030h]
lea eax, [esp + 01Ch]
fmul dword ptr ds:[unk_858b18]
push eax
fld dword ptr [esp + 030h]
lea ecx, [esp + 05Ch]
fmul dword ptr ds:[unk_858b18]
push ecx
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
call near ptr _scaleVector
mov ecx, dword ptr [eax]
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
mov ecx, dword ptr [esp + 014h]
push ecx
lea ecx, [esi + 050h]
call near ptr CVector__Scale_1
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_6a9660
jmp short loc_6a8eaf
loc_6a8e9e:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
jne short loc_6a8eb7
loc_6a8eaf:
mov dword ptr [esi + 084Ch], ebp
mov bl, 1
loc_6a8eb7:
mov eax, dword ptr [esi + 040h]
mov ecx, dword ptr [esp + 02Ch]
or eax, edi
mov dword ptr [esi + 040h], eax
mov eax, dword ptr [esp + 028h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 038h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
mov cx, word ptr [esi + 022h]
cmp cx, 01BFh
je short loc_6a8f2a
cmp cx, 01A1h
jne short loc_6a8f67
loc_6a8f2a:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp short loc_6a8f67
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 041h
je near ptr loc_6a9029
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858cc8]
fnstsw ax
test ah, 5
jnp near ptr loc_6a9029
loc_6a8f67:
mov al, byte ptr ds:[unk_969152]
test al, al
jne short loc_6a8f77
cmp cx, 021Bh
jne short loc_6a8fb3
loc_6a8f77:
test byte ptr [esi + 036h], 0F8h
jne short loc_6a8fb3
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne short loc_6a8fb3
mov al, byte ptr [esi + 042Bh]
test al, 040h
jne short loc_6a8fb3
mov edx, dword ptr [esi + 040h]
and edx, 0FFFFFEFFh
and al, 0BFh
mov dword ptr [esi + 040h], edx
mov byte ptr [esi + 042Bh], al
jmp near ptr loc_6a9660
loc_6a8fb3:
test bl, bl
jne near ptr loc_6a9048
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 1
je short loc_6a9048
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858cc8]
fnstsw ax
test ah, 041h
jne short loc_6a9029
fld dword ptr [esi + 07D4h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jnp short loc_6a9048
fld dword ptr [esi + 07D8h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jnp short loc_6a9048
fld dword ptr [esi + 07DCh]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jnp short loc_6a9048
fld dword ptr [esi + 07E0h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jnp short loc_6a9048
loc_6a9029:
mov ecx, dword ptr [esi + 040h]
mov al, byte ptr [esi + 042Bh]
and ecx, 0FFFFFEFFh
and al, 0BFh
mov dword ptr [esi + 040h], ecx
mov byte ptr [esi + 042Bh], al
jmp near ptr loc_6a9660
loc_6a9048:
mov al, byte ptr [esi + 042Bh]
fld dword ptr [esi + 04Ch]
fcomp dword ptr ds:[unk_858ef4]
mov ecx, dword ptr [esi + 040h]
or al, 040h
mov byte ptr [esi + 042Bh], al
or ecx, 0100h
fnstsw ax
mov dword ptr [esi + 040h], ecx
test ah, 5
jp short loc_6a9079
mov dword ptr [esi + 04Ch], 0BDCCCCCDh
loc_6a9079:
fld dword ptr [esi + 08Ch]
fmul dword ptr ds:[unk_871248]
fcomp dword ptr [esi + 0A0h]
fnstsw ax
test ah, 5
jp short loc_6a90aa
fld dword ptr [esi + 08Ch]
fmul dword ptr ds:[unk_871244]
fsubr dword ptr [esi + 0A0h]
fstp dword ptr [esi + 0A0h]
loc_6a90aa:
fld dword ptr [esi + 08Ch]
mov bl, 0EFh
fmul dword ptr ds:[gravity]
fld dword ptr [esi + 0A0h]
fcompp
fnstsw ax
test ah, 5
jp short loc_6a90cd
and byte ptr [esi + 0428h], bl
loc_6a90cd:
mov eax, dword ptr [esi + 0460h]
or ebp, 0FFFFFFFFh
test eax, eax
je near ptr loc_6a9306
or dword ptr [eax + 040h], edi
mov ecx, dword ptr [esi + 0460h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_6a90fd
test byte ptr [esi + 0868h], 4
jne near ptr loc_6a9306
loc_6a90fd:
cmp dword ptr [esi + 0594h], 2
jne near ptr loc_6a9228
fld dword ptr [esi + 07D4h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a9228
fld dword ptr [esi + 07D8h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a9228
fld dword ptr [esi + 07DCh]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a9228
fld dword ptr [esi + 07E0h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a9228
fld dword ptr [esi + 04Ch]
lea edi, [esi + 044h]
fchs
lea ecx, [esp + 018h]
fld dword ptr [edi + 4]
fchs
fld dword ptr [edi]
fchs
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
push 0
push 0
push 0
push 0
push 0
push 035h
push 0
mov ecx, edi
call near ptr CVector__Magnitude
fmul dword ptr [esi + 08Ch]
push ecx
lea edx, [esp + 038h]
fstp dword ptr [esp]
push edx
push edi
push esi
lea ecx, [esp + 08Ch]
call near ptr sub_4afcf0
mov eax, dword ptr [esi + 0460h]
mov eax, dword ptr [eax + 047Ch]
push 0
lea ecx, [esp + 064h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0104h], 0
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [esi + 0460h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6a9205
mov ecx, dword ptr [esi + 0460h]
push 03F800000h
push 1
call near ptr _ZN10CPlayerPed18HandlePlayerBreathEbf
loc_6a9205:
mov al, byte ptr [esi + 0428h]
and al, bl
lea ecx, [esp + 060h]
mov byte ptr [esi + 0428h], al
mov dword ptr [esp + 0FCh], ebp
call near ptr _CEvent_85B2E0__destructor
jmp near ptr loc_6a9306
loc_6a9228:
mov ecx, dword ptr [esi + 0460h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6a924e
mov ecx, dword ptr [esi + 0460h]
push 03F800000h
push 1
call near ptr _ZN10CPlayerPed18HandlePlayerBreathEbf
jmp near ptr loc_6a9306
loc_6a924e:
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push 0
push 3
push 035h
push edx
push esi
lea ecx, [esp + 048h]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 1
push 0
push 0
push 3
push 035h
push eax
push esi
lea ecx, [esp + 07Ch]
mov dword ptr [esp + 0118h], 1
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
mov ecx, dword ptr [esi + 0460h]
push ecx
lea ecx, [esp + 064h]
mov byte ptr [esp + 0100h], 2
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_6a92c2
mov eax, dword ptr [esi + 0460h]
push 1
lea edx, [esp + 09Ch]
push edx
push eax
lea ecx, [esp + 040h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
jmp short loc_6a92ca
loc_6a92c2:
mov byte ptr [esp + 0A2h], 1
loc_6a92ca:
mov ecx, dword ptr [esi + 0460h]
mov eax, dword ptr [ecx + 047Ch]
push 0
lea edx, [esp + 064h]
push edx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 060h]
mov byte ptr [esp + 0FCh], 1
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 034h]
mov dword ptr [esp + 0FCh], ebp
call near ptr CPedDamageResponseCalculator__dtor
loc_6a9306:
mov al, byte ptr [esi + 0488h]
test al, al
mov dword ptr [esp + 024h], 0
jbe near ptr loc_6a9660
lea ebp, [esi + 0464h]
mov ebx, 3
jmp short loc_6a9330
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_6a9330:
mov eax, dword ptr [ebp]
test eax, eax
je near ptr loc_6a954c
or dword ptr [eax + 040h], 08000000h
mov ecx, dword ptr [ebp]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_6a935b
test byte ptr [esi + 0868h], 4
jne near ptr loc_6a954c
loc_6a935b:
cmp dword ptr [esi + 0594h], 2
jne near ptr loc_6a946f
fld dword ptr [esi + 07D4h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a946f
fld dword ptr [esi + 07D8h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a946f
fld dword ptr [esi + 07DCh]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a946f
fld dword ptr [esi + 07E0h]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 044h
jp near ptr loc_6a946f
fld dword ptr [esi + 04Ch]
lea edi, [esi + 044h]
fchs
lea ecx, [esp + 018h]
fld dword ptr [edi + 4]
fchs
fld dword ptr [edi]
fchs
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
push 0
push 0
push 0
push 0
push 0
push 035h
push 0
mov ecx, edi
call near ptr CVector__Magnitude
fmul dword ptr [esi + 08Ch]
push ecx
lea eax, [esp + 038h]
fstp dword ptr [esp]
push eax
push edi
push esi
lea ecx, [esp + 08Ch]
call near ptr sub_4afcf0
mov ecx, dword ptr [ebp]
mov eax, dword ptr [ecx + 047Ch]
push 0
lea edx, [esp + 064h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0104h], ebx
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [ebp]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6a9456
mov ecx, dword ptr [ebp]
push 03F800000h
push 1
call near ptr _ZN10CPlayerPed18HandlePlayerBreathEbf
loc_6a9456:
lea ecx, [esp + 060h]
mov dword ptr [esp + 0FCh], 0FFFFFFFFh
call near ptr _CEvent_85B2E0__destructor
jmp near ptr loc_6a954c
loc_6a946f:
mov ecx, dword ptr [ebp]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6a948f
mov ecx, dword ptr [ebp]
push 03F800000h
push 1
call near ptr _ZN10CPlayerPed18HandlePlayerBreathEbf
jmp near ptr loc_6a954c
loc_6a948f:
mov eax, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push 0
push ebx
push 035h
push eax
push esi
lea ecx, [esp + 048h]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 1
push 0
push 0
push ebx
push 035h
push ecx
push esi
lea ecx, [esp + 0CCh]
mov dword ptr [esp + 0118h], 4
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
mov edx, dword ptr [ebp]
push edx
lea ecx, [esp + 0B4h]
mov byte ptr [esp + 0100h], 5
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_6a9501
mov ecx, dword ptr [ebp]
push 1
lea eax, [esp + 0ECh]
push eax
push ecx
lea ecx, [esp + 040h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
jmp short loc_6a9509
loc_6a9501:
mov byte ptr [esp + 0F2h], 1
loc_6a9509:
mov edx, dword ptr [ebp]
mov eax, dword ptr [edx + 047Ch]
push 0
lea ecx, [esp + 0B4h]
push ecx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 0B0h]
mov byte ptr [esp + 0FCh], 4
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 034h]
mov dword ptr [esp + 0FCh], 0FFFFFFFFh
call near ptr CPedDamageResponseCalculator__dtor
loc_6a954c:
mov eax, dword ptr [esp + 024h]
movzx edx, byte ptr [esi + 0488h]
inc eax
add ebp, 4
cmp eax, edx
mov dword ptr [esp + 024h], eax
jl near ptr loc_6a9330
jmp near ptr loc_6a9660
loc_6a956c:
mov cl, byte ptr [esi + 042Bh]
mov eax, dword ptr [esi + 040h]
and cl, 0BFh
and eax, 0F7FFFEFFh
mov dword ptr [esi + 040h], eax
mov eax, dword ptr [esi + 0384h]
mov byte ptr [esi + 042Bh], cl
mov ecx, dword ptr [eax + 024h]
mov dword ptr [esi + 0A0h], ecx
lea ebx, [esi + 07D4h]
lea edi, [esi + 072Ch]
mov ebp, 4
loc_6a95a6:
fld dword ptr [ebx]
fcomp dword ptr ds:[unk_870fd0]
fnstsw ax
test ah, 5
jp near ptr loc_6a9653
movzx edx, byte ptr [edi + 01Bh]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c7IsWaterEj
test al, al
je near ptr loc_6a9653
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6a95dd
lea ecx, [esi + 4]
loc_6a95dd:
fld dword ptr [eax + 020h]
sub esp, 0Ch
fmul dword ptr ds:[unk_858c24]
fld dword ptr [eax + 024h]
fmul dword ptr ds:[unk_858c24]
fld dword ptr [eax + 028h]
mov eax, esp
fmul dword ptr ds:[unk_858c24]
fstp dword ptr [esp + 0B8h]
fxch st(1)
fadd dword ptr [edi - 8]
fstp dword ptr [esp + 060h]
fadd dword ptr [edi - 4]
fld dword ptr [esp + 0B8h]
fadd dword ptr [edi]
fld dword ptr [esp + 060h]
fsub dword ptr [ecx]
fstp dword ptr [esp + 024h]
fxch st(1)
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
lea edx, [esp + 040h]
mov dword ptr [eax + 8], ecx
push edx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
loc_6a9653:
add ebx, 4
add edi, 02Ch
dec ebp
jne near ptr loc_6a95a6
loc_6a9660:
mov ecx, dword ptr [esp + 0F4h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0F0h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
