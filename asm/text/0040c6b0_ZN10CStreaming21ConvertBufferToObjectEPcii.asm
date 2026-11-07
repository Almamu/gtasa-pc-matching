.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CStreaming__ms_memoryUsed:byte
extern ThePaths:byte
extern _RtDictDestroy:near
extern _RtDictSchemaSetCurrentDict:near
extern _RtDictSchemaStreamReadDict:near
extern _RwStreamReadChunkHeaderInfo:near
extern _Z13RwStreamCloseP8RwStreamPv:near
extern _Z19_rwStreamInitializeP8RwStreami12RwStreamType18RwStreamAccessTypePKv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming19ms_bLoadingBigModelE:byte
extern _ZN11CFileLoader13LoadClumpFileEP8RwStreamj:near
extern _ZN11CFileLoader14LoadAtomicFileEP8RwStreamj:near
extern _ZN11CTheScripts15StreamedScriptsE:byte
extern _ZN12CAnimManager12LoadAnimFileEP8RwStreambPA32_Kc:near
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN14CStreamingInfo9AddToListEPS_:near
extern _ZN16CStreamedScripts18LoadStreamedScriptEP8RwStreami:near
extern _ZN17CVehicleRecording4LoadEP8RwStreamii:near
extern _ZN9CColStore7LoadColEiPhi:near
extern _ZN9CIplStore7LoadIplEiPhi:near
extern _ZN9CPathFind16LoadPathFindDataEP8RwStreami:near
extern _ZN9CTxdStore11ms_pTxdPoolE:byte
extern _ZN9CTxdStore13SetCurrentTxdEiPKc:near
extern _ZN9CTxdStore6AddRefEi:near
extern __rpUVAnimDictSchema:byte
extern _getTexDictionary:near
extern _ifpRelease_0:near
extern _txdReadFromStream:near
extern _ZN9CTxdStore7LoadTxdEiP8RwStream:near
extern _txdReleaseWithoutUnload:near
extern stream:byte
extern sub_407ad0:near
extern sub_408000:near
extern sub_409a90:near
extern sub_4d3cc0:near
extern unk_8e4c60:byte
extern unk_8e4cc6:byte
extern unk_8e4ccc:byte
extern unk_8e4cd0:byte
extern unk_b5d4b0:byte
public _ZN10CStreaming21ConvertBufferToObjectEPcii
public loc_40c728
public loc_40c730
public loc_40c753
public loc_40c76e
public loc_40c7c4
public loc_40c805
public loc_40c81b
public loc_40c843
public loc_40c864
public loc_40c870
public loc_40c89c
public loc_40c8c5
public loc_40c8ce
public loc_40c8e4
public loc_40c918
public loc_40c938
public loc_40c940
public loc_40c948
public loc_40c974
public loc_40c999
public loc_40c9c5
public loc_40ca16
public loc_40ca35
public loc_40ca77
public loc_40ca8b
public loc_40caa6
public loc_40cab8
public loc_40cabc
public loc_40cb10
public loc_40cb29
public loc_40cb41
public loc_40cb49
public loc_40cb5e
public loc_40cb63
public loc_40cb88
.text segment byte public use32 'CODE'
_ZN10CStreaming21ConvertBufferToObjectEPcii:
sub esp, 020h
mov ecx, dword ptr [esp + 024h]
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 034h]
push edi
lea edx, [esp + 014h]
push edx
lea ebx, [esi + esi*4]
push 1
shl ebx, 2
mov eax, dword ptr [ebx + unk_8e4ccc]
push 3
shl eax, 0Bh
mov ebp, eax
push 0
push offset stream
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], ebp
call near ptr _Z19_rwStreamInitializeP8RwStreami12RwStreamType18RwStreamAccessTypePKv
add esp, 014h
cmp esi, 04E20h
mov edi, eax
jge near ptr loc_40c89c
mov ebp, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 038h]
movsx ecx, word ptr [ebp + 0Ah]
mov edx, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [edx + 4]
test byte ptr [ecx + eax*1], 080h
je short loc_40c728
xor eax, eax
jmp short loc_40c730
loc_40c728:
mov edx, dword ptr [edx]
lea eax, [ecx + ecx*2]
lea eax, [edx + eax*4]
loc_40c730:
cmp dword ptr [eax], 0
je near ptr loc_40c999
mov eax, dword ptr [esp + 038h]
cmp eax, -1
je short loc_40c753
shl eax, 5
mov dl, byte ptr [eax + unk_b5d4b0]
test dl, dl
je near ptr loc_40c999
loc_40c753:
push ecx
call near ptr _ZN9CTxdStore6AddRefEi
mov eax, dword ptr [esp + 03Ch]
add esp, 4
cmp eax, -1
je short loc_40c76e
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
add esp, 4
loc_40c76e:
movsx eax, word ptr [ebp + 0Ah]
push eax
call near ptr _ZN9CTxdStore13SetCurrentTxdEiPKc
mov edx, dword ptr [ebp]
add esp, 4
mov ecx, ebp
call dword ptr [edx + 024h]
cmp eax, 1
jne short loc_40c805
lea eax, [esp + 01Ch]
push eax
push edi
mov dword ptr [esp + 018h], 0
call near ptr _RwStreamReadChunkHeaderInfo
mov eax, dword ptr [esp + 024h]
add esp, 8
cmp eax, 02Bh
jne short loc_40c7c4
push edi
push offset __rpUVAnimDictSchema
call near ptr _RtDictSchemaStreamReadDict
push eax
push offset __rpUVAnimDictSchema
mov dword ptr [esp + 020h], eax
call near ptr _RtDictSchemaSetCurrentDict
add esp, 010h
loc_40c7c4:
lea ecx, [esp + 014h]
push ecx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
lea edx, [esp + 01Ch]
push edx
push 1
push 3
push 0
push offset stream
call near ptr _Z19_rwStreamInitializeP8RwStreami12RwStreamType18RwStreamAccessTypePKv
push esi
push eax
call near ptr _ZN11CFileLoader14LoadAtomicFileEP8RwStreamj
mov byte ptr [esp + 058h], al
mov eax, dword ptr [esp + 034h]
add esp, 024h
test eax, eax
je short loc_40c81b
push eax
call near ptr _RtDictDestroy
add esp, 4
jmp short loc_40c81b
loc_40c805:
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 010h]
push esi
push edi
call near ptr _ZN11CFileLoader13LoadClumpFileEP8RwStreamj
add esp, 8
mov byte ptr [esp + 034h], al
loc_40c81b:
cmp byte ptr [ebx + unk_8e4cd0], 4
je short loc_40c864
movsx ecx, word ptr [ebp + 0Ah]
push ecx
call near ptr _txdReleaseWithoutUnload
mov eax, dword ptr [esp + 03Ch]
add esp, 4
cmp eax, -1
je short loc_40c843
push eax
call near ptr _ifpRelease_0
add esp, 4
loc_40c843:
mov al, byte ptr [esp + 034h]
test al, al
je short loc_40c870
mov edx, dword ptr [ebp]
mov ecx, ebp
call dword ptr [edx + 010h]
cmp al, 6
jne short loc_40c864
push esi
call near ptr sub_408000
add esp, 4
mov byte ptr [esp + 034h], al
loc_40c864:
mov al, byte ptr [esp + 034h]
test al, al
jne near ptr loc_40cabc
loc_40c870:
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
movzx eax, byte ptr [ebx + unk_8e4cc6]
push eax
push esi
call near ptr _ZN10CStreaming12RequestModelEii
lea ecx, [esp + 020h]
push ecx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 014h
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40c89c:
cmp esi, 061A8h
jge near ptr loc_40c974
mov eax, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [ecx + esi*1 - 04E20h]
test dl, dl
lea ebp, [esi - 04E20h]
jns short loc_40c8c5
xor eax, eax
jmp short loc_40c8ce
loc_40c8c5:
mov eax, dword ptr [eax]
lea edx, [ebp + ebp*2]
lea eax, [eax + edx*4]
loc_40c8ce:
movsx eax, word ptr [eax + 6]
cmp eax, -1
je short loc_40c8e4
push eax
call near ptr _getTexDictionary
add esp, 4
test eax, eax
je short loc_40c948
loc_40c8e4:
test byte ptr [ebx + unk_8e4cc6], 0Eh
jne short loc_40c918
push ebp
call near ptr sub_409a90
add esp, 4
test al, al
jne short loc_40c918
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
lea eax, [esp + 018h]
push eax
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 0Ch
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40c918:
mov al, byte ptr ds:[_ZN10CStreaming19ms_bLoadingBigModelE]
test al, al
push edi
push ebp
je short loc_40c938
call near ptr _txdReadFromStream
add esp, 8
test al, al
je short loc_40c948
mov byte ptr [ebx + unk_8e4cd0], 4
jmp short loc_40c940
loc_40c938:
call near ptr _ZN9CTxdStore7LoadTxdEiP8RwStream
add esp, 8
loc_40c940:
test al, al
jne near ptr loc_40cab8
loc_40c948:
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
movzx ecx, byte ptr [ebx + unk_8e4cc6]
push ecx
push esi
call near ptr _ZN10CStreaming12RequestModelEii
lea edx, [esp + 020h]
push edx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 014h
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40c974:
cmp esi, 062A7h
jge short loc_40c9c5
mov eax, dword ptr [esp + 034h]
push ebp
push eax
lea ecx, [esi - 061A8h]
push ecx
call near ptr _ZN9CColStore7LoadColEiPhi
add esp, 0Ch
test al, al
jne near ptr loc_40cab8
loc_40c999:
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
movzx edx, byte ptr [ebx + unk_8e4cc6]
push edx
push esi
call near ptr _ZN10CStreaming12RequestModelEii
lea eax, [esp + 020h]
push eax
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 014h
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40c9c5:
cmp esi, 063A7h
jge short loc_40ca16
mov ecx, dword ptr [esp + 034h]
push ebp
push ecx
lea edx, [esi - 062A7h]
push edx
call near ptr _ZN9CIplStore7LoadIplEiPhi
add esp, 0Ch
test al, al
jne near ptr loc_40cab8
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
movzx eax, byte ptr [ebx + unk_8e4cc6]
push eax
push esi
call near ptr _ZN10CStreaming12RequestModelEii
lea ecx, [esp + 020h]
push ecx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 014h
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40ca16:
cmp esi, 063E7h
jge short loc_40ca35
lea edx, [esi - 063A7h]
push edx
push edi
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind16LoadPathFindDataEP8RwStreami
jmp near ptr loc_40cab8
loc_40ca35:
cmp esi, 0649Bh
jge short loc_40ca8b
test byte ptr [ebx + unk_8e4cc6], 0Eh
jne short loc_40ca77
lea eax, [esi - 063E7h]
push eax
call near ptr sub_407ad0
add esp, 4
test al, al
jne short loc_40ca77
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
lea ecx, [esp + 018h]
push ecx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 0Ch
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret
loc_40ca77:
push 0
push 1
push edi
call near ptr _ZN12CAnimManager12LoadAnimFileEP8RwStreambPA32_Kc
add esp, 0Ch
call near ptr sub_4d3cc0
jmp short loc_40cab8
loc_40ca8b:
cmp esi, 06676h
jge short loc_40caa6
push ebp
lea edx, [esi - 0649Bh]
push edx
push edi
call near ptr _ZN17CVehicleRecording4LoadEP8RwStreamii
add esp, 0Ch
jmp short loc_40cab8
loc_40caa6:
lea eax, [esi - 06676h]
push eax
push edi
mov ecx, offset _ZN11CTheScripts15StreamedScriptsE
call near ptr _ZN16CStreamedScripts18LoadStreamedScriptEP8RwStreami
loc_40cab8:
mov ebp, dword ptr [esp + 034h]
loc_40cabc:
lea ecx, [esp + 014h]
push ecx
push edi
call near ptr _Z13RwStreamCloseP8RwStreamPv
add esp, 8
cmp esi, 04E20h
jge short loc_40cb29
mov edx, dword ptr [ebp]
mov ecx, ebp
call dword ptr [edx + 010h]
cmp al, 6
je near ptr loc_40cb63
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 010h]
cmp al, 7
je short loc_40cb63
mov edx, dword ptr [ebp]
mov ecx, ebp
call dword ptr [edx + 4]
test eax, eax
je short loc_40cb10
mov cl, byte ptr [ebx + unk_8e4cc6]
and cl, 024h
neg cl
sbb cl, cl
and ecx, 0FFh
mov byte ptr [eax + 0Ch], cl
loc_40cb10:
mov al, byte ptr [ebx + unk_8e4cc6]
test al, 6
lea ecx, [ebx + _ZN10CStreaming16ms_aInfoForModelE]
jne short loc_40cb63
mov edx, dword ptr ds:[unk_8e4c60]
push edx
jmp short loc_40cb5e
loc_40cb29:
cmp esi, 061A8h
jl short loc_40cb49
cmp esi, 063E7h
jl short loc_40cb41
cmp esi, 0649Bh
jl short loc_40cb49
loc_40cb41:
cmp esi, 06676h
jl short loc_40cb63
loc_40cb49:
test byte ptr [ebx + unk_8e4cc6], 6
jne short loc_40cb63
mov eax, dword ptr ds:[unk_8e4c60]
push eax
lea ecx, [ebx + _ZN10CStreaming16ms_aInfoForModelE]
loc_40cb5e:
call near ptr _ZN14CStreamingInfo9AddToListEPS_
loc_40cb63:
cmp byte ptr [ebx + unk_8e4cd0], 4
je short loc_40cb88
mov eax, dword ptr ds:[CStreaming__ms_memoryUsed]
mov byte ptr [ebx + unk_8e4cd0], 1
mov ecx, dword ptr [ebx + unk_8e4ccc]
shl ecx, 0Bh
add eax, ecx
mov dword ptr ds:[CStreaming__ms_memoryUsed], eax
loc_40cb88:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 020h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
