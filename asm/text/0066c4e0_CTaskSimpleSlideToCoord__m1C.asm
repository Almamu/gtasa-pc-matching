.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN23CTaskSimpleRunNamedAnim10ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_66c4e0:near
extern _ZN21CTaskSimpleStandStill18ms_iStandStillTimeE:byte
extern unk_86fd10:byte
extern unk_86fd14:byte
public CTaskSimpleSlideToCoord__m1C
public loc_66c515
public loc_66c530
public loc_66c547
public loc_66c596
public loc_66c5b8
public loc_66c5c5
public loc_66c5ff
public loc_66c66e
public loc_66c682
public loc_66c6a4
public loc_66c703
public loc_66c705
.text segment byte public use32 'CODE'
CTaskSimpleSlideToCoord__m1C:
push -1
push offset _eh_handler_66c4e0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 030h
push esi
mov esi, ecx
test byte ptr [esi + 078h], 2
push edi
mov edi, dword ptr [esp + 048h]
mov byte ptr [esp + 0Bh], 1
je short loc_66c515
push edi
call near ptr _ZN23CTaskSimpleRunNamedAnim10ProcessPedEP4CPed
mov byte ptr [esp + 0Bh], al
loc_66c515:
cmp dword ptr [esi + 07Ch], -1
jne short loc_66c547
test byte ptr [esi + 078h], 2
jne short loc_66c530
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 07D0h
mov dword ptr [esi + 07Ch], eax
jmp short loc_66c547
loc_66c530:
mov al, byte ptr [esp + 0Bh]
test al, al
je short loc_66c547
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 01F4h
mov dword ptr [esi + 07Ch], ecx
loc_66c547:
test byte ptr [esi + 078h], 1
je short loc_66c5b8
mov edx, dword ptr ds:[_ZN21CTaskSimpleStandStill18ms_iStandStillTimeE]
push 041000000h
push 0
push 0
push edx
lea ecx, [esp + 028h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 044h], 0
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_66c596
mov eax, dword ptr [edi + 047Ch]
mov ecx, dword ptr [eax + 014h]
mov eax, dword ptr [ecx]
push 0
push 2
push edi
call dword ptr [eax + 018h]
loc_66c596:
mov ecx, dword ptr [esi + 070h]
mov dword ptr [edi + 055Ch], ecx
mov al, byte ptr [esi + 078h]
and al, 0FEh
lea ecx, [esp + 018h]
mov byte ptr [esi + 078h], al
mov dword ptr [esp + 040h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
loc_66c5b8:
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_66c5c5
lea eax, [edi + 4]
loc_66c5c5:
fld dword ptr [eax]
fsub dword ptr [esi + 064h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 068h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fld dword ptr ds:[unk_86fd10]
fmul dword ptr ds:[unk_86fd10]
fld st(1)
fcompp
fnstsw ax
test ah, 1
jne short loc_66c66e
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_66c5ff
lea eax, [edi + 4]
loc_66c5ff:
fld dword ptr [esi + 064h]
mov edx, dword ptr [esi + 074h]
fsub dword ptr [eax]
mov dword ptr [esp + 048h], edx
fld dword ptr [esi + 068h]
fsub dword ptr [eax + 4]
fld dword ptr [esi + 06Ch]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 014h]
fxch st(1)
fmul dword ptr [esp + 048h]
fstp dword ptr [esp + 0Ch]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 048h]
fst dword ptr [esp + 014h]
fmul dword ptr [ecx + 018h]
fld st(1)
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [ecx + 8]
fxch st(2)
fmul dword ptr [ecx + 4]
faddp st(2), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [ecx]
faddp st(2), st(0)
fxch st(1)
fstp dword ptr [edi + 04D8h]
fstp dword ptr [edi + 04DCh]
jmp short loc_66c682
loc_66c66e:
mov dword ptr [edi + 04D8h], 0
mov dword ptr [edi + 04DCh], 0
loc_66c682:
mov eax, dword ptr [esi + 07Ch]
cmp eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jae short loc_66c6a4
pop edi
fstp st(0)
mov al, 1
pop esi
mov ecx, dword ptr [esp + 030h]
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
loc_66c6a4:
mov al, byte ptr [esp + 0Bh]
test al, al
je short loc_66c703
fld dword ptr ds:[unk_86fd10]
fmul dword ptr ds:[unk_86fd10]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_66c705
fld dword ptr [edi + 055Ch]
push ecx
fld dword ptr [edi + 0558h]
fsub st(0), st(1)
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fabs
add esp, 4
fcomp dword ptr ds:[unk_86fd14]
fnstsw ax
test ah, 5
jp short loc_66c705
pop edi
mov al, 1
pop esi
mov ecx, dword ptr [esp + 030h]
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
loc_66c703:
fstp st(0)
loc_66c705:
mov ecx, dword ptr [esp + 038h]
pop edi
xor al, al
pop esi
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
