.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CdStreamReadiPvjj:near
extern _Z17CdStreamGetStatusi:near
extern _ZN10CMemoryMgr4FreeEPv:near
extern _ZN10CMemoryMgr6MallocEj:near
public _ZN13CAEBankLoader16readAudioStreamsEv
public loc_4dfe42
public loc_4dff50
public loc_4e001b
public loc_4e007f
public loc_4e0094
public loc_4e010f
public loc_4e013b
public loc_4e0140
public loc_4e0191
.text segment byte public use32 'CODE'
_ZN13CAEBankLoader16readAudioStreamsEv:
push ecx
push ebx
push ebp
push esi
mov ebp, ecx
push edi
mov dword ptr [esp + 010h], 0
lea ebx, [ebp + 03Eh]
loc_4dfe42:
mov eax, dword ptr [ebx - 6]
dec eax
je near ptr loc_4e010f
dec eax
je near ptr loc_4dff50
dec eax
jne near ptr loc_4e0191
movsx eax, word ptr [ebp + 066Ah]
push eax
call near ptr _Z17CdStreamGetStatusi
add esp, 4
test eax, eax
jne near ptr loc_4e0191
cmp word ptr [ebx + 2], -1
je near ptr loc_4e0191
mov edx, dword ptr [ebx - 01Ah]
mov edi, dword ptr [edx]
mov eax, dword ptr [ebp + 01Ch]
mov ecx, dword ptr [ebx - 012h]
mov esi, dword ptr [ebx - 0Eh]
add edi, eax
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
movsx ecx, word ptr [ebx]
mov edx, dword ptr [ebp]
imul ecx, ecx, 012D4h
mov ax, word ptr [ebx - 2]
mov word ptr [ecx + edx*1 + 010h], ax
movsx ecx, word ptr [ebx]
movsx eax, word ptr [ebx + 2]
imul ecx, ecx, 012D4h
lea edx, [eax + eax*2]
lea eax, [ecx + edx*4]
mov ecx, dword ptr [ebp]
xor esi, esi
mov dword ptr [eax + ecx*1 + 014h], esi
movsx eax, word ptr [ebx + 2]
inc eax
cdq
mov ecx, 0190h
idiv ecx
movsx eax, word ptr [ebx]
imul eax, eax, 012D4h
lea edx, [edx + edx*2]
lea ecx, [eax + edx*4]
mov edx, dword ptr [ebp]
mov eax, dword ptr [ebx - 012h]
mov dword ptr [ecx + edx*1 + 014h], eax
movsx ecx, word ptr [ebx]
mov dx, word ptr [ebx + 2]
mov word ptr [ebp + ecx*2 + 066Ch], dx
mov eax, dword ptr [ebx - 0Ah]
push eax
call near ptr _ZN10CMemoryMgr4FreeEPv
mov ecx, dword ptr [esp + 014h]
or eax, 0FFFFFFFFh
mov word ptr [ebx - 2], ax
mov word ptr [ebx], ax
mov word ptr [ebx + 2], ax
mov dword ptr [ebx - 0Ah], esi
mov dword ptr [ebx - 6], esi
movsx eax, word ptr [ebp + 0664h]
add esp, 4
dec word ptr [ebp + 0666h]
cmp eax, ecx
jne near ptr loc_4e0191
inc eax
cdq
mov ecx, 032h
idiv ecx
mov word ptr [ebp + 0664h], dx
jmp near ptr loc_4e0191
loc_4dff50:
movsx edx, word ptr [ebp + 066Ah]
push edx
call near ptr _Z17CdStreamGetStatusi
add esp, 4
test eax, eax
jne near ptr loc_4e0191
mov esi, dword ptr [ebx - 0Eh]
or eax, 0FFFFFFFFh
cmp word ptr [ebx + 2], ax
jne near ptr loc_4e001b
mov edx, dword ptr [ebx - 01Ah]
mov edi, dword ptr [edx]
mov edx, dword ptr [ebp + 01Ch]
mov ecx, dword ptr [ebx - 012h]
add edi, edx
mov edx, ecx
shr ecx, 2
add esi, 012C4h
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
movsx edx, word ptr [ebx]
mov esi, dword ptr [ebx - 0Eh]
imul edx, edx, 012D4h
mov edi, dword ptr [ebp]
lea edi, [edx + edi*1 + 014h]
add esi, 4
mov ecx, 04B0h
rep movsd
movsx ecx, word ptr [ebx]
mov edx, dword ptr [ebp]
imul ecx, ecx, 012D4h
mov si, word ptr [ebx - 2]
mov word ptr [ecx + edx*1 + 010h], si
movsx edx, word ptr [ebx]
mov ecx, dword ptr [ebx - 0Eh]
imul edx, edx, 012D4h
mov esi, dword ptr [ebp]
mov cx, word ptr [ecx]
mov word ptr [edx + esi*1 + 012h], cx
movsx edx, word ptr [ebx]
mov word ptr [ebp + edx*2 + 066Ch], ax
mov eax, dword ptr [ebx - 0Ah]
push eax
call near ptr _ZN10CMemoryMgr4FreeEPv
or eax, 0FFFFFFFFh
mov word ptr [ebx - 2], ax
mov word ptr [ebx], ax
mov word ptr [ebx + 2], ax
xor eax, eax
add esp, 4
mov dword ptr [ebx - 0Ah], eax
mov dword ptr [ebx - 6], eax
dec word ptr [ebp + 0666h]
jmp near ptr loc_4e0191
loc_4e001b:
movsx edx, word ptr [ebx]
mov edi, dword ptr [ebp]
imul edx, edx, 012D4h
lea edi, [edx + edi*1 + 014h]
add esi, 4
mov ecx, 04B0h
rep movsd
movsx ecx, word ptr [ebx]
mov edx, dword ptr [ebp]
imul ecx, ecx, 012D4h
mov word ptr [ecx + edx*1 + 010h], ax
movsx ecx, word ptr [ebx]
mov edx, dword ptr [ebp]
imul ecx, ecx, 012D4h
mov word ptr [ecx + edx*1 + 012h], ax
movsx ecx, word ptr [ebx]
mov word ptr [ebp + ecx*2 + 066Ch], ax
mov ecx, dword ptr [ebx - 0Eh]
movsx edx, word ptr [ecx]
movsx eax, word ptr [ebx + 2]
dec edx
cmp eax, edx
jge short loc_4e007f
lea eax, [eax + eax*2]
lea ecx, [ecx + eax*4]
lea eax, [ecx + 4]
mov ecx, dword ptr [ecx + 010h]
jmp short loc_4e0094
loc_4e007f:
lea edx, [eax + eax*2]
lea eax, [ecx + edx*4 + 4]
movsx ecx, word ptr [ebx - 2]
mov edx, dword ptr [ebp + 4]
lea ecx, [ecx + ecx*2]
mov ecx, dword ptr [edx + ecx*4 + 8]
loc_4e0094:
sub ecx, dword ptr [eax]
mov dword ptr [ebx - 012h], ecx
mov edx, dword ptr [eax]
mov eax, dword ptr [ebx - 0Ah]
mov esi, ecx
mov ecx, dword ptr [ebx - 016h]
add edx, 012C4h
add ecx, edx
mov edi, ecx
shr esi, 0Bh
push eax
add esi, 2
mov dword ptr [ebx - 016h], ecx
shr edi, 0Bh
call near ptr _ZN10CMemoryMgr4FreeEPv
mov ecx, esi
shl ecx, 0Bh
push 0
push ecx
call near ptr _ZN10CMemoryMgr6MallocEj
mov ecx, dword ptr [ebx - 016h]
mov edx, edi
shl edx, 0Bh
sub ecx, edx
movzx edx, byte ptr [ebx + 4]
add ecx, eax
mov dword ptr [ebx - 0Ah], eax
mov dword ptr [ebx - 0Eh], ecx
mov ecx, dword ptr [ebp + 020h]
mov edx, dword ptr [ecx + edx*4]
push esi
and edi, 0FFFFFFh
or edx, edi
push edx
push eax
movsx eax, word ptr [ebp + 066Ah]
push eax
call near ptr _Z12CdStreamReadiPvjj
add esp, 01Ch
mov dword ptr [ebx - 6], 3
jmp near ptr loc_4e0191
loc_4e010f:
movsx ecx, word ptr [ebp + 066Ah]
push ecx
call near ptr _Z17CdStreamGetStatusi
add esp, 4
test eax, eax
jne short loc_4e0191
cmp word ptr [ebx + 2], -1
jne short loc_4e013b
mov edi, dword ptr [ebx - 012h]
add edi, 012C4h
shr edi, 0Bh
add edi, 2
jmp short loc_4e0140
loc_4e013b:
mov edi, 4
loc_4e0140:
mov esi, dword ptr [ebx - 016h]
mov edx, edi
shl edx, 0Bh
push 0
push edx
shr esi, 0Bh
call near ptr _ZN10CMemoryMgr6MallocEj
mov edx, dword ptr [ebx - 016h]
mov ecx, esi
shl ecx, 0Bh
sub edx, ecx
movzx ecx, byte ptr [ebx + 4]
add edx, eax
mov dword ptr [ebx - 0Ah], eax
mov dword ptr [ebx - 0Eh], edx
mov edx, dword ptr [ebp + 020h]
mov ecx, dword ptr [edx + ecx*4]
movsx edx, word ptr [ebp + 066Ah]
push edi
and esi, 0FFFFFFh
or ecx, esi
push ecx
push eax
push edx
call near ptr _Z12CdStreamReadiPvjj
add esp, 018h
mov dword ptr [ebx - 6], 2
loc_4e0191:
mov eax, dword ptr [esp + 010h]
inc eax
add ebx, 020h
cmp eax, 032h
mov dword ptr [esp + 010h], eax
jl near ptr loc_4dfe42
pop edi
pop esi
pop ebp
pop ebx
pop ecx
ret
db 090h,090h,090h,090h
.text ends
end
