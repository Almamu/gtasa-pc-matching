.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming20ms_pEndRequestedListE:byte
extern _ZN10CStreaming22ms_pStartRequestedListE:byte
extern _ZN14CStreamingInfo13ms_pArrayBaseE:byte
extern _ZN9CTxdStore11ms_pTxdPoolE:byte
extern _ZN9CTxdStore16GetParentTxdSlotEi:near
extern unk_8e4af8:byte
extern unk_8e4b38:byte
extern unk_8f8378:byte
extern unk_8fd198:byte
public sub_409a90
public loc_409aac
public loc_409ab6
public loc_409acc
public loc_409afe
public loc_409b18
public loc_409b24
public loc_409b2c
public loc_409b32
public loc_409b3f
public loc_409b49
public loc_409b51
public loc_409b58
public loc_409b77
public loc_409b95
public loc_409b9b
public loc_409bba
public loc_409bde
public loc_409be0
public loc_409bf6
.text segment byte public use32 'CODE'
sub_409a90:
mov eax, dword ptr ds:[_ZN10CStreaming22ms_pStartRequestedListE]
mov ax, word ptr [eax]
cmp ax, -1
push ebx
push ebp
mov ebp, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
push esi
push edi
jne short loc_409aac
xor esi, esi
jmp short loc_409ab6
loc_409aac:
movsx eax, ax
lea ecx, [eax + eax*4]
lea esi, [ebp + ecx*4]
loc_409ab6:
mov ebx, dword ptr ds:[_ZN10CStreaming20ms_pEndRequestedListE]
cmp esi, ebx
je near ptr loc_409b51
mov edi, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
lea ebx, [ebx]
loc_409acc:
mov ecx, esi
sub ecx, offset _ZN10CStreaming16ms_aInfoForModelE
mov eax, 066666667h
imul ecx
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
cmp edx, 04E20h
jge short loc_409afe
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [ecx + 0Ah]
cmp edx, dword ptr [esp + 014h]
jmp short loc_409b2c
loc_409afe:
cmp edx, 061A8h
jge short loc_409b32
mov eax, dword ptr [edi + 4]
mov cl, byte ptr [eax + edx*1 - 04E20h]
test cl, cl
jns short loc_409b18
xor eax, eax
jmp short loc_409b24
loc_409b18:
lea ecx, [edx + edx*2 - 0EA60h]
mov edx, dword ptr [edi]
lea eax, [edx + ecx*4]
loc_409b24:
movsx eax, word ptr [eax + 6]
cmp eax, dword ptr [esp + 014h]
loc_409b2c:
je near ptr loc_409bf6
loc_409b32:
mov si, word ptr [esi]
cmp si, -1
jne short loc_409b3f
xor esi, esi
jmp short loc_409b49
loc_409b3f:
movsx eax, si
lea ecx, [eax + eax*4]
lea esi, [ebp + ecx*4]
loc_409b49:
cmp esi, ebx
jne near ptr loc_409acc
loc_409b51:
mov esi, offset unk_8e4af8
lea ebx, [ebx]
loc_409b58:
mov eax, dword ptr [esi - 098h]
cmp eax, -1
je short loc_409b9b
cmp eax, 04E20h
jge short loc_409b77
mov edx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx eax, word ptr [edx + 0Ah]
jmp short loc_409b95
loc_409b77:
cmp esi, offset unk_8f8378
jl short loc_409b9b
cmp esi, offset unk_8fd198
jge short loc_409b9b
add eax, 0FFFFB1E0h
push eax
call near ptr _ZN9CTxdStore16GetParentTxdSlotEi
add esp, 4
loc_409b95:
cmp eax, dword ptr [esp + 014h]
je short loc_409bf6
loc_409b9b:
mov eax, dword ptr [esi]
cmp eax, -1
je short loc_409be0
cmp eax, 04E20h
jge short loc_409bba
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [ecx + 0Ah]
cmp edx, dword ptr [esp + 014h]
jmp short loc_409bde
loc_409bba:
cmp esi, offset unk_8f8378
jl short loc_409be0
cmp esi, offset unk_8fd198
jge short loc_409be0
add eax, 0FFFFB1E0h
push eax
call near ptr _ZN9CTxdStore16GetParentTxdSlotEi
mov ecx, dword ptr [esp + 018h]
add esp, 4
cmp eax, ecx
loc_409bde:
je short loc_409bf6
loc_409be0:
add esi, 4
cmp esi, offset unk_8e4b38
jl near ptr loc_409b58
pop edi
pop esi
pop ebp
xor al, al
pop ebx
ret
loc_409bf6:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
ret
sbb eax, 0CEE93D00h
sar bh, 0FFh
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
