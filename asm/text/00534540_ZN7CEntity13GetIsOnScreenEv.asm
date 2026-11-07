.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z:near
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public _ZN7CEntity13GetIsOnScreenEv
public loc_53459b
public loc_5345be
.text segment byte public use32 'CODE'
_ZN7CEntity13GetIsOnScreenEv:
sub esp, 010h
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
add edx, 018h
push edx
lea eax, [esp + 0Ch]
push eax
mov ecx, esi
call near ptr ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [eax + 024h]
push offset unk_b6fa74
mov esi, ecx
push esi
lea edx, [esp + 010h]
mov dword ptr [esp + 0Ch], ecx
push edx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je short loc_53459b
mov al, 1
pop esi
add esp, 010h
ret
loc_53459b:
mov al, byte ptr ds:[unk_b6f998]
test al, al
je short loc_5345be
push offset unk_b6fabc
push esi
lea eax, [esp + 010h]
push eax
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
pop esi
add esp, 010h
ret
loc_5345be:
xor al, al
pop esi
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
