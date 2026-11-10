.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CdStreamReadiPvjj:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern unk_8e4ae0:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming19ms_bLoadingBigModelE:byte
extern _ZN10CStreaming19ms_pStreamingBufferE:byte
extern _ZN10CStreaming21ms_numModelsRequestedE:byte
extern _ZN10CStreaming22ms_streamingBufferSizeE:byte
extern _ZN12CCutsceneMgr21ms_cutsceneProcessingE:byte
extern _ZN14CStreamingInfo14RemoveFromListEv:near
extern _getLastStreamHandle:near
extern _ZN10CStreaming10ms_channelE:byte
extern sub_407ad0:near
extern sub_408e20:near
extern sub_409a90:near
extern unk_8e4904:byte
extern unk_8e4aa0:byte
extern unk_8e4ae4:byte
extern unk_8e4ae8:byte
extern unk_8e4aec:byte
extern unk_8e4af0:byte
extern unk_8e4b78:byte
extern unk_8e4ba0:byte
extern unk_8e4cc4:byte
extern unk_8e4cc6:byte
extern unk_8e4cc7:byte
extern unk_8e4cc8:byte
extern unk_8e4ccc:byte
extern unk_8e4cd0:byte
extern unk_8e4d5c:byte
extern unk_9654c4:byte
public _ZN10CStreaming18RequestModelStreamEi
public loc_40cbe8
public loc_40cc0b
public loc_40cc32
public loc_40cc68
public loc_40cc6c
public loc_40cc9a
public loc_40ccd5
public loc_40ccff
public loc_40cd10
public loc_40cd40
public loc_40cd56
public loc_40cd7c
public loc_40cd93
public loc_40cdb2
public loc_40cddb
public loc_40ce07
public loc_40ce1d
public loc_40ce59
public loc_40ce83
public loc_40ce95
public loc_40ce9c
public loc_40cea1
public loc_40ced7
public loc_40cef2
public loc_40cef8
public loc_40cf1d
public loc_40cf77
public loc_40cf79
.text segment byte public use32 'CODE'
_ZN10CStreaming18RequestModelStreamEi:
sub esp, 058h
push ebp
xor ebp, ebp
push esi
mov dword ptr [esp + 014h], ebp
call near ptr _getLastStreamHandle
push 1
push eax
mov byte ptr [esp + 013h], 0
mov byte ptr [esp + 012h], 0
call near ptr sub_408e20
mov esi, eax
add esp, 8
cmp esi, -1
je near ptr loc_40cf79
push ebx
push edi
lea edi, [esi + esi*4]
shl edi, 2
mov al, byte ptr [edi + unk_8e4cc6]
mov bl, 0Eh
db 084h,0C3h ; test bl, al
jne near ptr loc_40cc9a
loc_40cbe8:
cmp esi, 04E20h
jl short loc_40cc0b
cmp esi, 061A8h
jge short loc_40cc0b
lea eax, [esi - 04E20h]
push eax
call near ptr sub_409a90
add esp, 4
test al, al
je short loc_40cc32
loc_40cc0b:
cmp esi, 063E7h
jl near ptr loc_40cc9a
cmp esi, 0649Bh
jge short loc_40cc9a
lea ecx, [esi - 063E7h]
push ecx
call near ptr sub_407ad0
add esp, 4
test al, al
jne short loc_40cc9a
loc_40cc32:
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
mov ecx, dword ptr [edi + unk_8e4ccc]
add esp, 4
cmp ecx, ebp
je short loc_40cc68
movzx eax, byte ptr [edi + unk_8e4cc7]
lea edx, [eax + eax*2]
shl edx, 4
mov eax, dword ptr [edx + unk_8e4904]
add eax, dword ptr [edi + unk_8e4cc8]
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 014h], ecx
jmp short loc_40cc6c
loc_40cc68:
mov eax, dword ptr [esp + 020h]
loc_40cc6c:
mov ecx, dword ptr [esp + 014h]
add eax, ecx
push 1
push eax
call near ptr sub_408e20
mov esi, eax
add esp, 8
cmp esi, -1
je near ptr loc_40cf77
lea edi, [esi + esi*4]
shl edi, 2
test byte ptr [edi + unk_8e4cc6], bl
je near ptr loc_40cbe8
loc_40cc9a:
cmp esi, -1
je near ptr loc_40cf77
lea eax, [esi + esi*4]
mov edx, dword ptr [eax*4 + unk_8e4ccc]
cmp edx, ebp
lea eax, [eax*4 + _ZN10CStreaming16ms_aInfoForModelE]
je short loc_40ccd5
movzx ecx, byte ptr [eax + 7]
mov edi, dword ptr [eax + 8]
lea ecx, [ecx + ecx*2]
shl ecx, 4
mov ecx, dword ptr [ecx + unk_8e4904]
add ecx, edi
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 014h], edx
loc_40ccd5:
mov edx, dword ptr [esp + 014h]
cmp edx, dword ptr ds:[_ZN10CStreaming22ms_streamingBufferSizeE]
jbe short loc_40ccff
cmp dword ptr [esp + 06Ch], 1
je near ptr loc_40cf77
cmp dword ptr ds:[unk_8e4b78], ebp
jne near ptr loc_40cf77
mov byte ptr ds:[_ZN10CStreaming19ms_bLoadingBigModelE], 1
loc_40ccff:
lea eax, [esp + 028h]
mov dword ptr [esp + 018h], ebp
mov dword ptr [esp + 024h], eax
jmp short loc_40cd10
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_40cd10:
cmp esi, -1
je near ptr loc_40cef8
lea ebx, [esi + esi*4]
shl ebx, 2
cmp byte ptr [ebx + unk_8e4cd0], 2
jne near ptr loc_40cef8
mov eax, dword ptr [ebx + unk_8e4ccc]
test eax, eax
lea ebp, [ebx + _ZN10CStreaming16ms_aInfoForModelE]
je short loc_40cd40
mov dword ptr [esp + 014h], eax
loc_40cd40:
mov eax, dword ptr ds:[unk_8e4ba0]
test eax, eax
je short loc_40cd56
test byte ptr [ebx + unk_8e4cc6], 010h
je near ptr loc_40cef8
loc_40cd56:
cmp esi, 04E20h
jge short loc_40cddb
mov al, byte ptr [esp + 013h]
test al, al
mov edi, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
je short loc_40cd7c
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 010h]
cmp al, 7
je near ptr loc_40cef8
loc_40cd7c:
mov al, byte ptr [esp + 012h]
test al, al
je short loc_40cd93
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 010h]
cmp al, 6
je near ptr loc_40cef8
loc_40cd93:
movsx eax, word ptr [edi + 0Ah]
add eax, 04E20h
lea ecx, [eax + eax*4]
mov al, byte ptr [ecx*4 + unk_8e4cd0]
cmp al, 1
je short loc_40cdb2
cmp al, 3
jne near ptr loc_40cef8
loc_40cdb2:
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 038h]
cmp eax, -1
je short loc_40ce1d
add eax, 063E7h
lea eax, [eax + eax*4]
mov al, byte ptr [eax*4 + unk_8e4cd0]
cmp al, 1
je short loc_40ce1d
cmp al, 3
jne near ptr loc_40cef8
jmp short loc_40ce1d
loc_40cddb:
cmp esi, 063E7h
jl short loc_40ce07
cmp esi, 0649Bh
jge short loc_40ce07
mov al, byte ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneProcessingE]
test al, al
jne near ptr loc_40cef8
cmp byte ptr ds:[unk_8e4d5c], 1
jne near ptr loc_40cef8
jmp short loc_40ce1d
loc_40ce07:
mov al, byte ptr [esp + 012h]
test al, al
je short loc_40ce1d
cmp dword ptr [esp + 014h], 0C8h
ja near ptr loc_40cef8
loc_40ce1d:
mov eax, dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 018h]
imul eax, eax, 026h
mov ecx, dword ptr [esp + 01Ch]
mov edi, dword ptr ds:[_ZN10CStreaming22ms_streamingBufferSizeE]
add eax, edx
shl eax, 2
mov dword ptr [eax + unk_8e4aa0], ecx
mov dword ptr [eax + _ZN10CStreaming10ms_channelE], esi
mov eax, dword ptr [esp + 014h]
add ecx, eax
cmp ecx, edi
mov dword ptr [esp + 01Ch], ecx
jle short loc_40ce59
test edx, edx
jg near ptr loc_40cef2
loc_40ce59:
mov ecx, dword ptr [esp + 024h]
mov dword ptr [ecx], esi
add ecx, 4
cmp esi, 04E20h
mov dword ptr [esp + 024h], ecx
jge short loc_40ce95
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp al, 7
jne short loc_40ce83
mov byte ptr [esp + 013h], 1
loc_40ce83:
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp al, 6
jne short loc_40cea1
jmp short loc_40ce9c
loc_40ce95:
cmp eax, 0C8h
jbe short loc_40cea1
loc_40ce9c:
mov byte ptr [esp + 012h], 1
loc_40cea1:
mov ecx, ebp
mov byte ptr [ebp + 010h], 3
call near ptr _ZN14CStreamingInfo14RemoveFromListEv
mov ecx, dword ptr ds:[_ZN10CStreaming21ms_numModelsRequestedE]
mov al, byte ptr [ebx + unk_8e4cc6]
dec ecx
test al, 010h
mov dword ptr ds:[_ZN10CStreaming21ms_numModelsRequestedE], ecx
je short loc_40ced7
mov cl, byte ptr [ebp + 6]
mov eax, dword ptr ds:[unk_8e4ba0]
and cl, 0EFh
dec eax
mov byte ptr [ebp + 6], cl
mov dword ptr ds:[unk_8e4ba0], eax
loc_40ced7:
mov eax, dword ptr [esp + 018h]
movsx esi, word ptr [ebx + unk_8e4cc4]
inc eax
cmp eax, 010h
mov dword ptr [esp + 018h], eax
jl near ptr loc_40cd10
jmp short loc_40cf1d
loc_40cef2:
sub ecx, eax
mov dword ptr [esp + 01Ch], ecx
loc_40cef8:
mov eax, dword ptr [esp + 018h]
cmp eax, 010h
jge short loc_40cf1d
mov edi, dword ptr [esp + 06Ch]
imul edi, edi, 026h
add edi, eax
mov ecx, 010h
sub ecx, eax
lea edi, [edi*4 + _ZN10CStreaming10ms_channelE]
or eax, 0FFFFFFFFh
rep stosd
loc_40cf1d:
mov edi, dword ptr [esp + 01Ch]
mov esi, dword ptr [esp + 06Ch]
mov ebx, dword ptr [esp + 020h]
mov ecx, dword ptr [esi*4 + _ZN10CStreaming19ms_pStreamingBufferE]
push edi
push ebx
push ecx
push esi
call near ptr _Z12CdStreamReadiPvjj
mov eax, esi
imul eax, eax, 098h
xor ecx, ecx
mov dword ptr [eax + unk_8e4ae0], 1
mov dword ptr [eax + unk_8e4ae4], ecx
mov dword ptr [eax + unk_8e4aec], edi
mov dword ptr [eax + unk_8e4ae8], ebx
mov dword ptr [eax + unk_8e4af0], ecx
mov al, byte ptr ds:[unk_9654c4]
add esp, 010h
test al, al
je short loc_40cf77
mov byte ptr ds:[unk_9654c4], cl
loc_40cf77:
pop edi
pop ebx
loc_40cf79:
pop esi
pop ebp
add esp, 058h
ret
db 090h
.text ends
end
