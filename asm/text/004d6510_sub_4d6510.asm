.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RpSkinGeometryGetSkin:near
extern _RpSkinGetNumBones:near
extern _Z14GetFirstAtomicP7RpClump:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern dummy_4D6500:near
extern ClumpOffset:byte
extern sub_4cf140:near
extern sub_4d5f50:near
extern sub_735360:near
public sub_4d6510
public loc_4d65a2
public loc_4d65f5
.text segment byte public use32 'CODE'
sub_4d6510:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 0314h
push ebx
push esi
mov ebx, eax
push edi
push ebx
call near ptr sub_4d5f50
mov eax, dword ptr ds:[ClumpOffset]
mov esi, dword ptr [eax + ebx*1]
push ebx
mov dword ptr [esp + 024h], esi
call near ptr _Z14GetFirstAtomicP7RpClump
mov ecx, dword ptr [eax + 018h]
push ecx
call near ptr RpSkinGeometryGetSkin
push eax
call near ptr _RpSkinGetNumBones
add esp, 010h
push eax
mov ecx, esi
mov dword ptr [esp + 01Ch], eax
call near ptr sub_4cf140
push ebx
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
lea edx, [esp + 024h]
mov esi, eax
push edx
xor eax, eax
mov dword ptr [esp + 028h], 0
mov ecx, 0BFh
lea edi, [esp + 02Ch]
push ebx
rep stosd
call near ptr sub_735360
mov edx, dword ptr [esp + 024h]
mov edi, dword ptr [esp + 028h]
mov eax, dword ptr [edi + 010h]
xor ecx, ecx
add esp, 0Ch
cmp edx, ecx
jle short loc_4d65f5
lea edx, [esp + 020h]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
add eax, 014h
loc_4d65a2:
mov edx, dword ptr [esi + 010h]
mov edi, dword ptr [esp + 010h]
mov edi, dword ptr [edi + edx*1]
mov edx, dword ptr [esi + 020h]
mov ebx, dword ptr [edx + 024h]
imul ebx, ecx
lea edx, [ebx + edx*1 + 04Ch]
mov dword ptr [eax - 4], edx
mov dword ptr [eax], edi
mov edi, dword ptr [esp + 014h]
mov ebx, dword ptr [edi]
lea edx, [eax - 010h]
mov dword ptr [edx], ebx
mov ebx, dword ptr [edi + 4]
mov dword ptr [edx + 4], ebx
mov edi, dword ptr [edi + 8]
mov ebx, dword ptr [esp + 014h]
mov dword ptr [edx + 8], edi
add dword ptr [esp + 010h], 010h
mov edx, dword ptr [esp + 018h]
inc ecx
add ebx, 0Ch
add eax, 018h
cmp ecx, edx
mov dword ptr [esp + 014h], ebx
jl short loc_4d65a2
mov edi, dword ptr [esp + 01Ch]
loc_4d65f5:
push 0
push offset dummy_4D6500
mov ecx, edi
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov edi, dword ptr [edi + 010h]
or byte ptr [edi], 8
pop edi
pop esi
pop ebx
mov esp, ebp
pop ebp
ret
.text ends
end
