.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??_7CTaskSimplePause@@6B@:byte
extern CTask_870AB8__constructor:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK4CPed7IsAliveEv:near
extern _eh_handler_690fc0:near
public CTask_870ADC__m28
public ?ControlSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z
public loc_69105a
public loc_691072
public loc_6910ad
public loc_69111f
public loc_691150
public loc_691178
public loc_6911b0
public loc_6911f8
public loc_69120e
.text segment byte public use32 'CODE'
CTask_870ADC__m28:
?ControlSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_690fc0
push eax
mov dword ptr fs:[0], esp
push ebx
push esi
push edi
mov edi, dword ptr [esp + 01Ch]
mov esi, ecx
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne near ptr loc_691072
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 2
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_691072
push 018h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 01Ch], esi
test esi, esi
mov dword ptr [esp + 014h], 0
je short loc_69105a
mov ecx, esi
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esi], offset ??_7CTaskSimplePause@@6B@
mov dword ptr [esi + 8], 0
mov dword ptr [esi + 0Ch], 0
mov byte ptr [esi + 010h], 0
mov byte ptr [esi + 011h], 0
mov dword ptr [esi + 014h], 01388h
mov eax, esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_69105a:
xor esi, esi
mov eax, esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_691072:
mov al, byte ptr [esi + 0Eh]
test al, al
mov ebx, 1
je short loc_6910ad
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push ebx
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_6910ad
push 018h
mov byte ptr [esi + 0Eh], 0
mov byte ptr [esi + 0Dh], 0
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 014h], ebx
jmp near ptr loc_691150
loc_6910ad:
mov eax, dword ptr [edi + 018h]
push 0Ch
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
je short loc_69111f
mov ecx, dword ptr [edi + 018h]
push 0A0h
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
mov dword ptr [esi + 018h], 0FFFFFFFFh
mov byte ptr [esi + 0Dh], bl
jne near ptr loc_69120e
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 2
je near ptr loc_6911f8
push 0
push 7
mov ecx, eax
call near ptr CTask_870AB8__constructor
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_69111f:
mov al, byte ptr [esi + 0Dh]
test al, al
je short loc_691178
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push ebx
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_691178
push 018h
mov byte ptr [esi + 0Dh], 0
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 014h], 3
loc_691150:
test eax, eax
je near ptr loc_6911f8
push 01388h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_691178:
cmp dword ptr [esi + 010h], -1
je near ptr loc_69120e
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 012Fh
jne short loc_6911b0
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [eax + 014h]
cmp ecx, dword ptr [esi + 010h]
jne short loc_6911b0
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov byte ptr [eax + 010h], bl
mov dword ptr [eax + 8], edx
mov dword ptr [eax + 0Ch], ecx
xor bl, bl
loc_6911b0:
test bl, bl
mov edi, dword ptr [esi + 010h]
mov dword ptr [esi + 010h], 0FFFFFFFFh
je short loc_69120e
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 4
je short loc_6911f8
mov ecx, dword ptr [esi + 014h]
push ecx
push edi
mov ecx, eax
call near ptr CTask_870AB8__constructor
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_6911f8:
xor eax, eax
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_69120e:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
