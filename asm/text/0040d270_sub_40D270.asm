.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CStreaming__ms_memoryUsed:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN9CTxdStore11ms_pTxdPoolE:byte
extern _getTexDictionaryUsageCount:near
extern sub_409a90:near
public _sub_40D270
public loc_40d281
public loc_40d2ca
public loc_40d2d0
public loc_40d2e2
.text segment byte public use32 'CODE'
_sub_40D270:
mov ecx, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
push ebx
mov ebx, dword ptr [esp + 8]
push esi
push edi
xor esi, esi
xor edi, edi
loc_40d281:
mov eax, dword ptr [ecx + 4]
cmp byte ptr [esi + eax*1], 0
js short loc_40d2d0
mov edx, dword ptr [ecx]
lea eax, [edi + edx*1]
test eax, eax
je short loc_40d2d0
cmp dword ptr [eax], 0
je short loc_40d2d0
push esi
call near ptr _getTexDictionaryUsageCount
add esp, 4
test eax, eax
jne short loc_40d2ca
push esi
call near ptr sub_409a90
add esp, 4
test al, al
jne short loc_40d2ca
lea eax, [esi + 04E20h]
push eax
call near ptr _ZN10CStreaming11RemoveModelEi
mov eax, dword ptr ds:[CStreaming__ms_memoryUsed]
add esp, 4
cmp eax, ebx
jl short loc_40d2e2
loc_40d2ca:
mov ecx, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
loc_40d2d0:
add edi, 0Ch
inc esi
cmp edi, 0EA60h
jl short loc_40d281
pop edi
pop esi
xor al, al
pop ebx
ret
loc_40d2e2:
pop edi
pop esi
mov al, 1
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
