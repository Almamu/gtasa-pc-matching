.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
public _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
public loc_61c601
public loc_61c60f
public loc_61c61b
.text segment byte public use32 'CODE'
_ZN16CTaskSimpleFight12ControlFightEP7CEntitya:
push ebx
mov ebx, dword ptr [esp + 8]
push esi
push edi
mov edi, ecx
mov ecx, dword ptr [edi + 018h]
cmp ebx, ecx
lea esi, [edi + 018h]
mov byte ptr [edi + 9], 1
je short loc_61c60f
test ecx, ecx
je short loc_61c601
push esi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_61c601:
test ebx, ebx
mov dword ptr [esi], ebx
je short loc_61c60f
push esi
mov ecx, ebx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_61c60f:
mov al, byte ptr [esp + 014h]
cmp al, byte ptr [edi + 026h]
jle short loc_61c61b
mov byte ptr [edi + 026h], al
loc_61c61b:
pop edi
pop esi
mov al, 1
pop ebx
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
