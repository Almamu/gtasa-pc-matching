.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpUVAnimMaterialGlobals:byte
extern _RtAnimAnimationGetNumNodes:near
extern _RtAnimInterpolatorCreate:near
extern _RtAnimInterpolatorDestroy:near
extern _Z32RtAnimInterpolatorSetCurrentAnimP18RtAnimInterpolatorP15RtAnimAnimation:near
extern __rpUVAnimCreateConsistantMatrices:near
public _RpMaterialSetUVAnim
public loc_7cc3ed
public loc_7cc415
.text segment byte public use32 'CODE'
_RpMaterialSetUVAnim:
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 014h]
mov ebx, dword ptr [esp + 010h]
mov eax, dword ptr ds:[_RpUVAnimMaterialGlobals]
mov ecx, dword ptr [esi]
mov ebp, dword ptr [esp + 018h]
push edi
lea edi, [eax + ebx*1]
mov edx, dword ptr [ecx + 4]
push edx
push esi
call near ptr _RtAnimAnimationGetNumNodes
add esp, 4
push eax
call near ptr _RtAnimInterpolatorCreate
add esp, 8
mov dword ptr [edi + ebp*4 + 8], eax
test eax, eax
jne short loc_7cc3ed
pop edi
pop esi
pop ebp
pop ebx
ret
loc_7cc3ed:
push esi
push eax
call near ptr _Z32RtAnimInterpolatorSetCurrentAnimP18RtAnimInterpolatorP15RtAnimAnimation
push edi
call near ptr __rpUVAnimCreateConsistantMatrices
add esp, 0Ch
test eax, eax
jne short loc_7cc415
mov eax, dword ptr [edi + ebp*4 + 8]
push eax
call near ptr _RtAnimInterpolatorDestroy
add esp, 4
xor eax, eax
pop edi
pop esi
pop ebp
pop ebx
ret
loc_7cc415:
mov esi, dword ptr [esi + 014h]
pop edi
mov eax, dword ptr [esi + 040h]
inc eax
mov dword ptr [esi + 040h], eax
pop esi
mov eax, ebx
pop ebp
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
