.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??_7CTaskSimplePause@@6B@:byte
extern CTask_870AB8__constructor:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN5CTasknwEj:near
extern _ZNK4CPed7IsAliveEv:near
extern __vt__CTask_870AB8:byte
extern _eh_handler_690dc0:near
public CTask_870ADC__m20
public ?CreateNextSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z
public loc_690e3f
public loc_690e97
public loc_690ebe
public loc_690eed
public loc_690f03
public loc_690f15
public loc_690f17
.text segment byte public use32 'CODE'
CTask_870ADC__m20:
?CreateNextSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_690dc0
push eax
mov dword ptr fs:[0], esp
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 01Ch]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
xor ebx, ebx
test al, al
jne short loc_690e3f
mov ecx, dword ptr [edi + 8]
mov eax, dword ptr [ecx]
push ebx
push 2
push esi
call dword ptr [eax + 018h]
test al, al
je short loc_690e3f
push 018h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 020h], esi
cmp esi, ebx
mov dword ptr [esp + 018h], ebx
je near ptr loc_690f15
mov ecx, esi
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esi], offset ??_7CTaskSimplePause@@6B@
mov dword ptr [esi + 8], ebx
mov dword ptr [esi + 0Ch], ebx
mov byte ptr [esi + 010h], bl
mov byte ptr [esi + 011h], bl
mov dword ptr [esi + 014h], 01388h
mov eax, esi
jmp near ptr loc_690f17
loc_690e3f:
mov ebp, dword ptr [edi + 018h]
cmp ebp, -1
je short loc_690e97
push 01Ch
mov dword ptr [edi + 018h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 020h], esi
cmp esi, ebx
mov dword ptr [esp + 018h], 1
je near ptr loc_690f15
mov edi, dword ptr [edi + 01Ch]
mov ecx, esi
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esi], offset __vt__CTask_870AB8
mov dword ptr [esi + 8], ebx
mov dword ptr [esi + 0Ch], ebx
mov byte ptr [esi + 010h], bl
mov byte ptr [esi + 011h], bl
mov dword ptr [esi + 018h], edi
mov dword ptr [esi + 014h], ebp
mov eax, esi
jmp near ptr loc_690f17
loc_690e97:
mov ecx, dword ptr [edi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 012Fh
jne short loc_690ebe
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 018h], 2
jmp short loc_690f03
loc_690ebe:
cmp byte ptr [edi + 0Ch], bl
je short loc_690eed
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
cmp eax, ebx
mov dword ptr [esp + 018h], 3
je short loc_690f15
push 01388h
push 8
mov ecx, eax
call near ptr CTask_870AB8__constructor
jmp short loc_690f17
loc_690eed:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 018h], 4
loc_690f03:
cmp eax, ebx
je short loc_690f15
mov ecx, eax
push 01388h
call near ptr ??0CTaskSimplePause@@QAE@H@Z
jmp short loc_690f17
loc_690f15:
xor eax, eax
loc_690f17:
mov ecx, dword ptr [esp + 010h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h
.text ends
end
