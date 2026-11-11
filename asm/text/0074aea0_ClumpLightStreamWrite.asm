.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpLightStreamWrite:near
extern _RwStreamWriteInt32:near
extern __rwFrameListFindFrame:near
extern __rwStreamWriteVersionedChunkHeader:near
public _ClumpLightStreamWrite
public loc_74af0b
.text segment byte public use32 'CODE'
_ClumpLightStreamWrite:
push esi
mov esi, dword ptr [esp + 0Ch]
push edi
mov edi, dword ptr [esp + 0Ch]
lea eax, [esp + 0Ch]
lea edx, [esi + 4]
mov ecx, dword ptr [edi + 4]
push eax
push ecx
push edx
call near ptr __rwFrameListFindFrame
add esp, 0Ch
test eax, eax
je short loc_74af0b
mov eax, dword ptr [esi]
push 0FFFFh
push 036003h
push 4
push 1
push eax
call near ptr __rwStreamWriteVersionedChunkHeader
add esp, 014h
test eax, eax
je short loc_74af0b
mov edx, dword ptr [esi]
lea ecx, [esp + 0Ch]
push 4
push ecx
push edx
call near ptr _RwStreamWriteInt32
add esp, 0Ch
test eax, eax
je short loc_74af0b
mov eax, dword ptr [esi]
push eax
push edi
call near ptr _RpLightStreamWrite
add esp, 8
test eax, eax
je short loc_74af0b
mov eax, edi
pop edi
pop esi
ret
loc_74af0b:
mov dword ptr [esi + 014h], 0
pop edi
xor eax, eax
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
