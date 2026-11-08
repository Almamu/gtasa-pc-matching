.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexEvasiveDiveAndGetUp@@QAE@PAVCEntity@@HPAURwV3D@@_N@Z:near
extern ??0CTaskSimpleHandsUp@@QAE@H@Z:near
extern _ZN10CPlaceable10SetHeadingEf:near
extern CTaskComplexEvasiveStep__ctor:near
extern CTaskComplexFleeEntity__ctor:near
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern CTaskSimpleShakeFist__ctor:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlayerPed14AnnoyPlayerPedEb:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN5CTasknwEj:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_4c0bd0:near
extern aCompvehiclepot:byte
extern aCompvhclpotcol:byte
extern dummy_404350:near
extern dummy_5F3650:near
extern fOne:byte
extern fZero:byte
extern g_ikChainMan:byte
extern random:near
extern randomf:near
extern sub_5f3660:near
extern sub_5f3730:near
extern unk_858b3c:byte
extern unk_858b40:byte
extern unk_858b8c:byte
extern unk_858cb0:byte
extern unk_85bab4:byte
extern unk_86c8c8:byte
extern unk_86c8cc:byte
extern unk_86c8d0:byte
extern unk_86f664:byte
extern unk_86f668:byte
extern unk_86fc7c:byte
extern unk_86fc80:byte
extern unk_c18ce4:byte
extern vector_constructor_403D60:near
public _ZN13CEventHandler40ComputeVehiclePotentialCollisionResponseEP6CEventP5CTaskS3_
public loc_4c0c32
public loc_4c0c35
public loc_4c0c41
public loc_4c0c44
public loc_4c0c78
public loc_4c0c7a
public loc_4c0cb1
public loc_4c0cb4
public loc_4c0cd4
public loc_4c0cd7
public loc_4c0dbd
public loc_4c0ddf
public loc_4c0de2
public loc_4c0ef5
public loc_4c0f21
public loc_4c0f2b
public loc_4c0faf
public loc_4c0ffa
public loc_4c1007
public loc_4c101b
public loc_4c1070
public loc_4c10a4
public loc_4c10ac
public loc_4c10b6
public loc_4c10d4
public loc_4c10f2
public loc_4c10ff
public loc_4c110f
public loc_4c1188
public loc_4c118d
public loc_4c11c7
public loc_4c11ea
public loc_4c120e
public loc_4c122b
public loc_4c1265
public loc_4c128e
public loc_4c12ae
public loc_4c132a
public loc_4c135b
public loc_4c135d
public loc_4c137a
public loc_4c1387
public loc_4c1397
public loc_4c13f5
public loc_4c13fa
public loc_4c13fc
public loc_4c1446
public loc_4c145c
public loc_4c1476
public loc_4c1483
public loc_4c1493
public loc_4c14f1
public loc_4c14f6
public loc_4c14f8
public loc_4c1534
public loc_4c1569
public loc_4c156b
public loc_4c156d
public loc_4c156f
.text segment byte public use32 'CODE'
_ZN13CEventHandler40ComputeVehiclePotentialCollisionResponseEP6CEventP5CTaskS3_:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4c0bd0
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 0B8h
push esi
push edi
mov edi, dword ptr [eax + 014h]
test edi, edi
mov esi, ecx
je near ptr loc_4c156f
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
jne near ptr loc_4c156f
movsx ecx, word ptr [edi + 022h]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
mov edx, dword ptr [ecx + 0Ch]
mov dword ptr [esp + 0Ch], edx
mov edx, dword ptr [eax + 014h]
mov ecx, edx
test ecx, ecx
je short loc_4c0c32
add ecx, 030h
jmp short loc_4c0c35
loc_4c0c32:
lea ecx, [eax + 4]
loc_4c0c35:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4c0c41
add eax, 030h
jmp short loc_4c0c44
loc_4c0c41:
lea eax, [edi + 4]
loc_4c0c44:
fld dword ptr [eax + 8]
push ebx
fsub dword ptr [ecx + 8]
push ebp
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fxch st(1)
fmul dword ptr [edx + 014h]
fxch st(2)
fmul dword ptr [edx + 018h]
faddp st(2), st(0)
fmul dword ptr [edx + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4c0c78
mov bl, 1
jmp short loc_4c0c7a
loc_4c0c78:
xor bl, bl
loc_4c0c7a:
push offset dummy_404350
push 4
push 0Ch
lea eax, [esp + 064h]
push eax
call near ptr vector_constructor_403D60
push offset dummy_404350
push 4
push 0Ch
lea ecx, [esp + 0A4h]
push ecx
call near ptr vector_constructor_403D60
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4c0cb1
lea eax, [ecx + 030h]
jmp short loc_4c0cb4
loc_4c0cb1:
add eax, 4
loc_4c0cb4:
mov eax, dword ptr [eax + 8]
lea edx, [esp + 058h]
push edx
push edi
push eax
call near ptr dummy_5F3650
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
add esp, 0Ch
test ecx, ecx
je short loc_4c0cd4
lea eax, [ecx + 030h]
jmp short loc_4c0cd7
loc_4c0cd4:
add eax, 4
loc_4c0cd7:
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 088h]
push ecx
lea edx, [esp + 09Ch]
push edx
push edi
push eax
call near ptr sub_5f3660
mov edx, dword ptr [esi]
lea ecx, [esp + 05Ch]
push ecx
push edi
push edx
call near ptr sub_5f3730
fld dword ptr [esp + 098h]
fadd dword ptr [esp + 074h]
mov edx, dword ptr [edi + 014h]
fld dword ptr [esp + 09Ch]
add esp, 01Ch
fadd dword ptr [esp + 05Ch]
fld dword ptr [esp + 084h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 070h]
fadd dword ptr [esp + 064h]
fld dword ptr [esp + 074h]
fadd dword ptr [esp + 068h]
fld dword ptr [esp + 078h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 038h]
fld dword ptr [edx + 018h]
fmul dword ptr [edi + 04Ch]
fld dword ptr [edx + 014h]
fmul dword ptr [edi + 048h]
faddp st(1), st(0)
fld dword ptr [edx + 010h]
fmul dword ptr [edi + 044h]
faddp st(1), st(0)
fst dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
lea eax, [esp + 024h]
je short loc_4c0dbd
lea eax, [esp + 030h]
loc_4c0dbd:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 044h], ecx
mov ecx, dword ptr [esi]
mov dword ptr [esp + 048h], eax
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_4c0ddf
add eax, 030h
jmp short loc_4c0de2
loc_4c0ddf:
lea eax, [ecx + 4]
loc_4c0de2:
fld dword ptr [eax]
fsub dword ptr [esp + 040h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 044h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 048h]
fld st(0)
fmul dword ptr [edx + 018h]
fld st(2)
fmul dword ptr [edx + 014h]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [edx + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
fmul dword ptr [edx + 8]
fxch st(1)
fmul dword ptr [edx + 4]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [edx]
faddp st(1), st(0)
fstp dword ptr [esp + 03Ch]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_4c0f2b
fld dword ptr [esp + 010h]
mov ebp, dword ptr [esi]
fabs
fcom dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp near ptr loc_4c156b
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b40]
fabs
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne near ptr loc_4c156d
mov eax, dword ptr [ebp + 0480h]
fld dword ptr [eax + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_4c156d
push ebp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne near ptr loc_4c156d
push 0
mov ecx, ebp
call near ptr _ZN10CPlayerPed14AnnoyPlayerPedEb
mov ecx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push -1
push 05DCh
push edi
push ecx
push offset aCompvhclpotcol
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
mov eax, dword ptr [esi]
movsx edx, byte ptr [eax + 0718h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + eax*1 + 05A0h]
test eax, eax
je short loc_4c0ef5
cmp eax, 5
je short loc_4c0ef5
cmp eax, 016h
je short loc_4c0ef5
cmp eax, 017h
je short loc_4c0ef5
cmp eax, 01Ch
jne near ptr loc_4c156d
loc_4c0ef5:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 0
je short loc_4c0f21
mov ecx, eax
call near ptr CTaskSimpleShakeFist__ctor
mov dword ptr [esi + 030h], eax
jmp near ptr loc_4c156d
loc_4c0f21:
xor eax, eax
mov dword ptr [esi + 030h], eax
jmp near ptr loc_4c156d
loc_4c0f2b:
fld dword ptr ds:[unk_86c8c8]
fmul dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b40]
fabs
fld dword ptr [esp + 010h]
fabs
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_4c1265
push 03F800000h
push 0
call near ptr randomf
fld dword ptr [esp + 020h]
fabs
add esp, 8
fcom dword ptr ds:[unk_86c8d0]
mov dword ptr [esp + 020h], 03D4CCCCDh
mov dword ptr [esp + 01Ch], 03DCCCCCDh
mov dword ptr [esp + 010h], 03E4CCCCDh
fnstsw ax
test ah, 041h
jne near ptr loc_4c1070
fstp st(0)
fld dword ptr ds:[unk_85bab4]
fld dword ptr ds:[unk_85bab4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_4c1569
loc_4c0faf:
test bl, bl
je near ptr loc_4c11c7
fld dword ptr [esp + 03Ch]
fabs
fld dword ptr [esp + 014h]
fsub st(0), st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_4c10d4
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_4c10b6
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea ebp, [ecx + 030h]
jne short loc_4c0ffa
lea ebp, [eax + 4]
loc_4c0ffa:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4c1007
lea edx, [eax + 4]
loc_4c1007:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne near ptr loc_4c10a4
lea ecx, [edi + 4]
lea eax, [edi + 4]
loc_4c101b:
mov edi, dword ptr [ebp + 4]
mov edx, dword ptr [edx]
mov ecx, dword ptr [ecx + 4]
push edi
push edx
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
mov ecx, dword ptr [esi]
push 010h
fstp dword ptr [ecx + 055Ch]
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 1
je short loc_4c10ac
mov ecx, eax
call near ptr CTaskSimpleShakeFist__ctor
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c1070:
fcomp dword ptr ds:[unk_86c8cc]
fnstsw ax
test ah, 041h
jne near ptr loc_4c156b
fld dword ptr ds:[unk_858cb0]
mov dword ptr [esp + 020h], 03CA3D70Ah
mov dword ptr [esp + 01Ch], 03D4CCCCDh
mov dword ptr [esp + 010h], 03DCCCCCDh
jmp near ptr loc_4c0faf
loc_4c10a4:
add eax, 030h
jmp near ptr loc_4c101b
loc_4c10ac:
xor eax, eax
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c10b6:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0D0h], 2
jmp near ptr loc_4c120e
loc_4c10d4:
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp near ptr loc_4c118d
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea ebp, [ecx + 030h]
jne short loc_4c10f2
lea ebp, [eax + 4]
loc_4c10f2:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4c10ff
lea edx, [eax + 4]
loc_4c10ff:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4c1188
lea ecx, [edi + 4]
lea eax, [edi + 4]
loc_4c110f:
mov edi, dword ptr [ebp + 4]
mov edx, dword ptr [edx]
mov ecx, dword ptr [ecx + 4]
push edi
push edx
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fst dword ptr [esp + 024h]
mov ecx, dword ptr [esi]
mov eax, dword ptr [esp + 024h]
fst dword ptr [ecx + 055Ch]
mov edx, dword ptr [esi]
add esp, 014h
fstp dword ptr [edx + 0558h]
mov ecx, dword ptr [esi]
push eax
call near ptr _ZN10CPlaceable10SetHeadingEf
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 3
je near ptr loc_4c10ac
push 0BB8h
mov ecx, eax
call near ptr ??0CTaskSimpleHandsUp@@QAE@H@Z
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c1188:
add eax, 030h
jmp short loc_4c110f
loc_4c118d:
push 024h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 4
je near ptr loc_4c10ac
push 1
lea ecx, [esp + 050h]
push ecx
push 0
push edi
mov ecx, eax
call near ptr ??0CTaskComplexEvasiveDiveAndGetUp@@QAE@PAVCEntity@@HPAURwV3D@@_N@Z
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c11c7:
fstp st(0)
fcom dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne short loc_4c11ea
mov eax, dword ptr [edi + 0514h]
test eax, eax
ja short loc_4c11ea
mov dword ptr [esi + 024h], 0
jmp near ptr loc_4c156b
loc_4c11ea:
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_4c122b
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0D0h], 5
loc_4c120e:
test eax, eax
je near ptr loc_4c10ac
lea edx, [esp + 04Ch]
push edx
push edi
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c122b:
push 024h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 6
je near ptr loc_4c10ac
push 1
lea ecx, [esp + 050h]
push ecx
push 0
push edi
mov ecx, eax
call near ptr ??0CTaskComplexEvasiveDiveAndGetUp@@QAE@PAVCEntity@@HPAURwV3D@@_N@Z
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c1265:
test byte ptr [edi + 036h], 0F8h
jne near ptr loc_4c156d
mov eax, dword ptr [esi]
cmp byte ptr [eax + 0484h], 1
jne near ptr loc_4c156d
mov eax, dword ptr [eax + 047Ch]
mov ecx, dword ptr [eax + 040h]
test ecx, ecx
jne short loc_4c128e
mov ecx, dword ptr [eax + 03Ch]
loc_4c128e:
mov eax, dword ptr [edi + 0514h]
test eax, eax
jbe near ptr loc_4c156d
test ecx, ecx
je short loc_4c12ae
mov edx, dword ptr [ecx]
call dword ptr [edx + 4]
cmp eax, 0Ch
je near ptr loc_4c156d
loc_4c12ae:
push 03E8h
push 0
call near ptr random
add esp, 8
cmp eax, 019h
jge short loc_4c132a
mov ecx, dword ptr [esi]
cmp dword ptr [ecx + 0598h], 6
je short loc_4c132a
push 01F4h
push 0
call near ptr random
mov ebp, eax
push 03Ch
add ebp, 02EEh
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 7
je near ptr loc_4c10ac
mov edx, dword ptr ds:[unk_86f668]
mov ecx, dword ptr ds:[unk_86f664]
push edx
mov edx, dword ptr ds:[unk_c18ce4]
push ecx
push ebp
push edx
push 0
push edi
mov ecx, eax
call near ptr CTaskComplexFleeEntity__ctor
mov dword ptr [esi + 024h], eax
jmp near ptr loc_4c156d
loc_4c132a:
cmp eax, 064h
jge near ptr loc_4c145c
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 8
je short loc_4c135b
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov ebx, eax
jmp short loc_4c135d
loc_4c135b:
xor ebx, ebx
loc_4c135d:
mov dword ptr [esi + 024h], ebx
mov esi, dword ptr [esi]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 0D0h], 0FFFFFFFFh
lea ebp, [eax + 030h]
jne short loc_4c137a
lea ebp, [esi + 4]
loc_4c137a:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4c1387
lea edx, [esi + 4]
loc_4c1387:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4c13f5
lea ecx, [edi + 4]
lea eax, [edi + 4]
loc_4c1397:
mov esi, dword ptr [ebp + 4]
mov edx, dword ptr [edx]
mov ecx, dword ptr [ecx + 4]
push esi
push edx
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 024h]
push 018h
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 9
je short loc_4c13fa
mov ecx, dword ptr ds:[unk_86fc80]
mov edx, dword ptr ds:[unk_86fc7c]
push ecx
mov ecx, dword ptr [esp + 014h]
push edx
push ecx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
jmp short loc_4c13fc
loc_4c13f5:
add eax, 030h
jmp short loc_4c1397
loc_4c13fa:
xor eax, eax
loc_4c13fc:
or esi, 0FFFFFFFFh
push eax
mov ecx, ebx
mov dword ptr [esp + 0D4h], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 0Ah
je short loc_4c1446
mov ecx, eax
call near ptr CTaskSimpleShakeFist__ctor
push eax
mov ecx, ebx
mov dword ptr [esp + 0D4h], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
jmp near ptr loc_4c156d
loc_4c1446:
xor eax, eax
push eax
mov ecx, ebx
mov dword ptr [esp + 0D4h], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
jmp near ptr loc_4c156d
loc_4c145c:
cmp eax, 0C8h
jge near ptr loc_4c1534
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea ebp, [ecx + 030h]
jne short loc_4c1476
lea ebp, [eax + 4]
loc_4c1476:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4c1483
lea edx, [eax + 4]
loc_4c1483:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4c14f1
lea ecx, [edi + 4]
lea eax, [edi + 4]
loc_4c1493:
mov ebx, dword ptr [ebp + 4]
mov edx, dword ptr [edx]
mov ecx, dword ptr [ecx + 4]
push ebx
push edx
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 024h]
push 018h
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0D0h], 0Bh
je short loc_4c14f6
mov ecx, dword ptr ds:[unk_86fc80]
mov edx, dword ptr ds:[unk_86fc7c]
push ecx
mov ecx, dword ptr [esp + 014h]
push edx
push ecx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
jmp short loc_4c14f8
loc_4c14f1:
add eax, 030h
jmp short loc_4c1493
loc_4c14f6:
xor eax, eax
loc_4c14f8:
mov edx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push -1
push 0514h
push edi
push edx
push offset aCompvehiclepot
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0FCh], 0FFFFFFFFh
mov dword ptr [esi + 024h], eax
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp short loc_4c156d
loc_4c1534:
cmp eax, 0190h
jge short loc_4c156d
mov eax, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push -1
push 0514h
push edi
push eax
push offset aCompvehiclepot
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp short loc_4c156d
loc_4c1569:
fstp st(0)
loc_4c156b:
fstp st(0)
loc_4c156d:
pop ebp
pop ebx
loc_4c156f:
mov ecx, dword ptr [esp + 0C0h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 0C4h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
