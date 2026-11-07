.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleGunCtrl@@QAE@PAVCEntity@@PAURwV3D@@PAU3@EGH@Z:near
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern CTaskComplexMoveSeekEntity__ctor:near
extern _Z16FindPlayerWantedi:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN15CTaskSimpleDuckC2Ehts:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN26CTaskSimpleThrowProjectileC2EP7CEntity7CVector:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_626fc0:near
extern _ZN21CTaskSimpleStandStill18ms_iStandStillTimeE:byte
extern random:near
extern sub_621500:near
extern unk_858b44:byte
extern unk_858c54:byte
extern unk_858cdc:byte
extern unk_858ce8:byte
extern unk_859a94:byte
extern unk_859c38:byte
extern unk_859e30:byte
extern unk_859e34:byte
extern unk_86fc84:byte
extern unk_86fc88:byte
public sub_626fc0
public loc_62706a
public loc_627073
public loc_6270ab
public loc_627110
public loc_627136
public loc_627147
public loc_627192
public loc_6271b4
public loc_6271c3
public loc_6271c6
public loc_627214
public loc_627217
public loc_62723d
public loc_627240
public loc_627268
public loc_62726b
public loc_6272cd
public loc_6272dc
public loc_6272df
public loc_627341
public loc_627372
public loc_627389
public loc_6273d9
public loc_6273db
public loc_627459
public loc_62748b
public loc_6274b7
public loc_6274bf
public loc_6274c6
public loc_6274ff
public loc_627508
public loc_62751d
public loc_627551
public loc_627553
public loc_6275ac
public loc_6275bb
.text segment byte public use32 'CODE'
sub_626fc0:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_626fc0
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
push ebp
mov ebp, dword ptr [esp + 06Ch]
movsx eax, byte ptr [ebp + 0718h]
imul eax, eax, 01Ch
push esi
mov esi, ecx
lea eax, [eax + ebp*1 + 05A0h]
push edi
mov edi, dword ptr [eax]
mov ecx, ebp
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [esp + 078h]
add esp, 8
cmp ecx, 038Bh
jg near ptr loc_6274b7
je near ptr loc_627110
sub ecx, 0CAh
je near ptr loc_6270ab
dec ecx
je short loc_627073
sub ecx, 0D4h
jne near ptr loc_6274bf
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 5
je short loc_62706a
xor ecx, ecx
mov cx, word ptr [esi + 020h]
push -1
push ecx
push 0
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuckC2Ehts
mov edi, eax
jmp near ptr loc_6275bb
loc_62706a:
xor eax, eax
mov edi, eax
jmp near ptr loc_6275bb
loc_627073:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 2
je short loc_62706a
mov edx, dword ptr ds:[_ZN21CTaskSimpleStandStill18ms_iStandStillTimeE]
push 041000000h
push 0
push 0
push edx
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov edi, eax
jmp near ptr loc_6275bb
loc_6270ab:
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 050h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push ebp
lea ecx, [esp + 044h]
mov dword ptr [esp + 06Ch], 3
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 040h]
mov dword ptr [esp + 068h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 4
je near ptr loc_62706a
push 064h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
mov edi, eax
jmp near ptr loc_6275bb
loc_627110:
mov eax, dword ptr [esi + 058h]
test eax, eax
mov ebx, 6
je short loc_627147
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, eax
test ecx, ecx
mov dword ptr [esp + 074h], ecx
fild dword ptr [esp + 074h]
jge short loc_627136
fadd dword ptr ds:[unk_858c54]
loc_627136:
fst dword ptr [esp + 074h]
fcomp dword ptr ds:[unk_859a94]
fnstsw ax
test ah, 5
jp short loc_627192
loc_627147:
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], ebx
je near ptr loc_6273d9
mov edx, dword ptr ds:[unk_859e34]
mov ecx, dword ptr ds:[unk_859e30]
push 1
push 1
push edx
mov edx, dword ptr [esi + 0Ch]
push ecx
push 040C00000h
push 03E8h
push 0C350h
push edx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
jmp near ptr loc_6273db
loc_627192:
fld dword ptr [esp + 074h]
fcomp dword ptr ds:[unk_859c38]
fnstsw ax
test ah, 041h
jne near ptr loc_627389
mov eax, dword ptr [ebp + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6271b4
lea ecx, [ebp + 4]
loc_6271b4:
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_6271c3
lea eax, [edx + 030h]
jmp short loc_6271c6
loc_6271c3:
add eax, 4
loc_6271c6:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
fchs
test ecx, ecx
fld dword ptr [esp + 010h]
fxch st(1)
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858ce8]
je short loc_627214
add ecx, 030h
jmp short loc_627217
loc_627214:
lea ecx, [eax + 4]
loc_627217:
fld dword ptr [esp + 034h]
fadd dword ptr [ecx]
fstp dword ptr [esp + 01Ch]
fld st(0)
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62723d
add ecx, 030h
jmp short loc_627240
loc_62723d:
lea ecx, [eax + 4]
loc_627240:
fld dword ptr [ecx]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [ecx + 8]
mov dword ptr [esp + 030h], edx
mov ecx, dword ptr [eax + 014h]
fstp st(0)
test ecx, ecx
je short loc_627268
lea eax, [ecx + 030h]
jmp short loc_62726b
loc_627268:
add eax, 4
loc_62726b:
push 0
push 0
push 1
push 0
push 0
push 1
push 1
lea ecx, [esp + 038h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_6272cd
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 7
je near ptr loc_6273d9
mov edx, dword ptr ds:[unk_86fc88]
mov ecx, dword ptr ds:[unk_86fc84]
push 0
push 0
push edx
push ecx
lea edx, [esp + 02Ch]
push edx
push ebx
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
jmp near ptr loc_6273db
loc_6272cd:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_6272dc
lea eax, [ecx + 030h]
jmp short loc_6272df
loc_6272dc:
add eax, 4
loc_6272df:
push 0
push 0
push 1
push 0
push 0
push 1
push 1
lea ecx, [esp + 044h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_627341
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 8
je near ptr loc_6273d9
mov edx, dword ptr ds:[unk_86fc88]
mov ecx, dword ptr ds:[unk_86fc84]
push 0
push 0
push edx
push ecx
lea edx, [esp + 038h]
push edx
push ebx
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
jmp near ptr loc_6273db
loc_627341:
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 9
je short loc_6273d9
mov ecx, dword ptr ds:[unk_859e34]
mov edx, dword ptr ds:[unk_859e30]
push 1
push 1
push ecx
push edx
push 03F800000h
loc_627372:
mov ecx, dword ptr [esi + 0Ch]
push 03E8h
push 0C350h
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
jmp short loc_6273db
loc_627389:
fld dword ptr [esp + 074h]
push 04Ch
fsub dword ptr ds:[unk_859a94]
fmul dword ptr ds:[unk_858cdc]
fsubr dword ptr ds:[unk_858b44]
fstp dword ptr [esp + 078h]
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 070h], eax
test eax, eax
mov dword ptr [esp + 068h], 0Ah
je short loc_6273d9
mov edx, dword ptr ds:[unk_859e34]
mov ecx, dword ptr ds:[unk_859e30]
push 1
push 1
push edx
mov edx, dword ptr [esp + 080h]
push ecx
push edx
jmp short loc_627372
loc_6273d9:
xor eax, eax
loc_6273db:
mov ecx, dword ptr [esi + 0Ch]
test ecx, ecx
mov dword ptr [esp + 068h], 0FFFFFFFFh
mov edi, eax
je near ptr loc_6275bb
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_6275bb
cmp dword ptr [ebp + 0598h], ebx
jne near ptr loc_62748b
push -1
call near ptr _Z16FindPlayerWantedi
mov cl, byte ptr [eax + 018h]
add esp, 4
push 0
push 0
push 0
push 03F800000h
cmp cl, 1
push 0
mov ecx, ebp
jbe short loc_627459
push 02Bh
call near ptr _ZN4CPed3SayEtjfhhh
test ax, ax
jl near ptr loc_6275bb
mov ecx, dword ptr [esi + 0Ch]
push 0
push 0
push 0
push 03F800000h
push 0DACh
push 02Ch
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_6275bb
loc_627459:
push 0C7h
call near ptr _ZN4CPed3SayEtjfhhh
test ax, ax
jl near ptr loc_6275bb
mov ecx, dword ptr [esi + 0Ch]
push 0
push 0
push 0
push 03F800000h
push 0DACh
push 02Ch
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_6275bb
loc_62748b:
push ebp
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
je near ptr loc_6275bb
push 0
push 0
push 0
push 03F800000h
push 0
push 02Bh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_6275bb
loc_6274b7:
cmp ecx, 03FCh
je short loc_6274c6
loc_6274bf:
xor edi, edi
jmp near ptr loc_6275bb
loc_6274c6:
mov edx, dword ptr [eax + 018h]
shr edx, 8
test dl, 1
je short loc_627508
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 068h], 0
je short loc_6274ff
mov ecx, dword ptr [esi + 0Ch]
push 0
push ecx
mov ecx, eax
call near ptr _ZN26CTaskSimpleThrowProjectileC2EP7CEntity7CVector
mov edi, eax
jmp near ptr loc_6275ac
loc_6274ff:
xor eax, eax
mov edi, eax
jmp near ptr loc_6275ac
loc_627508:
push ebp
mov ecx, esi
mov byte ptr [esp + 078h], 3
call near ptr sub_621500
test al, al
jne short loc_62751d
mov byte ptr [esp + 074h], al
loc_62751d:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 070h], eax
test eax, eax
mov dword ptr [esp + 068h], 1
je short loc_627551
mov edx, dword ptr [esp + 074h]
mov ecx, dword ptr [esi + 0Ch]
push -1
push 5
push edx
push 0
push 0
push ecx
mov ecx, eax
call near ptr ??0CTaskSimpleGunCtrl@@QAE@PAVCEntity@@PAURwV3D@@PAU3@EGH@Z
jmp short loc_627553
loc_627551:
xor eax, eax
loc_627553:
mov dl, byte ptr [esi + 035h]
test dl, dl
setne dl
mov byte ptr [eax + 03Ah], dl
push 01F40h
mov byte ptr [esi + 035h], 0
mov ebx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 0FA0h
mov dword ptr [esp + 070h], 0FFFFFFFFh
mov edi, eax
call near ptr random
add eax, ebx
push ebp
mov dword ptr [esi + 010h], eax
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 0Ch
test eax, eax
je short loc_6275ac
push 0
push 0
push 0
push 03F800000h
push 0
push 0CFh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
loc_6275ac:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 014h], eax
mov dword ptr [esi + 050h], 0
loc_6275bb:
mov ecx, dword ptr [esp + 060h]
mov eax, edi
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
