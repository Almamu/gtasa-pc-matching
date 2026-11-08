.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CEventAcquaintancePedHate@@QAE@PAVCPed@@@Z:near
extern CEventBuildingCollision__ctor:near
extern CEventBuildingCollision__dtor:near
extern CEventPedCollisionWithPed__ctor:near
extern CEventPedCollisionWithPed__dtor:near
extern CEventPedCollisionWithPlayer__ctor:near
extern CEventPlayerCollisionWithPed__ctor:near
extern CEventVehicleCollision__ctor:near
extern CEventVehicleCollision__dtor:near
extern CPedDamageResponseCalculator__dtor:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale:near
extern CVector__Sub:near
extern CheckTaskGoToPOINT:near
extern _CEvent_85ACA8__constructor:near
extern _CEvent_85ACA8__destructor:near
extern _Pi:byte
extern _Z19GetEventGlobalGroupv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN15CPedClothesDesc21GetIsWearingBalaclavaEv:near
extern _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector:near
extern _ZN16CEventSoundQuietD2Ev:near
extern _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical:near
extern _ZN21CEventAcquaintancePedD2Ev:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN4CPed14KillPedWithCarEP8CVehiclefb:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CPedType10GetPedFlagEi:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK13CAcquaintance16GetAcquaintancesEi:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZTV25CEventAcquaintancePedHate:byte
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern __vt__CEventPedCollisionWithPlayer:byte
extern __vt__CEventPlayerCollisionWithPed:byte
extern _eh_handler_604500:near
extern _max_0:near
extern _scaleVector:near
extern dotProduct:near
extern dummy_4633E0:near
extern fMinusOne:byte
extern fZero:byte
extern g_blendDist_:byte
extern sub_421050:near
extern sub_4da030:near
extern sub_601d70:near
extern unk_858a10:byte
extern unk_858b1c:byte
extern unk_858ca4:byte
extern unk_858fc4:byte
extern unk_86c920:byte
extern unk_86c924:byte
extern unk_86cd7c:byte
extern unk_8d239c:byte
extern unk_8d23a0:byte
extern unk_8d23a4:byte
extern unk_8d23a8:byte
extern unk_8d23ac:byte
extern unk_8d23b0:byte
extern unk_c0b1b0:byte
extern unk_c0b1b4:byte
public _ZN22CCollisionEventScanner22ScanForCollisionEventsER4CPedP11CEventGroup
public loc_604574
public loc_604579
public loc_60459d
public loc_6045ce
public loc_6045d8
public loc_604624
public loc_604698
public loc_60469a
public loc_6046c2
public loc_604777
public loc_604780
public loc_604783
public loc_6047f5
public loc_604801
public loc_604804
public loc_604886
public loc_6048dd
public loc_6048df
public loc_604900
public loc_604925
public loc_6049ce
public loc_6049d6
public loc_6049fb
public loc_604a17
public loc_604abd
public loc_604aca
public loc_604b56
public loc_604bee
public loc_604ce3
public loc_604cf0
public loc_604d27
public loc_604d2e
public loc_604e0d
public loc_604edc
public loc_604f03
public loc_604f70
public loc_604fd7
public loc_604fd9
public loc_604ff6
public loc_605036
public loc_6050a4
public loc_605102
public loc_60515e
public def_604596
public loc_60518b
public loc_6051f0
public loc_60523c
public loc_605242
public loc_605259
public loc_6052c2
public loc_6052c4
public jpt_604596
.text segment byte public use32 'CODE'
_ZN22CCollisionEventScanner22ScanForCollisionEventsER4CPedP11CEventGroup:
push -1
push offset _eh_handler_604500
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0114h
push esi
mov esi, dword ptr [esp + 0128h]
mov eax, dword ptr [esi + 0DCh]
test eax, eax
mov dword ptr [esp + 020h], ecx
db 0Fh,084h,08Fh,0Dh,00h,00h ; je 0x6052c4
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
db 0Fh,08Bh,078h,0Dh,00h,00h ; jnp 0x6052c4
mov eax, dword ptr [esi + 047Ch]
push ebp
push edi
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov edi, eax
test edi, edi
je short loc_604574
push edi
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_604574
mov ebp, dword ptr [edi + 8]
jmp short loc_604579
loc_604574:
mov ebp, 1
loc_604579:
mov edi, dword ptr [esi + 0DCh]
xor eax, eax
mov al, byte ptr [edi + 036h]
mov dword ptr [esp + 010h], ebp
and eax, 7
dec eax
cmp eax, 3
db 0Fh,087h,0CAh,0Bh,00h,00h ; ja 0x60515f
push ebx
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6052e4]
dd offset jpt_604596
loc_60459d:
mov eax, dword ptr [esp + 02Ch]
cmp byte ptr [eax], 0
jne near ptr loc_60515e
lea ebx, [edi + 044h]
mov ecx, ebx
call near ptr CVector__MagnitudeSqr
fstp dword ptr [esp + 010h]
mov eax, dword ptr [edi + 04C4h]
test eax, eax
je short loc_6045ce
mov ecx, dword ptr ds:[unk_86c924]
mov dword ptr [esp + 014h], ecx
jmp short loc_6045d8
loc_6045ce:
mov edx, dword ptr ds:[unk_86c920]
mov dword ptr [esp + 014h], edx
loc_6045d8:
cmp dword ptr [edi + 0594h], 6
jne short loc_604624
test byte ptr [edi + 040h], 4
je short loc_604624
mov eax, dword ptr [esi + 01Ch]
shr eax, 4
test al, 1
je short loc_604624
test byte ptr [esi + 046Ch], 1
je short loc_604624
mov eax, dword ptr [esi + 0568h]
test eax, eax
jne short loc_604624
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858fc4]
fnstsw ax
test ah, 041h
jne short loc_604624
push 0
push 041700000h
push edi
mov ecx, esi
call near ptr _ZN4CPed14KillPedWithCarEP8CVehiclefb
loc_604624:
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne near ptr loc_604a17
test byte ptr [esi + 046Ch], 1
mov ecx, dword ptr [esi + 0D8h]
mov dword ptr [esp + 014h], ecx
je short loc_60469a
fld dword ptr [esi + 0E0h]
fld dword ptr [esi + 0E4h]
fmul dword ptr [esi + 0554h]
fxch st(1)
fmul dword ptr [esi + 0550h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_604698
fmul dword ptr [esi + 08Ch]
fadd dword ptr [esp + 014h]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne near ptr loc_604777
mov dword ptr [esp + 014h], 0
loc_604698:
fstp st(0)
loc_60469a:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_604925
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 041h
jne short loc_6046c2
mov dword ptr [esp + 014h], 041A00000h
loc_6046c2:
mov ecx, edi
call near ptr _ZNK10CPlaceable10GetHeadingEv
fstp dword ptr [esp + 018h]
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 040h], ecx
mov ecx, edi
mov dword ptr [esp + 044h], edx
call near ptr _ZN7CEntity11GetColModelEv
add eax, 0Ch
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 034h], edx
fld dword ptr [esp + 040h]
mov dword ptr [esp + 030h], ecx
fadd dword ptr [esp + 034h]
push 040000000h
fld dword ptr [esp + 040h]
lea ecx, [esp + 054h]
fadd dword ptr [esp + 034h]
push ecx
lea edx, [esp + 024h]
push edx
fstp dword ptr [esp + 05Ch]
fstp dword ptr [esp + 060h]
fstp dword ptr [esp + 064h]
call near ptr _scaleVector
mov eax, dword ptr [edi + 014h]
lea ecx, [esp + 028h]
push ecx
push eax
lea edx, [esp + 0E8h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 034h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [esi + 014h]
add esp, 018h
test eax, eax
je short loc_604780
add eax, 030h
jmp short loc_604783
loc_604777:
fstp dword ptr [esp + 014h]
jmp near ptr loc_60469a
loc_604780:
lea eax, [esi + 4]
loc_604783:
push eax
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 0E8h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov dword ptr [esp + 028h], ecx
fld dword ptr [esp + 028h]
mov edx, dword ptr [eax + 4]
fchs
mov dword ptr [esp + 02Ch], edx
fld dword ptr [esp + 02Ch]
fpatan
mov eax, dword ptr [eax + 8]
add esp, 8
mov dword ptr [esp + 028h], eax
fld dword ptr [esp + 01Ch]
fsub st(0), st(1)
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 038h]
add esp, 4
test eax, eax
fsub dword ptr [esp + 040h]
fld dword ptr [esp + 030h]
lea ecx, [eax + 030h]
fsub dword ptr [esp + 03Ch]
fxch st(1)
fpatan
fstp dword ptr [esp + 028h]
jne short loc_6047f5
lea ecx, [edi + 4]
loc_6047f5:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_604801
add eax, 030h
jmp short loc_604804
loc_604801:
lea eax, [esi + 4]
loc_604804:
push ecx
push eax
lea ecx, [esp + 0D0h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 0C8h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
fabs
fcom dword ptr [esp + 028h]
fnstsw ax
test ah, 5
jnp near ptr loc_6048dd
fld dword ptr ds:[_Pi]
fsub dword ptr [esp + 028h]
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_6048df
fld dword ptr [esp + 018h]
push ebx
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_604886
mov eax, dword ptr [edi + 014h]
push eax
lea edx, [esp + 0F4h]
push 0BF800000h
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
call near ptr dotProduct
add esp, 8
jmp short loc_604900
loc_604886:
mov ebp, dword ptr [edi + 014h]
push ebp
call near ptr dotProduct
fst dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
add esp, 8
fcomp dword ptr ds:[unk_86cd7c]
fnstsw ax
test ah, 041h
jne short loc_604900
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp short loc_604900
mov eax, dword ptr [esi + 014h]
fstp st(0)
add eax, 010h
push eax
push ebp
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 020h]
add esp, 8
fnstsw ax
test ah, 5
jp short loc_604900
mov dword ptr [esp + 028h], ebx
jmp short loc_604900
loc_6048dd:
fstp st(0)
loc_6048df:
fld dword ptr [esp + 0CCh]
fmul dword ptr [ebx + 4]
fld dword ptr [esp + 0D0h]
fmul dword ptr [ebx + 8]
faddp st(1), st(0)
fld dword ptr [esp + 0C8h]
fmul dword ptr [ebx]
faddp st(1), st(0)
loc_604900:
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_60515e
mov eax, dword ptr [esp + 014h]
push 0
push eax
push edi
mov ecx, esi
call near ptr _ZN4CPed14KillPedWithCarEP8CVehiclefb
jmp near ptr loc_60515e
loc_604925:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
je near ptr loc_6049fb
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
jne near ptr loc_6049fb
push edi
push esi
call near ptr _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical
mov edx, dword ptr [esi + 0D8h]
add esp, 8
push 0
push 3
mov ebp, eax
push 031h
mov eax, edx
push eax
push edi
lea ecx, [esp + 064h]
mov dword ptr [esp + 02Ch], edx
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov ecx, dword ptr [esi + 046Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr ecx, 8
and ecx, 0FFFFFF01h
push ecx
push 0
push ebp
push 3
push 031h
push edx
push edi
lea ecx, [esp + 0A0h]
mov dword ptr [esp + 0148h], 0
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 088h]
mov byte ptr [esp + 0130h], 1
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_6049ce
push 1
lea eax, [esp + 0C0h]
push eax
push esi
lea ecx, [esp + 05Ch]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
loc_6049ce:
mov byte ptr [esp + 012Ch], 0
loc_6049d6:
lea ecx, [esp + 084h]
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 050h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr CPedDamageResponseCalculator__dtor
jmp near ptr loc_60515e
loc_6049fb:
mov ecx, dword ptr [esi + 0D8h]
push 0
mov edx, ecx
push edx
mov dword ptr [esp + 020h], ecx
push edi
mov ecx, esi
call near ptr _ZN4CPed14KillPedWithCarEP8CVehiclefb
jmp near ptr loc_60515e
loc_604a17:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
je near ptr loc_604aca
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jne near ptr loc_604aca
push edi
push esi
call near ptr _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK9CPhysical
mov ecx, dword ptr [esi + 0D8h]
add esp, 8
push 0
push 3
push 031h
mov edx, ecx
push edx
mov dword ptr [esp + 028h], ecx
push edi
lea ecx, [esp + 064h]
mov ebp, eax
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov eax, dword ptr [esi + 046Ch]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr eax, 8
and eax, 0FFFFFF01h
push eax
push 0
push ebp
push 3
push 031h
push ecx
push edi
lea ecx, [esp + 0A0h]
mov dword ptr [esp + 0148h], 3
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 088h]
mov byte ptr [esp + 0130h], 4
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_604abd
push 1
lea edx, [esp + 0C0h]
push edx
push esi
lea ecx, [esp + 05Ch]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
loc_604abd:
mov byte ptr [esp + 012Ch], 3
jmp near ptr loc_6049d6
loc_604aca:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_60515e
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr sub_601d70
mov edx, dword ptr [esi + 0DCh]
push eax
lea eax, [esi + 0ECh]
push eax
mov eax, dword ptr [esi + 0D8h]
lea ecx, [esi + 0E0h]
push ecx
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
push edx
push eax
push ecx
lea ecx, [esp + 0A0h]
call near ptr CEventVehicleCollision__ctor
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 088h]
push edx
mov dword ptr [esp + 0134h], 2
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 084h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr CEventVehicleCollision__dtor
jmp near ptr loc_60515e
loc_604b56:
mov ecx, dword ptr [edi + 047Ch]
call near ptr sub_601d70
mov ecx, esi
mov dword ptr [esp + 010h], eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_604bee
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esi + 0DCh]
push eax
mov eax, dword ptr [esi + 0D8h]
push ecx
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
lea ebp, [esi + 0ECh]
push ebp
lea ebx, [esi + 0E0h]
push ebx
push edx
push eax
push ecx
lea ecx, [esp + 06Ch]
call near ptr CEventPlayerCollisionWithPed__ctor
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 054h]
push edx
mov dword ptr [esp + 0134h], 5
call near ptr _ZN11CEventGroup3AddER6CEventb
push 0
push 0
push 0
push 03F800000h
push 0
push 01Ch
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
mov dword ptr [esp + 050h], offset __vt__CEventPlayerCollisionWithPed
lea ecx, [esp + 050h]
jmp near ptr loc_604d2e
loc_604bee:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esi + 0DCh]
test al, al
mov eax, dword ptr [esp + 010h]
push eax
mov eax, dword ptr [esi + 0D8h]
push ecx
lea ebp, [esi + 0ECh]
push ebp
lea ebx, [esi + 0E0h]
push ebx
push edx
push eax
je near ptr loc_604cf0
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
push ecx
lea ecx, [esp + 0A0h]
call near ptr CEventPedCollisionWithPlayer__ctor
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 088h]
push edx
mov dword ptr [esp + 0134h], 6
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [esi + 047Ch]
push 1
call near ptr sub_421050
push 0
push 0
push 0
push 03F800000h
push 0
push 01Ch
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
push 4
lea ecx, [esi + 04E0h]
call near ptr _ZNK13CAcquaintance16GetAcquaintancesEi
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [edi + 0598h]
push eax
call near ptr _ZN8CPedType10GetPedFlagEi
mov ecx, dword ptr [esp + 01Ch]
add esp, 4
db 085h,0C1h ; test ecx, eax
je short loc_604ce3
push edi
lea ecx, [esp + 054h]
call near ptr ??0CEventAcquaintancePedHate@@QAE@PAVCPed@@@Z
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 054h]
push edx
mov byte ptr [esp + 0134h], 7
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 050h]
mov byte ptr [esp + 012Ch], 6
mov dword ptr [esp + 050h], offset _ZTV25CEventAcquaintancePedHate
call near ptr _ZN21CEventAcquaintancePedD2Ev
loc_604ce3:
mov dword ptr [esp + 084h], offset __vt__CEventPedCollisionWithPlayer
jmp short loc_604d27
loc_604cf0:
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
push ecx
lea ecx, [esp + 0A0h]
call near ptr CEventPedCollisionWithPed__ctor
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 088h]
push edx
mov dword ptr [esp + 0134h], 8
call near ptr _ZN11CEventGroup3AddER6CEventb
loc_604d27:
lea ecx, [esp + 084h]
loc_604d2e:
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr CEventPedCollisionWithPed__dtor
mov eax, dword ptr [edi + 0DCh]
test eax, eax
jne near ptr loc_60515e
mov eax, dword ptr [ebx]
mov ecx, dword ptr [ebx + 4]
mov edx, dword ptr [ebx + 8]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
mov ecx, edi
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 024h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_604e0d
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
push eax
mov eax, dword ptr [esi + 0D8h]
push ecx
push ebp
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
lea edx, [esp + 028h]
push edx
push esi
push eax
push ecx
lea ecx, [esp + 0A0h]
call near ptr CEventPlayerCollisionWithPed__ctor
mov edi, dword ptr [edi + 047Ch]
push 0
lea edx, [esp + 088h]
push edx
lea ecx, [edi + 068h]
mov dword ptr [esp + 0134h], 9
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 084h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
mov dword ptr [esp + 084h], offset __vt__CEventPlayerCollisionWithPed
call near ptr CEventPedCollisionWithPed__dtor
jmp near ptr loc_60515e
loc_604e0d:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_604f03
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
push eax
mov eax, dword ptr [esi + 0D8h]
push ecx
push ebp
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
lea edx, [esp + 028h]
push edx
push esi
push eax
push ecx
lea ecx, [esp + 0A0h]
call near ptr CEventPedCollisionWithPlayer__ctor
mov eax, dword ptr [edi + 047Ch]
push 0
lea edx, [esp + 088h]
mov ebx, 0Ah
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0134h], ebx
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [edi + 047Ch]
push 1
call near ptr sub_421050
push 4
lea ecx, [edi + 04E0h]
call near ptr _ZNK13CAcquaintance16GetAcquaintancesEi
mov ebp, eax
mov eax, dword ptr [esi + 0598h]
push eax
call near ptr _ZN8CPedType10GetPedFlagEi
add esp, 4
db 085h,0C5h ; test ebp, eax
je short loc_604edc
push esi
lea ecx, [esp + 054h]
call near ptr ??0CEventAcquaintancePedHate@@QAE@PAVCPed@@@Z
mov edi, dword ptr [edi + 047Ch]
push 0
lea eax, [esp + 054h]
push eax
lea ecx, [edi + 068h]
mov byte ptr [esp + 0134h], 0Bh
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 050h]
mov byte ptr [esp + 012Ch], bl
mov dword ptr [esp + 050h], offset _ZTV25CEventAcquaintancePedHate
call near ptr _ZN21CEventAcquaintancePedD2Ev
loc_604edc:
lea ecx, [esp + 084h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
mov dword ptr [esp + 084h], offset __vt__CEventPedCollisionWithPlayer
call near ptr CEventPedCollisionWithPed__dtor
jmp near ptr loc_60515e
loc_604f03:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
push ecx
mov ecx, dword ptr [esi + 0D8h]
push edx
push ebp
xor edx, edx
mov dx, word ptr [esi + 0F8h]
lea eax, [esp + 028h]
push eax
push esi
push ecx
lea ecx, [esp + 09Ch]
push edx
call near ptr CEventPedCollisionWithPed__ctor
mov edi, dword ptr [edi + 047Ch]
push 0
lea eax, [esp + 088h]
push eax
lea ecx, [edi + 068h]
mov dword ptr [esp + 0134h], 0Ch
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 084h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr CEventPedCollisionWithPed__dtor
jmp near ptr loc_60515e
loc_604f70:
mov bl, byte ptr [esi + 046Ch]
and bl, 1
mov ecx, dword ptr [esi + 0D8h]
mov dword ptr [esp + 010h], ecx
je short loc_604fd9
mov ecx, edi
call near ptr dummy_4633E0
test al, al
jne short loc_604fd9
fld dword ptr [esi + 0E0h]
fld dword ptr [esi + 0E4h]
fmul dword ptr [esi + 0554h]
fxch st(1)
fmul dword ptr [esi + 0550h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_604fd7
fmul dword ptr [esi + 08Ch]
push ecx
fadd dword ptr [esp + 014h]
fstp dword ptr [esp]
push 0
call near ptr _max_0
fstp dword ptr [esp + 018h]
add esp, 8
jmp short loc_604fd9
loc_604fd7:
fstp st(0)
loc_604fd9:
mov eax, dword ptr [esi + 0480h]
test eax, eax
mov edx, dword ptr ds:[unk_8d23b0]
mov dword ptr [esp + 014h], edx
je short loc_604ff6
mov eax, dword ptr ds:[unk_8d23ac]
mov dword ptr [esp + 014h], eax
loc_604ff6:
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne near ptr loc_6050a4
mov ecx, edi
call near ptr dummy_4633E0
test al, al
jne near ptr loc_6050a4
test bl, bl
je near ptr loc_6050a4
cmp edi, dword ptr [esi + 0584h]
je short loc_6050a4
mov eax, dword ptr [edi + 0FCh]
test eax, eax
je short loc_605036
cmp edi, eax
je short loc_6050a4
loc_605036:
fld dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0E0h]
fdiv dword ptr [esp + 014h]
mov dword ptr [esp + 048h], ecx
lea edx, [esp + 048h]
push edx
mov ecx, esi
fmul dword ptr ds:[unk_8d23a8]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 0E4h]
fchs
fld dword ptr [esp + 04Ch]
fchs
fstp dword ptr [esp + 04Ch]
fstp dword ptr [esp + 050h]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
fld dword ptr [esp + 010h]
push eax
push 3
call near ptr __ftol2
push eax
mov eax, dword ptr [esi + 0DCh]
push 036h
push eax
push esi
call near ptr _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi
mov ecx, dword ptr [esi + 0DCh]
add esp, 018h
mov dword ptr [esi + 0128h], ecx
jmp near ptr loc_60515e
loc_6050a4:
mov ecx, dword ptr [esi + 0D8h]
push ebp
lea edx, [esi + 0ECh]
push edx
xor edx, edx
mov dx, word ptr [esi + 0F8h]
lea eax, [esi + 0E0h]
push eax
push edi
push ecx
lea ecx, [esp + 064h]
push edx
call near ptr _CEvent_85ACA8__constructor
mov ecx, dword ptr [esp + 0138h]
push 0
lea eax, [esp + 054h]
push eax
mov dword ptr [esp + 0134h], 0Dh
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 050h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr _CEvent_85ACA8__destructor
jmp short loc_60515e
loc_605102:
mov eax, dword ptr [esi + 0D8h]
push ebp
lea ecx, [esi + 0ECh]
push ecx
xor ecx, ecx
mov cx, word ptr [esi + 0F8h]
lea edx, [esi + 0E0h]
push edx
push edi
push eax
push ecx
lea ecx, [esp + 068h]
call near ptr CEventBuildingCollision__ctor
mov ecx, dword ptr [esp + 0138h]
push 0
lea edx, [esp + 054h]
push edx
mov dword ptr [esp + 0134h], 0Eh
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 050h]
mov dword ptr [esp + 012Ch], 0FFFFFFFFh
call near ptr CEventBuildingCollision__dtor
loc_60515e:
pop ebx
def_604596:
mov ecx, dword ptr [esi + 0480h]
test ecx, ecx
je near ptr loc_6052c2
mov eax, dword ptr [esi + 0DCh]
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 1
je short loc_60518b
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 4
jne near ptr loc_6052c2
loc_60518b:
mov ecx, dword ptr [ecx + 4]
call near ptr _ZN15CPedClothesDesc21GetIsWearingBalaclavaEv
test al, al
je near ptr loc_6052c2
mov edi, dword ptr [esi + 0DCh]
mov ecx, edi
call near ptr sub_4da030
test al, al
je short loc_6051f0
test byte ptr [edi + 040h], 020h
je short loc_6051f0
fld dword ptr [edi + 058h]
fabs
fcomp dword ptr ds:[unk_8d23a4]
fnstsw ax
test ah, 041h
jne near ptr loc_6052c2
mov ecx, dword ptr ds:[unk_c0b1b4]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 07D0h
cmp eax, ecx
jbe near ptr loc_6052c2
mov dword ptr [esp + 0Ch], 042200000h
mov dword ptr ds:[unk_c0b1b4], eax
jmp short loc_605259
loc_6051f0:
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[unk_8d23a0]
fnstsw ax
test ah, 041h
jne near ptr loc_6052c2
mov edx, dword ptr ds:[unk_c0b1b0]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 03E8h
cmp ecx, edx
jbe near ptr loc_6052c2
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[unk_8d239c]
fnstsw ax
test ah, 041h
jne short loc_60523c
fld dword ptr ds:[unk_858a10]
jmp short loc_605242
loc_60523c:
fld dword ptr ds:[unk_858ca4]
loc_605242:
fst dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_c0b1b0], ecx
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6052c2
loc_605259:
mov ecx, dword ptr [esp + 0Ch]
lea eax, [esp + 04Ch]
push eax
push -1
push ecx
push esi
lea ecx, [esp + 0104h]
mov dword ptr [esp + 05Ch], 0
mov dword ptr [esp + 060h], 0
mov dword ptr [esp + 064h], 0
call near ptr _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector
lea edx, [esp + 0F4h]
push 0
push edx
mov dword ptr [esp + 0130h], 0Fh
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 0F4h]
mov dword ptr [esp + 0128h], 0FFFFFFFFh
call near ptr _ZN16CEventSoundQuietD2Ev
loc_6052c2:
pop edi
pop ebp
loc_6052c4:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 0118h]
mov byte ptr [eax], 0
pop esi
mov dword ptr fs:[0], ecx
add esp, 0120h
ret 8
nop
jpt_604596:
dd offset loc_605102
dd offset loc_60459d
dd offset loc_604b56
dd offset loc_604f70
nop
nop
nop
nop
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
