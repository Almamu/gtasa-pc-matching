.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern CTaskSimpleEvasiveDive__CTaskSimpleEvasiveDive:near
extern CTaskSimpleGetUp__ctor:near
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern _ZN5CTasknwEj:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _eh_handler_653820:near
extern unk_86fc80:byte
public _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi
public loc_653895
public loc_6538cc
public loc_653903
public loc_653913
public loc_653927
public loc_653987
public loc_65398a
.text segment byte public use32 'CODE'
_ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi:
push -1
push offset _eh_handler_653820
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 018h]
xor eax, eax
cmp ecx, 01F7h
jg near ptr loc_653903
je short loc_6538cc
sub ecx, 0CAh
je short loc_653895
sub ecx, 3
jne near ptr loc_65398a
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 3
je near ptr loc_653913
mov ecx, eax
call near ptr CTaskSimpleGetUp__ctor
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_653895:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 2
je short loc_653913
mov ecx, dword ptr [esi + 010h]
push ecx
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_6538cc:
push 014h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 1
je short loc_653913
mov edx, dword ptr [esi + 0Ch]
push edx
mov ecx, eax
call near ptr CTaskSimpleEvasiveDive__CTaskSimpleEvasiveDive
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_653903:
cmp ecx, 0386h
je short loc_653927
cmp ecx, 0516h
jne short loc_65398a
loc_653913:
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_653927:
push edi
push 018h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 8], edi
test edi, edi
mov dword ptr [esp + 014h], 0
je short loc_653987
mov eax, dword ptr [esi + 018h]
mov ecx, dword ptr [esi + 014h]
push 0
push 0
push eax
push ecx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr ds:[unk_86fc80]
mov eax, dword ptr [esp + 02Ch]
add esp, 010h
push edx
push 040000000h
push eax
mov ecx, edi
call near ptr CTaskSimpleMoveAchieveHeading__ctor
pop edi
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_653987:
xor eax, eax
pop edi
loc_65398a:
mov ecx, dword ptr [esp + 8]
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
db 090h,090h,090h,090h
.text ends
end
