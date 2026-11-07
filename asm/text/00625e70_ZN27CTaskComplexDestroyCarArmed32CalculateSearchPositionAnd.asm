.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskComplexDestroyCar__ctor:near
extern CTask_86D8EC__constructor:near
extern CTask_86EB6C__constructor:near
extern CTask_HandGesture__constructor:near
extern _Z13FindPlayerPedi:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN15CTaskSimpleNoneC2Ev:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN20CTaskComplexRoadRageC2EP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN24CTaskSimpleCarDriveTimedC2EP8CVehiclei:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK19CPedGroupMembership9GetLeaderEv:near
extern _eh_handler_625e70:near
extern random:near
public _ZN27CTaskComplexDestroyCarArmed32CalculateSearchPositionAndRangesEP4CPed
public loc_625f20
public loc_625f45
public loc_625f47
public loc_625f5f
public loc_625f89
public loc_625fbe
public loc_626009
public loc_626039
public loc_626073
public loc_6260ca
public loc_6260cc
public loc_6260f6
public loc_62611d
public loc_62611f
public loc_626138
public loc_626172
public loc_62618c
public loc_626193
public loc_6261b8
public loc_6261e9
public loc_6261fb
public loc_626204
public loc_62623c
public loc_62623e
public loc_626240
.text segment byte public use32 'CODE'
_ZN27CTaskComplexDestroyCarArmed32CalculateSearchPositionAndRangesEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_625e70
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 020h
cmp eax, 02CFh
push esi
push edi
mov esi, ecx
jg near ptr loc_626073
je near ptr loc_626039
cmp eax, 0CBh
jg near ptr loc_625fbe
je near ptr loc_625f89
sub eax, 0C8h
je near ptr loc_625f5f
sub eax, 2
jne near ptr loc_62618c
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 018h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov eax, dword ptr [esp + 03Ch]
push eax
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 034h], 8
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov al, byte ptr [esi + 0Ch]
test al, 020h
je short loc_625f20
test al, 040h
je short loc_625f20
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov byte ptr [esp + 030h], 9
je short loc_625f45
push 02710h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
jmp short loc_625f47
loc_625f20:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov byte ptr [esp + 030h], 0Ah
je short loc_625f45
push 07D0h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
jmp short loc_625f47
loc_625f45:
xor eax, eax
loc_625f47:
lea ecx, [esp + 8]
mov edi, eax
mov dword ptr [esp + 030h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
jmp near ptr loc_626240
loc_625f5f:
push 8
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 0Bh
je near ptr loc_62623c
mov ecx, eax
call near ptr _ZN15CTaskSimpleNoneC2Ev
jmp near ptr loc_62623e
loc_625f89:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 4
je near ptr loc_62623c
push 041000000h
push 0
push 0
push 0
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp near ptr loc_62623e
loc_625fbe:
sub eax, 02BFh
je short loc_626009
dec eax
jne near ptr loc_62618c
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 0
je near ptr loc_62623c
mov ecx, dword ptr [esp + 03Ch]
mov edx, dword ptr [ecx + 058Ch]
push 1
push 1
push 0
push 0
push edx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
jmp near ptr loc_62623e
loc_626009:
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 1
je near ptr loc_62611d
mov ecx, dword ptr [esi + 010h]
push 0
push ecx
mov ecx, eax
call near ptr CTask_86EB6C__constructor
jmp near ptr loc_62611f
loc_626039:
push 070h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 6
je near ptr loc_62623c
mov ecx, dword ptr [esp + 03Ch]
mov edx, dword ptr [ecx + 058Ch]
push 07D0h
push edx
mov ecx, eax
call near ptr _ZN24CTaskSimpleCarDriveTimedC2EP8CVehiclei
jmp near ptr loc_62623e
loc_626073:
cmp eax, 03EBh
jg near ptr loc_626172
je near ptr loc_626138
sub eax, 03E9h
je short loc_6260f6
dec eax
jne near ptr loc_62618c
push 05Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 3
je short loc_6260ca
movsx ecx, byte ptr [esi + 020h]
mov edx, dword ptr [esi + 01Ch]
push ecx
mov ecx, dword ptr [esi + 018h]
push edx
mov edx, dword ptr [esi + 014h]
push ecx
mov ecx, dword ptr [esi + 010h]
push edx
push ecx
mov ecx, eax
call near ptr _ZN20CTaskComplexRoadRageC2EP4CPed
jmp short loc_6260cc
loc_6260ca:
xor eax, eax
loc_6260cc:
mov dl, byte ptr [esi + 0Ch]
shr dl, 4
and dl, 1
mov byte ptr [eax + 035h], dl
mov edi, eax
and byte ptr [esi + 0Ch], 0EFh
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 02Ch], eax
mov dword ptr [esi + 030h], 07D0h
mov byte ptr [esi + 034h], 1
jmp near ptr loc_626240
loc_6260f6:
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 2
je short loc_62611d
mov ecx, dword ptr [esi + 010h]
push ecx
mov ecx, eax
call near ptr CTask_86D8EC__constructor
jmp short loc_62611f
loc_62611d:
xor eax, eax
loc_62611f:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 02Ch], edx
mov dword ptr [esi + 030h], 07D0h
mov byte ptr [esi + 034h], 1
jmp near ptr loc_62623e
loc_626138:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 5
je near ptr loc_62623c
mov ecx, dword ptr [esi + 010h]
mov edx, dword ptr [ecx + 058Ch]
push 0
push 0
push 0
push edx
mov ecx, eax
call near ptr CTaskComplexDestroyCar__ctor
jmp near ptr loc_62623e
loc_626172:
sub eax, 04BAh
je short loc_626193
sub eax, 05Ch
jne short loc_62618c
mov eax, dword ptr [esp + 03Ch]
and dword ptr [eax + 0474h], 0FFBFFFFFh
loc_62618c:
xor edi, edi
jmp near ptr loc_626240
loc_626193:
mov edi, dword ptr [esi + 010h]
push 0
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
jne short loc_6261b8
push 0
push 0
push 0
push 03F800000h
push 0
push 0103h
jmp short loc_6261fb
loc_6261b8:
push edi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
je short loc_6261e9
mov eax, dword ptr [esi + 010h]
push eax
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
lea ecx, [eax + 8]
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
push 0
mov edi, eax
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
je short loc_626204
loc_6261e9:
push 0
push 0
push 0
push 03F800000h
push 0
push 0102h
loc_6261fb:
mov ecx, dword ptr [esp + 054h]
call near ptr _ZN4CPed3SayEtjfhhh
loc_626204:
push 05DCh
push 0
call near ptr random
push 018h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 7
je short loc_62623c
mov ecx, dword ptr [esi + 010h]
push 1
push edi
push ecx
mov ecx, eax
call near ptr CTask_HandGesture__constructor
jmp short loc_62623e
loc_62623c:
xor eax, eax
loc_62623e:
mov edi, eax
loc_626240:
mov ecx, dword ptr [esp + 028h]
mov eax, edi
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
