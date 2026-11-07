.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpUVAnimMaterialGlobals:byte
public _UVAnimCopy
public loc_7cbb56
public loc_7cbb64
.text segment byte public use32 'CODE'
_UVAnimCopy:
mov ecx, dword ptr ds:[_RpUVAnimMaterialGlobals]
mov eax, dword ptr [esp + 4]
push esi
mov esi, dword ptr [esp + 0Ch]
lea edx, [ecx + eax*1]
push edi
add esi, ecx
mov ecx, 0Ah
mov edi, edx
add edx, 8
rep movsd
mov esi, 8
loc_7cbb56:
mov ecx, dword ptr [edx]
test ecx, ecx
je short loc_7cbb64
mov ecx, dword ptr [ecx]
mov ecx, dword ptr [ecx + 014h]
inc dword ptr [ecx + 040h]
loc_7cbb64:
add edx, 4
dec esi
jne short loc_7cbb56
pop edi
pop esi
ret
db 090h,090h,090h
.text ends
end
