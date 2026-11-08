.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern aStdBonePosisions:byte
public _ZN4CPed15GetBonePositionER5RwV3djb
public loc_5e42a9
public loc_5e42e6
public loc_5e4327
public loc_5e4347
.text segment byte public use32 'CODE'
_ZN4CPed15GetBonePositionER5RwV3djb:
mov al, byte ptr [esp + 0Ch]
sub esp, 0Ch
push esi
mov esi, ecx
test al, al
mov eax, dword ptr [esi + 0474h]
push edi
je short loc_5e42e6
mov edi, 0400h
db 085h,0C7h ; test edi, eax
jne short loc_5e42a9
call near ptr _ZN7CEntity13UpdateRpHAnimEv
or dword ptr [esi + 0474h], edi
loc_5e42a9:
mov ecx, dword ptr [esi + 018h]
push ecx
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov edi, eax
add esp, 4
test edi, edi
jne near ptr loc_5e4347
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5e4327
mov ecx, dword ptr [eax + 030h]
mov edx, dword ptr [esp + 018h]
add eax, 030h
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [edx + 8], eax
pop esi
add esp, 0Ch
ret 0Ch
loc_5e42e6:
test ah, 4
jne short loc_5e42a9
mov eax, dword ptr [esp + 01Ch]
mov esi, dword ptr [esi + 014h]
lea eax, [eax + eax*2]
lea ecx, [eax*4 + aStdBonePosisions]
push ecx
lea edx, [esp + 0Ch]
push esi
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
add esp, 0Ch
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [ecx + 8], eax
pop esi
add esp, 0Ch
ret 0Ch
loc_5e4327:
mov ecx, dword ptr [esi + 4]
mov edx, dword ptr [esp + 018h]
lea eax, [esi + 4]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [edx + 8], eax
pop esi
add esp, 0Ch
ret 0Ch
loc_5e4347:
mov ecx, dword ptr [esp + 01Ch]
push ecx
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push edi
mov esi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
mov edx, dword ptr [esp + 024h]
shl esi, 6
add eax, esi
add esp, 0Ch
add eax, 030h
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [edx + 8], eax
pop esi
add esp, 0Ch
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
