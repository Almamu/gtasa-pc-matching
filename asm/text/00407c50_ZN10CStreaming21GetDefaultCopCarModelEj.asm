.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CTheZones11m_CurrLevelE:byte
extern _copBikeModel:byte
extern _copBikerModel:byte
extern _copCarModelByTown:byte
extern _copModelByTown:byte
extern bCopBikeLoaded:byte
extern unk_8e4cd0:byte
public _ZN10CStreaming21GetDefaultCopCarModelEj
public loc_407c8d
public loc_407cb3
public loc_407cc1
public loc_407cd0
public loc_407cf6
public loc_407cfb
public loc_407cfe
public loc_407d01
.text segment byte public use32 'CODE'
_ZN10CStreaming21GetDefaultCopCarModelEj:
mov al, byte ptr ds:[bCopBikeLoaded]
test al, al
mov ecx, dword ptr ds:[_ZN9CTheZones11m_CurrLevelE]
push ebx
push esi
mov esi, dword ptr [esp + 0Ch]
mov bl, 1
je short loc_407c8d
test esi, esi
jne short loc_407c8d
mov eax, dword ptr ds:[_copBikerModel]
lea eax, [eax + eax*4]
cmp byte ptr [eax*4 + unk_8e4cd0], bl
jne short loc_407c8d
mov eax, dword ptr ds:[_copBikeModel]
lea edx, [eax + eax*4]
cmp byte ptr [edx*4 + unk_8e4cd0], bl
je short loc_407cfe
loc_407c8d:
mov eax, dword ptr [ecx*4 + _copCarModelByTown]
mov ecx, dword ptr [ecx*4 + _copModelByTown]
lea ecx, [ecx + ecx*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], bl
jne short loc_407cb3
lea edx, [eax + eax*4]
cmp byte ptr [edx*4 + unk_8e4cd0], bl
je short loc_407cfe
loc_407cb3:
test esi, esi
mov edx, 5
je short loc_407cc1
mov edx, 4
loc_407cc1:
xor eax, eax
test edx, edx
jle short loc_407cfb
jmp short loc_407cd0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_407cd0:
mov ecx, dword ptr [eax*4 + _copModelByTown]
lea ecx, [ecx + ecx*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], bl
jne short loc_407cf6
mov ecx, dword ptr [eax*4 + _copCarModelByTown]
lea ecx, [ecx + ecx*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], bl
je short loc_407d01
loc_407cf6:
inc eax
cmp eax, edx
jl short loc_407cd0
loc_407cfb:
or eax, 0FFFFFFFFh
loc_407cfe:
pop esi
pop ebx
ret
loc_407d01:
mov eax, dword ptr [eax*4 + _copCarModelByTown]
pop esi
pop ebx
ret
db 090h,090h,090h,090h,090h
.text ends
end
