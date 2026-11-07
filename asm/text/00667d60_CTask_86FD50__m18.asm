.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _eh_handler_667d60:near
extern g_ikChainMan:byte
public CTask_86FD50__m18
public loc_667da5
public loc_667dcc
public loc_667e03
.text segment byte public use32 'CODE'
CTask_86FD50__m18:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_667d60
push eax
mov dword ptr fs:[0], esp
sub esp, 020h
push esi
mov esi, ecx
test byte ptr [esi + 01Ch], 010h
push edi
mov edi, dword ptr [esp + 038h]
je short loc_667da5
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_667da5
push 0FAh
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_667da5:
mov eax, dword ptr [esp + 03Ch]
cmp eax, 1
je short loc_667e03
cmp eax, 2
je short loc_667dcc
or byte ptr [esi + 020h], 2
pop edi
xor al, al
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 0Ch
loc_667dcc:
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 018h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 034h], 0
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 8]
mov dword ptr [esp + 030h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
loc_667e03:
mov ecx, dword ptr [esp + 028h]
pop edi
mov al, 1
pop esi
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
