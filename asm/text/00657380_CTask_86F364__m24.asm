.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector15NormaliseAndMagEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _eh_handler_657380:near
extern sub_655140:near
extern sub_6551d0:near
extern unk_858b44:byte
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_86f420:byte
public _ZN27CTaskComplexWalkRoundObject18CreateFirstSubTaskEP4CPed
public loc_6573b6
public loc_6573ec
public loc_65740c
public loc_65740f
public loc_65743c
public loc_657472
public loc_657496
public loc_6574f1
public loc_6574fe
public loc_657504
public loc_657548
public loc_65754a
public loc_65754c
public loc_657556
public loc_6575d7
.text segment byte public use32 'CODE'
_ZN27CTaskComplexWalkRoundObject18CreateFirstSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_657380
push eax
mov dword ptr fs:[0], esp
sub esp, 01Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 01Ch]
test eax, eax
jne short loc_6573b6
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
loc_6573b6:
mov eax, dword ptr [esi + 020h]
push ebp
mov ebp, dword ptr [esp + 034h]
push ebp
mov ecx, esi
mov dword ptr [eax], 0
call near ptr sub_6551d0
fstp dword ptr [esp + 8]
mov eax, dword ptr [esi + 020h]
cmp dword ptr [eax], 0
je near ptr loc_6575d7
cmp dword ptr [esi + 0Ch], 4
mov eax, 0FA0h
jne short loc_6573ec
mov eax, 01F40h
loc_6573ec:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 024h], ecx
mov dword ptr [esi + 028h], eax
mov byte ptr [esi + 02Ch], 1
push edi
mov edi, dword ptr [esi + 01Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_65740c
add eax, 030h
jmp short loc_65740f
loc_65740c:
lea eax, [edi + 4]
loc_65740f:
mov ecx, dword ptr [eax]
lea edx, [esi + 030h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_65743c
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_65743c:
mov edi, dword ptr [edi + 014h]
add edi, 010h
mov eax, dword ptr [edi]
lea edx, [esi + 03Ch]
mov dword ptr [edx], eax
mov ecx, dword ptr [edi + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [edi + 8]
mov edi, dword ptr [esi + 01Ch]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_657472
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_657472:
mov eax, dword ptr [edi + 014h]
mov ecx, dword ptr [eax]
lea edx, [esi + 048h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [ebp + 014h]
test eax, eax
pop edi
lea ecx, [eax + 030h]
jne short loc_657496
lea ecx, [ebp + 4]
loc_657496:
mov eax, dword ptr [esi + 020h]
fld dword ptr [eax + 0Ch]
add eax, 4
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector15NormaliseAndMagEv
mov ecx, dword ptr [ebp + 014h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 014h]
mov eax, dword ptr [esi + 0Ch]
cmp eax, 4
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
jne short loc_6574f1
fld dword ptr ds:[unk_858ca0]
jmp short loc_657504
loc_6574f1:
cmp eax, 6
jne short loc_6574fe
fld dword ptr ds:[unk_858b90]
jmp short loc_657504
loc_6574fe:
fld dword ptr ds:[unk_858b44]
loc_657504:
fld dword ptr [esp + 034h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_657548
fld dword ptr [esp + 8]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_65754a
fcomp dword ptr ds:[unk_86f420]
fnstsw ax
test ah, 041h
jne short loc_65754c
push ebp
mov ecx, esi
call near ptr sub_655140
pop ebp
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
loc_657548:
fstp st(0)
loc_65754a:
fstp st(0)
loc_65754c:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_657556
lea eax, [ebp + 4]
loc_657556:
mov esi, dword ptr [esi + 020h]
fld dword ptr [esi + 4]
add esi, 4
fsub dword ptr [eax]
push 0
push 0
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fld dword ptr [esi + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 044h]
mov eax, dword ptr [esp + 044h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 048h]
push 018h
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 8], eax
test eax, eax
mov dword ptr [esp + 02Ch], 1
je short loc_6575d7
mov ecx, dword ptr [esp + 034h]
push 03E4CCCCDh
push 03F800000h
push ecx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
pop ebp
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
loc_6575d7:
mov ecx, dword ptr [esp + 024h]
pop ebp
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
db 090h,090h,090h,090h
.text ends
end
