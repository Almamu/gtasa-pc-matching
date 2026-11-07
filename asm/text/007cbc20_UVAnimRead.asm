.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpUVAnimMaterialGlobals:byte
extern _RtAnimAnimationDestroy:near
extern _RtAnimAnimationGetNumNodes:near
extern _RtAnimInterpolatorCreate:near
extern _RtDictFindNamedEntry:near
extern _RtDictSchemaGetCurrentDict:near
extern _RwEngineInstance:byte
extern _RwStreamReadInt32:near
extern _UVAnimRead_internal:near
extern _Z12RwStreamReadP8RwStreamPvj:near
extern _Z17RwStreamFindChunkP8RwStreamjPjS1_:near
extern _Z32RtAnimInterpolatorSetCurrentAnimP18RtAnimInterpolatorP15RtAnimAnimation:near
extern __rpUVAnimCreateConsistantMatrices:near
extern __rpUVAnimDictSchema:byte
extern unk_c978f4:byte
public _UVAnimRead
public loc_7cbc70
public loc_7cbcc8
public loc_7cbccf
public loc_7cbcd4
public loc_7cbcde
public loc_7cbd16
public loc_7cbd3e
public loc_7cbd69
.text segment byte public use32 'CODE'
_UVAnimRead:
sub esp, 024h
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr ds:[_RpUVAnimMaterialGlobals]
push ebx
push ebp
mov ebp, dword ptr [esp + 030h]
push esi
push edi
push 0
push 0
lea ebx, [ecx + eax*1]
push 1
push ebp
mov dword ptr [esp + 020h], ebx
call near ptr _Z17RwStreamFindChunkP8RwStreamjPjS1_
add esp, 010h
test eax, eax
je near ptr loc_7cbd69
lea edx, [esp + 040h]
push 4
push edx
push ebp
call near ptr _RwStreamReadInt32
add esp, 0Ch
test eax, eax
je near ptr loc_7cbd69
xor edi, edi
add ebx, 8
loc_7cbc70:
mov eax, 1
mov ecx, edi
shl eax, cl
test dword ptr [esp + 040h], eax
je near ptr loc_7cbd16
lea ecx, [esp + 014h]
push 020h
push ecx
push ebp
call near ptr _Z12RwStreamReadP8RwStreamPvj
add esp, 0Ch
test eax, eax
je near ptr loc_7cbd69
push offset __rpUVAnimDictSchema
call near ptr _RtDictSchemaGetCurrentDict
add esp, 4
test eax, eax
je short loc_7cbccf
lea edx, [esp + 014h]
push edx
push eax
call near ptr _RtDictFindNamedEntry
mov esi, eax
add esp, 8
test esi, esi
je short loc_7cbcc8
mov eax, dword ptr [esi + 014h]
inc dword ptr [eax + 040h]
jmp short loc_7cbcde
loc_7cbcc8:
lea eax, [esp + 014h]
push eax
jmp short loc_7cbcd4
loc_7cbccf:
lea ecx, [esp + 014h]
push ecx
loc_7cbcd4:
call near ptr _UVAnimRead_internal
add esp, 4
mov esi, eax
loc_7cbcde:
test esi, esi
je near ptr loc_7cbd69
test ebp, ebp
je short loc_7cbd69
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 4]
push eax
push esi
call near ptr _RtAnimAnimationGetNumNodes
add esp, 4
push eax
call near ptr _RtAnimInterpolatorCreate
add esp, 8
mov dword ptr [ebx], eax
test eax, eax
je short loc_7cbd3e
push esi
push eax
call near ptr _Z32RtAnimInterpolatorSetCurrentAnimP18RtAnimInterpolatorP15RtAnimAnimation
add esp, 8
test eax, eax
je short loc_7cbd3e
loc_7cbd16:
inc edi
add ebx, 4
cmp edi, 8
jb near ptr loc_7cbc70
mov ecx, dword ptr [esp + 010h]
push ecx
call near ptr __rpUVAnimCreateConsistantMatrices
add esp, 4
neg eax
sbb eax, eax
pop edi
and eax, ebp
pop esi
pop ebp
pop ebx
add esp, 024h
ret
loc_7cbd3e:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 040h]
dec ecx
mov dword ptr [eax + 040h], ecx
jne short loc_7cbd69
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr ds:[unk_c978f4]
mov eax, dword ptr ds:[_RwEngineInstance]
push ecx
push edx
call dword ptr [eax + 0148h]
push esi
call near ptr _RtAnimAnimationDestroy
add esp, 0Ch
loc_7cbd69:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 024h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
