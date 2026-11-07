.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern _ZN5CTasknwEj:near
extern _eh_handler_657220:near
extern sub_48e180:near
extern sub_5f36f0:near
extern sub_5f3ac0:near
extern sub_5f3b70:near
extern sub_655140:near
extern unk_86fc84:byte
extern unk_86fc88:byte
public _ZN27CTaskComplexWalkRoundObject17CreateNextSubTaskEP4CPed
public loc_65725a
public loc_65728e
public loc_6572a1
public loc_657312
public loc_657350
public loc_657356
public loc_65735d
public loc_65735f
.text segment byte public use32 'CODE'
_ZN27CTaskComplexWalkRoundObject17CreateNextSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_657220
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 01Ch]
push edi
xor edi, edi
test eax, eax
jne short loc_65725a
pop edi
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_65725a:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebp
call dword ptr [eax + 010h]
cmp eax, 0387h
jg near ptr loc_657356
je short loc_65728e
cmp eax, 0CBh
je near ptr loc_65735d
cmp eax, 0386h
jne near ptr loc_65735f
mov ecx, dword ptr [esi + 020h]
cmp dword ptr [ecx], 0
je short loc_6572a1
loc_65728e:
mov edx, dword ptr [esp + 028h]
push edx
mov ecx, esi
call near ptr sub_655140
mov edi, eax
jmp near ptr loc_65735f
loc_6572a1:
mov ecx, dword ptr [esi + 01Ch]
mov ebp, dword ptr [esp + 028h]
push ebx
lea eax, [esp + 010h]
push eax
push ecx
push ebp
call near ptr sub_5f3b70
mov edx, dword ptr [esi + 01Ch]
push edx
lea eax, [esp + 020h]
push eax
call near ptr sub_5f3ac0
mov ecx, dword ptr [esi + 01Ch]
push ecx
lea edi, [esi + 010h]
push edi
mov ebx, eax
call near ptr sub_5f3ac0
add esp, 01Ch
cmp ebx, eax
pop ebx
jne short loc_657312
mov ecx, dword ptr [esi + 020h]
lea edx, [esp + 0Ch]
push edx
call near ptr sub_48e180
mov ecx, dword ptr [esi + 01Ch]
lea eax, [esp + 0Ch]
push eax
push ecx
push edi
call near ptr sub_5f36f0
mov ecx, dword ptr [esi + 020h]
add esp, 0Ch
lea edx, [esp + 0Ch]
push edx
call near ptr sub_48e180
push ebp
mov ecx, esi
call near ptr sub_655140
mov edi, eax
jmp short loc_65735f
loc_657312:
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 3
je short loc_657350
mov ecx, dword ptr ds:[unk_86fc88]
mov edx, dword ptr ds:[unk_86fc84]
push 0
push 0
push ecx
push edx
lea ecx, [esp + 01Ch]
push ecx
push 4
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
mov edi, eax
jmp short loc_65735f
loc_657350:
xor eax, eax
mov edi, eax
jmp short loc_65735f
loc_657356:
cmp eax, 0389h
jne short loc_65735f
loc_65735d:
xor edi, edi
loc_65735f:
mov ecx, dword ptr [esp + 018h]
pop ebp
mov eax, edi
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
