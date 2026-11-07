.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CObject14CanBeTargettedEv:near
extern CVector__Magnitude:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _Pi:byte
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN10CGameLogic29bPlayersCannotTargetEachotherE:byte
extern _ZN10CPlayerPed14EvaluateTargetEP7CEntityPS1_Pfffb:near
extern _ZN11CTagManager5IsTagEPK7CEntity:near
extern _ZN11CTagManager8GetAlphaEP7CEntity:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN4CPad16GetPedWalkUpDownEv:near
extern _ZN4CPad19GetPedWalkLeftRightEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _minusPi:byte
extern _twoPi:byte
extern fZero:byte
extern sub_5f7f40:near
extern sub_609f80:near
extern sub_60b550:near
extern unk_858b34:byte
extern unk_858fe4:byte
extern unk_859000:byte
extern unk_8631d4:byte
extern unk_8d2438:byte
extern unk_8d243c:byte
extern unk_8d2440:byte
extern unk_b6f178:byte
public _ZN10CPlayerPed22FindWeaponLockOnTargetEv
public loc_60dcac
public loc_60dcb9
public loc_60dcca
public loc_60dcd4
public loc_60dd1f
public loc_60dd26
public loc_60dd33
public loc_60dd63
public loc_60dd69
public loc_60dd73
public loc_60ddb5
public loc_60de0d
public loc_60de3c
public loc_60de43
public loc_60de77
public loc_60de7a
public loc_60ded0
public loc_60df07
public loc_60df17
public loc_60df1a
public loc_60df6e
public loc_60df81
public loc_60df90
public loc_60df98
public loc_60df9a
public loc_60df9c
public loc_60dfd2
public loc_60dfe9
public loc_60dff6
public loc_60e013
public loc_60e084
public loc_60e0a3
public loc_60e0b0
public loc_60e0cf
public loc_60e0dc
public loc_60e0e5
public loc_60e0e8
public loc_60e0f1
public loc_60e0f4
public loc_60e121
public loc_60e134
public loc_60e141
public loc_60e154
public loc_60e163
public loc_60e1ae
public loc_60e1e7
public loc_60e220
public loc_60e233
public loc_60e240
public loc_60e253
public loc_60e262
public loc_60e28a
public loc_60e296
public loc_60e29e
public loc_60e2a1
public loc_60e305
public loc_60e30d
public loc_60e315
public loc_60e331
public loc_60e378
public loc_60e37b
public loc_60e3d0
public loc_60e3d8
public loc_60e401
public loc_60e43b
public loc_60e43e
public loc_60e493
public loc_60e49b
public loc_60e4c6
public loc_60e4f2
public loc_60e502
.text segment byte public use32 'CODE'
_ZN10CPlayerPed22FindWeaponLockOnTargetEv:
sub esp, 094h
push ebx
push ebp
push esi
push edi
mov edi, ecx
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov esi, dword ptr [eax + edi*1 + 05A0h]
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push esi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ebx, eax
mov eax, dword ptr [edi + 071Ch]
mov ecx, dword ptr [ebx + 4]
lea ebp, [edi + 071Ch]
xor esi, esi
add esp, 8
cmp eax, esi
mov dword ptr [esp + 038h], ebx
mov dword ptr [esp + 024h], ecx
je near ptr loc_60dd33
mov ecx, dword ptr [eax + 014h]
cmp ecx, esi
lea esi, [ecx + 030h]
jne short loc_60dcac
lea esi, [eax + 4]
loc_60dcac:
mov edx, dword ptr [edi + 014h]
test edx, edx
lea ecx, [edx + 030h]
jne short loc_60dcb9
lea ecx, [edi + 4]
loc_60dcb9:
fld dword ptr [esi]
fsub dword ptr [ecx]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea esi, [ecx + 030h]
jne short loc_60dcca
lea esi, [eax + 4]
loc_60dcca:
test edx, edx
lea ecx, [edx + 030h]
jne short loc_60dcd4
lea ecx, [edi + 4]
loc_60dcd4:
fld dword ptr [esi + 4]
mov edx, dword ptr [ebx + 4]
fsub dword ptr [ecx + 4]
push edi
push eax
mov dword ptr [esp + 018h], edx
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 020h]
call near ptr _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_
fmul dword ptr [esp + 018h]
add esp, 8
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 1
je near ptr loc_60dfe9
mov ecx, dword ptr [ebp]
test ecx, ecx
je short loc_60dd1f
push ebp
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60dd1f:
mov dword ptr [ebp], 0
loc_60dd26:
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 094h
ret
loc_60dd33:
mov eax, dword ptr [edi + 014h]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 010h]
push ecx
push edx
mov dword ptr [esp + 024h], esi
mov dword ptr [esp + 044h], 0C61C4000h
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [edi + 0598h]
add esp, 8
cmp eax, esi
jne short loc_60dd63
push esi
jmp short loc_60dd69
loc_60dd63:
cmp eax, 1
jne short loc_60dd73
push eax
loc_60dd69:
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov esi, eax
loc_60dd73:
mov ecx, esi
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
movsx eax, ax
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fabs
fcomp dword ptr ds:[unk_858b34]
fnstsw ax
test ah, 041h
je short loc_60ddb5
mov ecx, esi
call near ptr _ZN4CPad16GetPedWalkUpDownEv
movsx ecx, ax
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fabs
fcomp dword ptr ds:[unk_858b34]
fnstsw ax
test ah, 041h
jne short loc_60de0d
loc_60ddb5:
mov ecx, esi
call near ptr _ZN4CPad16GetPedWalkUpDownEv
movsx edx, ax
mov dword ptr [esp + 010h], edx
push ecx
mov ecx, esi
fild dword ptr [esp + 014h]
fstp dword ptr [esp]
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
movsx eax, ax
neg eax
mov dword ptr [esp + 014h], eax
push ecx
fild dword ptr [esp + 018h]
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fsub dword ptr ds:[unk_b6f178]
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 028h]
add esp, 014h
loc_60de0d:
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
cmp dword ptr [edx + edi*1 + 05A0h], 029h
jne near ptr loc_60dff6
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_60de3c
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
fstp dword ptr [esp + 018h]
jmp short loc_60de43
loc_60de3c:
mov ecx, dword ptr [edi + 010h]
mov dword ptr [esp + 018h], ecx
loc_60de43:
test eax, eax
fld dword ptr [eax + 010h]
fmul dword ptr ds:[unk_859000]
mov dword ptr [esp + 010h], 040490FDBh
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 014h]
fmul dword ptr ds:[unk_859000]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 018h]
fmul dword ptr ds:[unk_859000]
je short loc_60de77
add eax, 030h
jmp short loc_60de7a
loc_60de77:
lea eax, [edi + 4]
loc_60de7a:
fadd dword ptr [eax + 8]
xor esi, esi
fld dword ptr [esp + 030h]
push esi
fadd dword ptr [eax + 4]
push esi
fld dword ptr [esp + 034h]
push esi
fadd dword ptr [eax]
push esi
push 1
lea edx, [esp + 078h]
push edx
fstp dword ptr [esp + 044h]
push 0Fh
lea eax, [esp + 044h]
fstp dword ptr [esp + 04Ch]
push eax
push esi
fstp dword ptr [esp + 058h]
lea ecx, [esp + 050h]
push 041000000h
push ecx
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
xor ebp, ebp
add esp, 02Ch
cmp word ptr [esp + 028h], bp
jle near ptr loc_60dff6
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_60ded0:
mov edx, dword ptr [esp + ebp*4 + 064h]
push edx
call near ptr _ZN11CTagManager5IsTagEPK7CEntity
add esp, 4
test al, al
je near ptr loc_60df9c
mov eax, dword ptr [esp + ebp*4 + 064h]
push eax
call near ptr _ZN11CTagManager8GetAlphaEP7CEntity
add esp, 4
cmp al, 0FFh
jae near ptr loc_60df9c
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_60df07
lea edx, [edi + 4]
loc_60df07:
mov ecx, dword ptr [esp + ebp*4 + 064h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_60df17
add eax, 030h
jmp short loc_60df1a
loc_60df17:
lea eax, [ecx + 4]
loc_60df1a:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fld st(2)
fmul st(0), st(3)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_60df98
fxch st(1)
fchs
fxch st(1)
fpatan
fsub dword ptr [esp + 018h]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_60df6e
fadd dword ptr ds:[_twoPi]
jmp short loc_60df81
loc_60df6e:
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_60df81
fsub dword ptr ds:[_twoPi]
loc_60df81:
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_60df90
test esi, esi
jne short loc_60df9a
loc_60df90:
fstp dword ptr [esp + 010h]
mov esi, ecx
jmp short loc_60df9c
loc_60df98:
fstp st(0)
loc_60df9a:
fstp st(0)
loc_60df9c:
movsx ecx, word ptr [esp + 028h]
inc ebp
cmp ebp, ecx
jl near ptr loc_60ded0
test esi, esi
je short loc_60dff6
push esi
push edi
call near ptr sub_60b550
add esp, 8
test al, al
jne short loc_60dff6
mov ecx, dword ptr [edi + 071Ch]
test ecx, ecx
lea ebx, [edi + 071Ch]
je short loc_60dfd2
push ebx
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60dfd2:
push ebx
mov ecx, esi
mov dword ptr [ebx], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov edx, dword ptr [edi + 0480h]
mov byte ptr [edx + 085h], 1
loc_60dfe9:
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 094h
ret
loc_60dff6:
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov ebx, dword ptr [edx + 8]
test ebx, ebx
mov dword ptr [esp + 024h], edx
je near ptr loc_60e315
mov ecx, ebx
imul ecx, ecx, 07C4h
loc_60e013:
mov eax, dword ptr [edx + 4]
dec ebx
sub ecx, 07C4h
test byte ptr [ebx + eax*1], 080h
mov dword ptr [esp + 018h], ecx
jne near ptr loc_60e30d
mov esi, dword ptr [edx]
add esi, ecx
je near ptr loc_60e30d
cmp esi, edi
je near ptr loc_60e30d
mov eax, dword ptr [esi + 0530h]
cmp eax, 036h
je near ptr loc_60e30d
cmp eax, 037h
je near ptr loc_60e30d
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_60e084
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je near ptr loc_60e30d
cmp dword ptr [eax + 0590h], 9
je short loc_60e084
test byte ptr [eax + 042Dh], 4
je near ptr loc_60e30d
loc_60e084:
test dword ptr [esi + 0470h], 010000000h
jne near ptr loc_60e30d
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_60e0a3
cmp eax, 1
jne short loc_60e0b0
loc_60e0a3:
mov al, byte ptr ds:[_ZN10CGameLogic29bPlayersCannotTargetEachotherE]
test al, al
jne near ptr loc_60e30d
loc_60e0b0:
push edi
push esi
call near ptr sub_5f7f40
add esp, 8
test al, al
jne near ptr loc_60e305
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
lea ebp, [ecx + 030h]
jne short loc_60e0cf
lea ebp, [esi + 4]
loc_60e0cf:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_60e0dc
lea edx, [edi + 4]
loc_60e0dc:
test ecx, ecx
je short loc_60e0e5
add ecx, 030h
jmp short loc_60e0e8
loc_60e0e5:
lea ecx, [esi + 4]
loc_60e0e8:
test eax, eax
je short loc_60e0f1
add eax, 030h
jmp short loc_60e0f4
loc_60e0f1:
lea eax, [edi + 4]
loc_60e0f4:
fld dword ptr [ebp + 4]
sub esp, 8
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 4]
fld dword ptr [ecx]
fsub dword ptr [eax]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fsub dword ptr [esp + 01Ch]
add esp, 8
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_60e134
loc_60e121:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_60e121
loc_60e134:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_60e154
loc_60e141:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_60e141
loc_60e154:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_60e163
fchs
loc_60e163:
fld dword ptr ds:[unk_8d243c]
fmul dword ptr ds:[unk_8631d4]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_60e305
mov eax, dword ptr [edi + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_60e1ae
lea ebp, [edi + 4]
loc_60e1ae:
mov ecx, dword ptr ds:[unk_8d2440]
push ecx
lea edx, [esp + 030h]
push edx
lea eax, [esp + 060h]
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 050h]
push ebp
push ecx
call near ptr CVector__Sub
mov eax, dword ptr [esi + 014h]
add esp, 018h
test eax, eax
lea ecx, [eax + 030h]
jne near ptr loc_60e296
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_60e1e7:
fld dword ptr [ecx + 4]
sub esp, 8
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 4]
fld dword ptr [eax]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fsub dword ptr [esp + 01Ch]
add esp, 8
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_60e233
jmp short loc_60e220
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_60e220:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_60e220
loc_60e233:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_60e253
loc_60e240:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_60e240
loc_60e253:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_60e262
fchs
loc_60e262:
fld dword ptr ds:[unk_8d2438]
fmul dword ptr ds:[unk_8631d4]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_60e305
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_60e28a
lea ecx, [edi + 4]
loc_60e28a:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_60e29e
add eax, 030h
jmp short loc_60e2a1
loc_60e296:
add eax, 030h
jmp near ptr loc_60e1e7
loc_60e29e:
lea eax, [esi + 4]
loc_60e2a1:
push ecx
push eax
lea edx, [esp + 054h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 038h]
mov ecx, dword ptr [eax + 4]
push edi
push esi
mov dword ptr [esp + 030h], ecx
call near ptr _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_
fmul dword ptr [esp + 030h]
add esp, 8
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_60e305
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 010h]
push 0
push edx
push eax
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 02Ch]
push edx
push esi
mov ecx, edi
call near ptr _ZN10CPlayerPed14EvaluateTargetEP7CEntityPS1_Pfffb
loc_60e305:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 024h]
loc_60e30d:
test ebx, ebx
jne near ptr loc_60e013
loc_60e315:
mov eax, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov ebp, dword ptr [eax + 8]
test ebp, ebp
mov dword ptr [esp + 020h], eax
je near ptr loc_60e3d8
mov ebx, ebp
imul ebx, ebx, 019Ch
loc_60e331:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [ecx + ebp*1 - 1]
dec ebp
sub ebx, 019Ch
test dl, dl
js near ptr loc_60e3d0
mov esi, dword ptr [eax]
add esi, ebx
je short loc_60e3d0
mov ecx, esi
call near ptr _ZN7CObject14CanBeTargettedEv
test al, al
je short loc_60e3d0
test byte ptr [esi + 0140h], 040h
jne short loc_60e3d0
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_60e3d0
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_60e378
add eax, 030h
jmp short loc_60e37b
loc_60e378:
lea eax, [esi + 4]
loc_60e37b:
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
lea ecx, [edx + edi*1 + 05A0h]
push 1
push ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr sub_609f80
test al, al
je short loc_60e3d0
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 038h]
mov eax, dword ptr [edx + 4]
push 1
push ecx
push eax
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 02Ch]
push edx
push esi
mov ecx, edi
call near ptr _ZN10CPlayerPed14EvaluateTargetEP7CEntityPS1_Pfffb
loc_60e3d0:
test ebp, ebp
jne near ptr loc_60e331
loc_60e3d8:
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
je near ptr loc_60e49b
mov eax, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebp, dword ptr [eax + 8]
test ebp, ebp
mov dword ptr [esp + 020h], eax
je near ptr loc_60e49b
mov ebx, ebp
imul ebx, ebx, 0A18h
loc_60e401:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [ecx + ebp*1 - 1]
dec ebp
sub ebx, 0A18h
test dl, dl
js short loc_60e493
mov esi, dword ptr [eax]
add esi, ebx
je short loc_60e493
test dword ptr [esi + 040h], 020000000h
jne short loc_60e493
cmp dword ptr [esi + 0594h], 0Ah
je short loc_60e493
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_60e43b
add eax, 030h
jmp short loc_60e43e
loc_60e43b:
lea eax, [esi + 4]
loc_60e43e:
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
lea ecx, [edx + edi*1 + 05A0h]
push 1
push ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr sub_609f80
test al, al
je short loc_60e493
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 038h]
mov eax, dword ptr [edx + 4]
push 1
push ecx
push eax
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 02Ch]
push edx
push esi
mov ecx, edi
call near ptr _ZN10CPlayerPed14EvaluateTargetEP7CEntityPS1_Pfffb
loc_60e493:
test ebp, ebp
jne near ptr loc_60e401
loc_60e49b:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
je near ptr loc_60dd26
mov al, byte ptr [eax + 036h]
mov ecx, dword ptr [edi + 071Ch]
and al, 7
cmp al, 3
jne short loc_60e4f2
test ecx, ecx
je short loc_60e4c6
lea eax, [edi + 071Ch]
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60e4c6:
mov ecx, dword ptr [esp + 01Ch]
lea eax, [edi + 071Ch]
push eax
mov dword ptr [eax], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov ecx, dword ptr [edi + 0480h]
mov byte ptr [ecx + 085h], 1
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 094h
ret
loc_60e4f2:
test ecx, ecx
je short loc_60e502
lea eax, [edi + 071Ch]
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60e502:
mov ecx, dword ptr [esp + 01Ch]
lea eax, [edi + 071Ch]
push eax
mov dword ptr [eax], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov edx, dword ptr [edi + 0480h]
pop edi
pop esi
pop ebp
mov byte ptr [edx + 085h], 1
mov al, 1
pop ebx
add esp, 094h
ret
db 090h,090h
.text ends
end
