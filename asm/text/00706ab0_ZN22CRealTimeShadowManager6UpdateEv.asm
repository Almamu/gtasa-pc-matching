.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN15CRealTimeShadow6UpdateEv:near
extern _ZN22CRealTimeShadowManager6ReInitEv:near
extern _ZN8CShadows19StoreRealTimeShadowEP9CPhysicalffffff:near
extern _ZN10CTimeCycle14m_fShadowSideYE:byte
extern _ZN10CTimeCycle22m_fShadowDisplacementXE:byte
extern _ZN10CTimeCycle22m_fShadowDisplacementYE:byte
extern unk_b79f10:byte
extern unk_b79f50:byte
extern unk_b79f90:byte
public _ZN22CRealTimeShadowManager6UpdateEv
public loc_706aca
public loc_706ae0
public loc_706b02
public loc_706b0f
public loc_706b29
public loc_706b70
public loc_706b85
.text segment byte public use32 'CODE'
_ZN22CRealTimeShadowManager6UpdateEv:
push ecx
push ebx
push edi
mov edi, ecx
mov al, byte ptr [edi]
xor ebx, ebx
db 03Ah,0C3h ; cmp al, bl
je short loc_706aca
cmp byte ptr [edi + 1], bl
je short loc_706aca
call near ptr _ZN22CRealTimeShadowManager6ReInitEv
mov byte ptr [edi + 1], bl
loc_706aca:
push ebp
push esi
lea esi, [edi + 4]
mov dword ptr [esp + 010h], esi
mov ebp, 010h
jmp short loc_706ae0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_706ae0:
mov ecx, dword ptr [esi]
cmp dword ptr [ecx], ebx
je near ptr loc_706b70
cmp byte ptr [ecx + 4], bl
movsx eax, byte ptr [ecx + 5]
je short loc_706b02
add eax, 3
cmp eax, 064h
jl short loc_706b0f
mov eax, 064h
jmp short loc_706b0f
loc_706b02:
lea edx, [eax - 3]
xor eax, eax
cmp edx, ebx
setle al
dec eax
and eax, edx
loc_706b0f:
mov byte ptr [ecx + 5], al
mov ecx, dword ptr [esi]
cmp byte ptr [ecx + 5], bl
jne short loc_706b29
cmp byte ptr [edi], bl
je short loc_706b70
mov eax, dword ptr [ecx]
mov dword ptr [eax + 0134h], ebx
mov dword ptr [ecx], ebx
jmp short loc_706b70
loc_706b29:
call near ptr _ZN15CRealTimeShadow6UpdateEv
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
mov ecx, dword ptr [eax*4 + _ZN10CTimeCycle14m_fShadowSideYE]
mov edx, dword ptr [eax*4 + unk_b79f10]
push ecx
mov ecx, dword ptr [eax*4 + unk_b79f50]
push edx
mov edx, dword ptr [eax*4 + unk_b79f90]
push ecx
mov ecx, dword ptr [eax*4 + _ZN10CTimeCycle22m_fShadowDisplacementYE]
push edx
mov edx, dword ptr [eax*4 + _ZN10CTimeCycle22m_fShadowDisplacementXE]
mov eax, dword ptr [esi]
push ecx
mov ecx, dword ptr [eax]
push edx
push ecx
call near ptr _ZN8CShadows19StoreRealTimeShadowEP9CPhysicalffffff
add esp, 01Ch
loc_706b70:
add esi, 4
dec ebp
jne near ptr loc_706ae0
mov eax, dword ptr [esp + 010h]
pop esi
mov ecx, 010h
pop ebp
loc_706b85:
mov edx, dword ptr [eax]
add eax, 4
dec ecx
mov byte ptr [edx + 4], bl
jne short loc_706b85
pop edi
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
