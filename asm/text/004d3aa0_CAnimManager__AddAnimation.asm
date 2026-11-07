.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CAnimBlendAssocGroup__CopyAnimation:near
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern dummy_4CEB70:near
extern ClumpOffset:byte
extern sub_4ceb40:near
public CAnimManager__AddAnimation
public loc_4d3ae0
public loc_4d3af4
public loc_4d3afd
public loc_4d3b09
public loc_4d3b17
.text segment byte public use32 'CODE'
CAnimManager__AddAnimation:
mov eax, dword ptr [esp + 0Ch]
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
push esi
push edi
push eax
mov eax, dword ptr [esp + 014h]
lea ecx, [eax + eax*4]
lea ecx, [edx + ecx*4]
call near ptr CAnimBlendAssocGroup__CopyAnimation
mov ecx, dword ptr ds:[ClumpOffset]
mov esi, eax
mov dl, byte ptr [esi + 02Eh]
mov eax, dword ptr [esp + 0Ch]
mov edi, dword ptr [ecx + eax*1]
shr dl, 5
test dl, 1
je short loc_4d3af4
mov eax, dword ptr [edi]
test eax, eax
je short loc_4d3af4
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_4d3ae0:
mov dl, byte ptr [eax + 02Ah]
lea ecx, [eax - 4]
shr dl, 5
test dl, 1
jne short loc_4d3b17
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d3ae0
loc_4d3af4:
mov ecx, esi
push 0
call near ptr dummy_4CEB70
loc_4d3afd:
mov ecx, dword ptr [edi]
test ecx, ecx
lea eax, [esi + 4]
je short loc_4d3b09
mov dword ptr [ecx + 4], eax
loc_4d3b09:
mov ecx, dword ptr [edi]
mov dword ptr [eax + 4], edi
mov dword ptr [eax], ecx
mov dword ptr [edi], eax
pop edi
mov eax, esi
pop esi
ret
loc_4d3b17:
test eax, eax
je short loc_4d3af4
push ecx
mov ecx, esi
call near ptr sub_4ceb40
or byte ptr [esi + 02Eh], 1
jmp short loc_4d3afd
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
