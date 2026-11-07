.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector15NormaliseAndMagEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK12CTaskManager14FindTaskByTypeEii:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _eh_handler_658200:near
extern dummy_6542E0:near
extern sub_6544f0:near
extern sub_656bb0:near
extern unk_858b90:byte
extern unk_86f424:byte
public _ZN24CTaskComplexWalkRoundCar18CreateFirstSubTaskEP4CPed
public loc_658241
public loc_658246
public loc_658267
public loc_65827f
public loc_658296
public loc_6582a5
public loc_6582c4
public loc_6582c7
public loc_658315
public loc_658375
public loc_658389
public loc_6583b3
public loc_658409
public loc_65843b
public loc_65843e
public loc_6584ad
public loc_6584af
.text segment byte public use32 'CODE'
_ZN24CTaskComplexWalkRoundCar18CreateFirstSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_658200
push eax
mov dword ptr fs:[0], esp
sub esp, 044h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 020h]
mov dword ptr [eax], 0
mov eax, dword ptr [esi + 01Ch]
mov cl, byte ptr [eax + 0429h]
push edi
mov edi, dword ptr [esp + 05Ch]
test cl, 4
push edi
mov ecx, esi
je short loc_658241
call near ptr sub_656bb0
jmp short loc_658246
loc_658241:
call near ptr sub_6544f0
loc_658246:
mov ecx, dword ptr [esi + 020h]
fstp dword ptr [esp + 8]
cmp dword ptr [ecx], 0
jne short loc_658267
pop edi
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 044h]
mov dword ptr fs:[0], ecx
add esp, 050h
ret 4
loc_658267:
cmp byte ptr [esi + 0Ch], 4
mov eax, 03A98h
mov dword ptr [esp + 05Ch], eax
jne short loc_65827f
mov eax, 04E20h
mov dword ptr [esp + 05Ch], eax
loc_65827f:
mov ecx, dword ptr [esi + 01Ch]
mov edx, dword ptr [ecx + 04C8h]
test edx, edx
jne short loc_658296
mov edx, dword ptr [ecx + 04C4h]
test edx, edx
je short loc_6582a5
loc_658296:
fild dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858b90]
call near ptr __ftol2
loc_6582a5:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 024h], edx
mov dword ptr [esi + 028h], eax
mov byte ptr [esi + 02Ch], 1
mov ecx, dword ptr [esi + 01Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6582c4
add eax, 030h
jmp short loc_6582c7
loc_6582c4:
lea eax, [ecx + 4]
loc_6582c7:
push ebp
mov ebp, dword ptr [eax]
lea edx, [esi + 030h]
mov dword ptr [edx], ebp
mov ebp, dword ptr [eax + 4]
mov dword ptr [edx + 4], ebp
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [ecx + 014h]
lea ecx, [eax + 010h]
mov ebp, dword ptr [ecx]
lea edx, [esi + 03Ch]
mov dword ptr [edx], ebp
mov ebp, dword ptr [ecx + 4]
mov dword ptr [edx + 4], ebp
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
lea edx, [esi + 048h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [edi + 014h]
test eax, eax
pop ebp
lea ecx, [eax + 030h]
jne short loc_658315
lea ecx, [edi + 4]
loc_658315:
mov eax, dword ptr [esi + 020h]
fld dword ptr [eax + 0Ch]
add eax, 4
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector15NormaliseAndMagEv
mov eax, dword ptr [edi + 014h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 010h]
mov al, byte ptr [esi + 0Ch]
cmp al, 4
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
jne short loc_658375
mov dword ptr [esp + 05Ch], 040000000h
jmp short loc_658389
loc_658375:
cmp al, 6
mov dword ptr [esp + 05Ch], 040800000h
je short loc_658389
mov dword ptr [esp + 05Ch], 040C00000h
loc_658389:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6583b3
mov eax, dword ptr [edi + 047Ch]
push 02BDh
push 3
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager14FindTaskByTypeEii
test eax, eax
je short loc_6583b3
mov eax, dword ptr [eax + 04Ch]
mov dword ptr [esi + 054h], eax
loc_6583b3:
mov ecx, dword ptr [esi + 01Ch]
test byte ptr [ecx + 0429h], 4
jne short loc_658409
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 041h
jne short loc_658409
fld dword ptr [esp + 8]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 041h
jne short loc_658409
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_86f424]
fnstsw ax
test ah, 041h
jne short loc_658409
push edi
mov ecx, esi
call near ptr dummy_6542E0
pop edi
pop esi
mov ecx, dword ptr [esp + 044h]
mov dword ptr fs:[0], ecx
add esp, 050h
ret 4
loc_658409:
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 03Ch]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 030h]
mov dword ptr [esp + 058h], 0
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_65843b
add eax, 030h
jmp short loc_65843e
loc_65843b:
lea eax, [edi + 4]
loc_65843e:
mov esi, dword ptr [esi + 020h]
fld dword ptr [esi + 4]
add esi, 4
fsub dword ptr [eax]
push 0
push 0
fstp dword ptr [esp + 028h]
fld dword ptr [esi + 4]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 06Ch]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 070h]
push 018h
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 010h], eax
test eax, eax
mov byte ptr [esp + 054h], 1
je short loc_6584ad
mov edx, dword ptr [esp + 05Ch]
push 03DCCCCCDh
push 03F800000h
push edx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
mov esi, eax
jmp short loc_6584af
loc_6584ad:
xor esi, esi
loc_6584af:
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 054h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
mov ecx, dword ptr [esp + 04Ch]
pop edi
mov eax, esi
pop esi
mov dword ptr fs:[0], ecx
add esp, 050h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
