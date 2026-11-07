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
public sub_4d3b30
public loc_4d3b7c
public loc_4d3b85
public loc_4d3b91
.text segment byte public use32 'CODE'
sub_4d3b30:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
push esi
push edi
push eax
mov eax, dword ptr [esp + 018h]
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
je short loc_4d3b7c
mov eax, dword ptr [esp + 010h]
test eax, eax
je short loc_4d3b7c
push eax
mov ecx, esi
call near ptr sub_4ceb40
or byte ptr [esi + 02Eh], 1
jmp short loc_4d3b85
loc_4d3b7c:
push 0
mov ecx, esi
call near ptr dummy_4CEB70
loc_4d3b85:
mov ecx, dword ptr [edi]
test ecx, ecx
lea eax, [esi + 4]
je short loc_4d3b91
mov dword ptr [ecx + 4], eax
loc_4d3b91:
mov ecx, dword ptr [edi]
mov dword ptr [eax + 4], edi
mov dword ptr [eax], ecx
mov dword ptr [edi], eax
pop edi
mov eax, esi
pop esi
ret
db 090h
.text ends
end
