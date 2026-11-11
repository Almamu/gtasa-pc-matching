.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13RwStreamWriteP8RwStreamPKvj:near
extern __rwPluginRegistryGetSize:near
extern __rwPluginRegistryWriteDataChunks:near
extern __rwStreamWriteVersionedChunkHeader:near
extern _lightTKList:byte
public _RpLightStreamWrite
public loc_751e6b
public loc_751e8c
public loc_751edc
.text segment byte public use32 'CODE'
_RpLightStreamWrite:
sub esp, 018h
push esi
mov esi, dword ptr [esp + 020h]
push edi
push esi
push offset _lightTKList
call near ptr __rwPluginRegistryGetSize
mov edi, dword ptr [esp + 030h]
add eax, 030h
push 0FFFFh
push 036003h
push eax
push 012h
push edi
call near ptr __rwStreamWriteVersionedChunkHeader
add esp, 01Ch
test eax, eax
jne short loc_751e6b
pop edi
pop esi
add esp, 018h
ret
loc_751e6b:
push 0FFFFh
push 036003h
push 018h
push 1
push edi
call near ptr __rwStreamWriteVersionedChunkHeader
add esp, 014h
test eax, eax
jne short loc_751e8c
pop edi
pop esi
add esp, 018h
ret
loc_751e8c:
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr [esi + 01Ch]
mov ecx, dword ptr [esi + 018h]
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esi + 020h]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 0Ch], ecx
mov ecx, dword ptr [esi + 028h]
xor edx, edx
mov dword ptr [esp + 014h], eax
mov dl, byte ptr [esi + 1]
xor eax, eax
mov al, byte ptr [esi + 2]
mov dword ptr [esp + 018h], ecx
shl edx, 010h
lea ecx, [esp + 8]
push 018h
or edx, eax
push ecx
push edi
mov dword ptr [esp + 028h], edx
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_751edc
pop edi
pop esi
add esp, 018h
ret
loc_751edc:
push esi
push edi
push offset _lightTKList
call near ptr __rwPluginRegistryWriteDataChunks
add esp, 0Ch
neg eax
sbb eax, eax
pop edi
and eax, esi
pop esi
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
