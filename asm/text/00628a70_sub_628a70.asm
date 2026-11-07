.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleFightCtrl@@QAE@PAVCEntity@@II@Z:near
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern CTaskComplexMoveSeekEntity__ctor:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _eh_handler_628a70:near
extern unk_859e30:byte
extern unk_859e34:byte
extern unk_85bacc:byte
public sub_628a70
public loc_628b04
public loc_628b4e
public loc_628b87
public loc_628be8
public loc_628bfd
public loc_628c11
.text segment byte public use32 'CODE'
sub_628a70:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_628a70
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 020h
cmp eax, 038Bh
push esi
mov esi, ecx
jg near ptr loc_628be8
je near ptr loc_628b87
cmp eax, 0CAh
je short loc_628b04
cmp eax, 0387h
jne near ptr loc_628bfd
push 028h
mov dword ptr [esi + 030h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 3
je near ptr loc_628bfd
push 0
push 0
push 03F000000h
push 03E800000h
add esi, 014h
push esi
push 6
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_628b04:
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 014h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov eax, dword ptr [esp + 038h]
push eax
lea ecx, [esp + 8]
mov dword ptr [esp + 030h], 1
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 4]
mov dword ptr [esp + 02Ch], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
cmp dword ptr [esi + 030h], -1
jne short loc_628b4e
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 030h], ecx
loc_628b4e:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 2
je near ptr loc_628bfd
push 064h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_628b87:
push 04Ch
mov dword ptr [esi + 030h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 4
je short loc_628bfd
mov edx, dword ptr ds:[unk_859e34]
mov ecx, dword ptr ds:[unk_859e30]
push 1
push 1
push edx
mov edx, dword ptr ds:[unk_85bacc]
push ecx
mov ecx, dword ptr [esi + 010h]
push edx
push 03E8h
push 0C350h
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_628be8:
cmp eax, 03FBh
je short loc_628c11
cmp eax, 0516h
jne short loc_628bfd
mov dword ptr [esi + 030h], 0FFFFFFFFh
loc_628bfd:
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_628c11:
push 024h
mov dword ptr [esi + 030h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 0
je short loc_628bfd
mov edx, dword ptr [esi + 020h]
mov ecx, dword ptr [esi + 024h]
push edx
mov edx, dword ptr [esi + 010h]
push ecx
push edx
mov ecx, eax
call near ptr ??0CTaskSimpleFightCtrl@@QAE@PAVCEntity@@II@Z
mov ecx, dword ptr [esp + 024h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
