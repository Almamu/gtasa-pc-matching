.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CStreaming__ms_memoryUsed:byte
extern _Z13RwStreamCloseP8RwStreamPv:near
extern _Z19_rwStreamInitializeP8RwStreami12RwStreamType18RwStreamAccessTypePKv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN14CBaseModelInfo9RemoveRefEv:near
extern _ZN9CTxdStore13SetCurrentTxdEiPKc:near
extern _ZN9CTxdStore6AddRefEi:near
extern _ifpRelease_0:near
extern _txdReleaseWithoutUnload:near
extern stream:byte
extern sub_408000:near
extern sub_537450:near
extern sub_731e40:near
extern unk_8e4cc6:byte
extern unk_8e4ccc:byte
extern unk_8e4cd0:byte
public sub_408cb0
public loc_408cdc
public loc_408ce4
public loc_408d4d
public loc_408d89
public loc_408db7
public loc_408dbb
public loc_408e0c
.text segment byte public use32 'CODE'
sub_408cb0:
sub esp, 8
push esi
mov esi, dword ptr [esp + 014h]
push edi
lea edi, [esi + esi*4]
shl edi, 2
cmp byte ptr [edi + unk_8e4cd0], 4
je short loc_408ce4
cmp esi, 04E20h
jge short loc_408cdc
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
call near ptr _ZN14CBaseModelInfo9RemoveRefEv
loc_408cdc:
pop edi
xor al, al
pop esi
add esp, 8
ret
loc_408ce4:
mov ecx, dword ptr [edi + unk_8e4ccc]
mov eax, dword ptr [esp + 014h]
push ebx
push ebp
lea edx, [esp + 010h]
push edx
push 1
push 3
shl ecx, 0Bh
push 0
push offset stream
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
call near ptr _Z19_rwStreamInitializeP8RwStreami12RwStreamType18RwStreamAccessTypePKv
add esp, 014h
cmp esi, 04E20h
mov ebp, eax
jge short loc_408d89
mov eax, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov dword ptr [esp + 020h], eax
movsx eax, word ptr [eax + 0Ah]
push eax
call near ptr _ZN9CTxdStore13SetCurrentTxdEiPKc
push esi
push ebp
call near ptr sub_537450
mov bl, al
add esp, 0Ch
test bl, bl
je short loc_408d4d
push esi
call near ptr sub_408000
add esp, 4
mov bl, al
loc_408d4d:
mov ecx, dword ptr [esp + 020h]
call near ptr _ZN14CBaseModelInfo9RemoveRefEv
mov ecx, dword ptr [esp + 020h]
movsx edx, word ptr [ecx + 0Ah]
push edx
call near ptr _txdReleaseWithoutUnload
mov ecx, dword ptr [esp + 024h]
mov eax, dword ptr [ecx]
add esp, 4
call dword ptr [eax + 038h]
cmp eax, -1
je short loc_408dbb
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [ecx]
call dword ptr [edx + 038h]
push eax
call near ptr _ifpRelease_0
add esp, 4
jmp short loc_408dbb
loc_408d89:
cmp esi, 061A8h
jge short loc_408db7
lea ebx, [esi - 04E20h]
push ebx
call near ptr _ZN9CTxdStore6AddRefEi
push ebp
push ebx
call near ptr sub_731e40
mov bl, al
lea eax, [esi - 04E20h]
push eax
call near ptr _txdReleaseWithoutUnload
add esp, 010h
jmp short loc_408dbb
loc_408db7:
mov bl, byte ptr [esp + 020h]
loc_408dbb:
lea eax, [esp + 010h]
push eax
push ebp
call near ptr _Z13RwStreamCloseP8RwStreamPv
mov ecx, dword ptr [edi + unk_8e4ccc]
mov edx, dword ptr ds:[CStreaming__ms_memoryUsed]
add esp, 8
shl ecx, 0Bh
add edx, ecx
pop ebp
test bl, bl
mov byte ptr [edi + unk_8e4cd0], 1
mov dword ptr ds:[CStreaming__ms_memoryUsed], edx
pop ebx
jne short loc_408e0c
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
movzx edx, byte ptr [edi + unk_8e4cc6]
push edx
push esi
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 0Ch
pop edi
xor al, al
pop esi
add esp, 8
ret
loc_408e0c:
pop edi
mov al, 1
pop esi
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
