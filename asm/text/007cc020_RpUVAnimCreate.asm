.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RtAnimAnimationCreate:near
extern _RwEngineInstance:byte
extern __rpUVAnimLinearInterpolatorInfo:byte
extern __rpUVAnimParamInterpolatorInfo:byte
extern strncpy:near
extern unk_c978f4:byte
public _RpUVAnimCreate
public loc_7cc039
public loc_7cc03f
public loc_7cc07e
public loc_7cc0b2
.text segment byte public use32 'CODE'
_RpUVAnimCreate:
mov eax, dword ptr [esp + 018h]
push ebp
sub eax, 0
je short loc_7cc039
dec eax
jne near ptr loc_7cc0b2
mov edx, dword ptr ds:[__rpUVAnimParamInterpolatorInfo]
jmp short loc_7cc03f
loc_7cc039:
mov edx, dword ptr ds:[__rpUVAnimLinearInterpolatorInfo]
loc_7cc03f:
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 010h]
push eax
push 0
push ecx
push edx
call near ptr _RtAnimAnimationCreate
mov ebp, eax
add esp, 010h
test ebp, ebp
je short loc_7cc0b2
mov eax, dword ptr ds:[unk_c978f4]
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebx
push 030135h
push eax
call dword ptr [ecx + 0144h]
mov ebx, eax
add esp, 8
test ebx, ebx
jne short loc_7cc07e
pop ebx
pop ebp
ret
loc_7cc07e:
mov edx, dword ptr [esp + 0Ch]
push esi
push edi
push 020h
push edx
push ebx
call near ptr strncpy
mov ecx, dword ptr [esp + 024h]
mov esi, dword ptr [esp + 030h]
lea edi, [ebx + 020h]
add esp, 0Ch
mov byte ptr [ebx + 01Fh], 0
mov eax, ebp
rep movsd
mov dword ptr [ebx + 040h], 1
pop edi
mov dword ptr [ebp + 014h], ebx
pop esi
pop ebx
pop ebp
ret
loc_7cc0b2:
xor eax, eax
pop ebp
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
