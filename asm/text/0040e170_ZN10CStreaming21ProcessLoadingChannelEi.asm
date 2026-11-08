.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z17CdStreamGetStatusi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming10ms_channelE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12MakeSpaceForEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming13RetryLoadFileEi:near
extern _ZN10CStreaming15ms_channelErrorE:byte
extern _ZN10CStreaming17ms_vehiclesLoadedE:byte
extern _ZN10CStreaming19RemoveLoadedVehicleEv:near
extern _ZN10CStreaming19ms_bLoadingBigModelE:byte
extern _ZN10CStreaming19ms_pStreamingBufferE:byte
extern _ZN10CStreaming21ConvertBufferToObjectEPcii:near
extern _ZN10CStreaming24desiredNumVehiclesLoadedE:byte
extern _ZN15CLoadedCarGroup12CountMembersEv:near
extern _getTexDictionaryUsageCount:near
extern _streamingRequestsList:byte
extern sub_408cb0:near
extern sub_40c180:near
extern unk_8e4aa0:byte
extern unk_8e4af4:byte
extern unk_8e4af8:byte
extern unk_8e4cc6:byte
extern unk_8e4ccc:byte
extern unk_8e4cd0:byte
public _ZN10CStreaming21ProcessLoadingChannelEi
public loc_40e1d5
public loc_40e1e0
public loc_40e26f
public loc_40e28f
public loc_40e293
public loc_40e2a3
public loc_40e2af
public loc_40e2f8
public loc_40e2fe
public loc_40e314
public loc_40e33c
public loc_40e345
public loc_40e38a
.text segment byte public use32 'CODE'
_ZN10CStreaming21ProcessLoadingChannelEi:
sub esp, 8
push esi
mov esi, dword ptr [esp + 010h]
push esi
call near ptr _Z17CdStreamGetStatusi
xor ecx, ecx
add esp, 4
cmp eax, ecx
jne near ptr loc_40e345
push ebp
mov ebp, esi
imul ebp, ebp, 098h
cmp dword ptr [ebp + _ZN10CStreaming10ms_channelE], 2
push edi
mov dword ptr [ebp + _ZN10CStreaming10ms_channelE], ecx
jne short loc_40e1d5
mov ecx, dword ptr [ebp + unk_8e4aa0]
mov eax, dword ptr [ebp + _streamingRequestsList]
mov edi, dword ptr [esi*4 + _ZN10CStreaming19ms_pStreamingBufferE]
shl ecx, 0Bh
push eax
add ecx, edi
push ecx
call near ptr sub_408cb0
add esp, 8
mov dword ptr [ebp + _streamingRequestsList], 0FFFFFFFFh
jmp near ptr loc_40e314
loc_40e1d5:
push ebx
mov dword ptr [esp + 010h], ecx
lea ebx, [ebp + _streamingRequestsList]
loc_40e1e0:
mov esi, dword ptr [ebx]
cmp esi, -1
je near ptr loc_40e2fe
lea edi, [esi + esi*4]
shl edi, 2
cmp esi, 04E20h
mov eax, dword ptr [edi + unk_8e4ccc]
mov dword ptr [esp + 014h], eax
jge near ptr loc_40e293
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp al, 6
jne short loc_40e28f
mov ecx, offset _ZN10CStreaming17ms_vehiclesLoadedE
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
cmp eax, dword ptr ds:[_ZN10CStreaming24desiredNumVehiclesLoadedE]
jl short loc_40e28f
call near ptr _ZN10CStreaming19RemoveLoadedVehicleEv
test al, al
jne short loc_40e28f
test byte ptr [edi + unk_8e4cc6], 6
jne short loc_40e28f
mov eax, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx ecx, word ptr [eax + 0Ah]
push esi
mov dword ptr [esp + 018h], ecx
call near ptr _ZN10CStreaming11RemoveModelEi
mov al, byte ptr [edi + unk_8e4cc6]
add esp, 4
test al, 6
je short loc_40e26f
movzx edx, al
push edx
push esi
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
jmp near ptr loc_40e2fe
loc_40e26f:
mov esi, dword ptr [esp + 014h]
push esi
call near ptr _getTexDictionaryUsageCount
add esp, 4
test eax, eax
jne near ptr loc_40e2fe
push esi
call near ptr sub_40c180
add esp, 4
jmp short loc_40e2fe
loc_40e28f:
mov eax, dword ptr [esp + 014h]
loc_40e293:
cmp esi, 062A7h
jl short loc_40e2a3
cmp esi, 063A7h
jl short loc_40e2af
loc_40e2a3:
shl eax, 0Bh
push eax
call near ptr _ZN10CStreaming12MakeSpaceForEi
add esp, 4
loc_40e2af:
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [ebx + 040h]
mov edx, dword ptr [eax*4 + _ZN10CStreaming19ms_pStreamingBufferE]
push eax
shl ecx, 0Bh
add ecx, edx
push esi
push ecx
call near ptr _ZN10CStreaming21ConvertBufferToObjectEPcii
mov al, byte ptr [edi + unk_8e4cd0]
add esp, 0Ch
cmp al, 4
jne short loc_40e2f8
mov eax, dword ptr [esp + 010h]
test eax, eax
mov dword ptr [ebp + _ZN10CStreaming10ms_channelE], 2
mov edx, dword ptr [ebx + 040h]
mov dword ptr [ebp + unk_8e4aa0], edx
mov dword ptr [ebp + _streamingRequestsList], esi
je short loc_40e2fe
loc_40e2f8:
mov dword ptr [ebx], 0FFFFFFFFh
loc_40e2fe:
mov eax, dword ptr [esp + 010h]
inc eax
add ebx, 4
cmp eax, 010h
mov dword ptr [esp + 010h], eax
jl near ptr loc_40e1e0
pop ebx
loc_40e314:
mov al, byte ptr ds:[_ZN10CStreaming19ms_bLoadingBigModelE]
test al, al
je short loc_40e33c
cmp dword ptr [ebp + _ZN10CStreaming10ms_channelE], 2
je short loc_40e33c
mov ecx, 010h
or eax, 0FFFFFFFFh
mov edi, offset unk_8e4af8
mov byte ptr ds:[_ZN10CStreaming19ms_bLoadingBigModelE], 0
rep stosd
loc_40e33c:
pop edi
pop ebp
mov al, 1
pop esi
add esp, 8
ret
loc_40e345:
cmp eax, 0FFh
je short loc_40e38a
cmp eax, 0FAh
je short loc_40e38a
mov ecx, esi
imul ecx, ecx, 098h
mov dword ptr [ecx + unk_8e4af4], eax
cmp dword ptr ds:[_ZN10CStreaming15ms_channelErrorE], -1
mov dword ptr [ecx + _ZN10CStreaming10ms_channelE], 3
jne short loc_40e38a
push esi
mov dword ptr ds:[_ZN10CStreaming15ms_channelErrorE], esi
call near ptr _ZN10CStreaming13RetryLoadFileEi
add esp, 4
mov al, 1
pop esi
add esp, 8
ret
loc_40e38a:
xor al, al
pop esi
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
