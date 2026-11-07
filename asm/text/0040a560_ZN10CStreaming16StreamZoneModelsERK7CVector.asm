.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CCheat23IsPopulationCheatActiveEv:near
extern GangPedsGrp:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming19SetModelIsDeletableEi:near
extern _ZN14CStreamingInfo13ms_pArrayBaseE:byte
extern _ZN9CPopCycle15m_pCurrZoneInfoE:byte
extern sub_60ffd0:near
extern unk_8d2690:byte
extern unk_8e4bac:byte
extern unk_8e4bb0:byte
extern unk_8e4c00:byte
extern unk_8e4c04:byte
extern unk_8e4c20:byte
extern unk_8e4c60:byte
extern unk_8e4cc6:byte
extern unk_8e4cd0:byte
extern unk_9654cc:byte
extern unk_9654d0:byte
extern unk_9654d4:byte
extern unk_c0ecc0:byte
extern unk_c0f358:byte
public _ZN10CStreaming16StreamZoneModelsERK7CVector
public loc_40a5a4
public loc_40a5d1
public loc_40a600
public loc_40a604
public loc_40a645
public loc_40a650
public loc_40a655
public loc_40a65a
public loc_40a660
public loc_40a6ae
public loc_40a6c0
public loc_40a6df
public loc_40a758
public loc_40a75e
public loc_40a770
public loc_40a77c
public loc_40a792
public loc_40a7a0
public loc_40a7f9
public loc_40a801
public loc_40a813
public loc_40a8c8
public loc_40a8d6
public loc_40a990
public loc_40a9a0
public loc_40a9a8
public loc_40a9cc
public loc_40a9db
public loc_40a9ff
public loc_40aa06
.text segment byte public use32 'CODE'
_ZN10CStreaming16StreamZoneModelsERK7CVector:
sub esp, 024h
push esi
mov esi, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
push edi
xor edi, edi
cmp esi, edi
je near ptr loc_40aa06
call near ptr _ZN6CCheat23IsPopulationCheatActiveEv
test al, al
jne near ptr loc_40aa06
mov ecx, dword ptr ds:[unk_8e4c20]
xor eax, eax
mov al, byte ptr [esi + 0Fh]
push ebx
and eax, 01Fh
cmp eax, ecx
je near ptr loc_40a6ae
mov ebx, dword ptr ds:[unk_8e4bb0]
mov esi, offset unk_8e4c00
loc_40a5a4:
mov eax, dword ptr [esi]
cmp eax, edi
jl short loc_40a5d1
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr [esi]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx eax, word ptr [edx + 0Ah]
add eax, 04E20h
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 8
mov dword ptr [esi], 0FFFFFFFFh
loc_40a5d1:
add esi, 4
cmp esi, offset unk_8e4c20
jl short loc_40a5a4
mov ecx, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
xor edx, edx
mov dl, byte ptr [ecx + 0Fh]
mov dword ptr ds:[unk_8e4bb0], edi
and edx, 01Fh
cmp ebx, 4
mov dword ptr ds:[unk_8e4c20], edx
jge short loc_40a600
mov ebx, 4
loc_40a600:
test ebx, ebx
jle short loc_40a655
loc_40a604:
call near ptr sub_60ffd0
mov esi, eax
test esi, esi
jl short loc_40a645
push 0Ah
push esi
call near ptr _ZN10CStreaming12RequestModelEii
lea eax, [esi + esi*4]
mov cl, byte ptr [eax*4 + unk_8e4cc6]
lea eax, [eax*4 + _ZN10CStreaming16ms_aInfoForModelE]
and cl, 0FDh
mov byte ptr [eax + 6], cl
mov eax, dword ptr ds:[unk_8e4bb0]
add esp, 8
inc eax
mov dword ptr [edi*4 + unk_8e4c00], esi
mov dword ptr ds:[unk_8e4bb0], eax
jmp short loc_40a650
loc_40a645:
mov dword ptr [edi*4 + unk_8e4c00], 0FFFFFFFFh
loc_40a650:
inc edi
cmp edi, ebx
jl short loc_40a604
loc_40a655:
mov eax, 012Ch
loc_40a65a:
dec eax
mov dword ptr ds:[unk_9654cc], eax
loc_40a660:
mov eax, dword ptr ds:[unk_9654d0]
test eax, eax
jge near ptr loc_40a9ff
mov eax, dword ptr ds:[unk_9654d4]
push ebp
lea ebp, [eax + 1]
mov dword ptr [esp + 024h], eax
mov eax, ebp
cdq
mov ecx, 015h
idiv ecx
xor ecx, ecx
mov ebx, offset GangPedsGrp
mov dword ptr ds:[unk_9654d0], 0226h
mov dword ptr [esp + 020h], ebp
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 010h], ebx
mov esi, edx
mov dword ptr ds:[unk_9654d4], esi
jmp near ptr loc_40a7a0
loc_40a6ae:
mov eax, dword ptr ds:[unk_9654cc]
cmp eax, edi
jge short loc_40a65a
xor ebx, ebx
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_40a6c0:
mov esi, dword ptr [ebx*4 + unk_8e4c00]
cmp esi, -1
je short loc_40a6df
mov eax, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp word ptr [eax + 8], di
je short loc_40a6df
inc ebx
cmp ebx, 8
jl short loc_40a6c0
loc_40a6df:
cmp ebx, 8
je near ptr loc_40a660
call near ptr sub_60ffd0
mov edi, eax
cmp edi, esi
je near ptr loc_40a660
test edi, edi
jl near ptr loc_40a660
push 0Ah
push edi
call near ptr _ZN10CStreaming12RequestModelEii
lea eax, [edi + edi*4]
mov cl, byte ptr [eax*4 + unk_8e4cc6]
lea eax, [eax*4 + _ZN10CStreaming16ms_aInfoForModelE]
and cl, 0FDh
mov byte ptr [eax + 6], cl
mov eax, dword ptr ds:[unk_8e4bb0]
add esp, 8
cmp eax, 8
jne short loc_40a758
push esi
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [ecx + 0Ah]
add edx, 04E20h
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 8
mov dword ptr [ebx*4 + unk_8e4c00], 0FFFFFFFFh
jmp short loc_40a75e
loc_40a758:
inc dword ptr ds:[unk_8e4bb0]
loc_40a75e:
mov ecx, dword ptr ds:[unk_8e4c00]
xor eax, eax
test ecx, ecx
jl short loc_40a77c
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_40a770:
mov ecx, dword ptr [eax*4 + unk_8e4c04]
inc eax
test ecx, ecx
jge short loc_40a770
loc_40a77c:
mov dword ptr [eax*4 + unk_8e4c00], edi
mov dword ptr ds:[unk_9654cc], 012Ch
jmp near ptr loc_40a660
loc_40a792:
mov ebp, dword ptr [esp + 020h]
jmp short loc_40a7a0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_40a7a0:
movsx eax, word ptr ds:[unk_8e4bac]
mov edx, 1
shl edx, cl
db 085h,0D0h ; test eax, edx
je near ptr loc_40a9db
mov ecx, dword ptr [ebx]
movsx edi, word ptr [ecx*2 + unk_c0ecc0]
mov eax, dword ptr [esp + 024h]
cdq
idiv edi
mov eax, ebp
xor ebp, ebp
mov dword ptr [esp + 014h], edi
mov dword ptr [esp + 030h], edx
cdq
idiv edi
mov eax, esi
mov dword ptr [esp + 018h], edx
cdq
idiv edi
lea eax, [esi + 1]
mov ecx, edx
cdq
idiv edi
test edi, edi
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
jle near ptr loc_40a9db
jmp short loc_40a801
loc_40a7f9:
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
loc_40a801:
mov eax, dword ptr [esp + 030h]
cmp ebp, eax
je short loc_40a813
cmp ebp, dword ptr [esp + 018h]
jne near ptr loc_40a9a0
loc_40a813:
cmp ebp, ecx
je near ptr loc_40a9a8
cmp ebp, edx
je near ptr loc_40a9a0
mov edx, dword ptr [ebx]
imul edx, edx, 015h
add edx, ebp
movzx esi, word ptr [edx*2 + unk_c0f358]
lea eax, [esi + esi*4]
shl eax, 2
mov dl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and dl, 0FDh
mov byte ptr [ecx + 6], dl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne near ptr loc_40a8d6
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40a8c8
cmp word ptr [ecx], -1
jne short loc_40a8d6
mov ebx, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr ds:[unk_8e4c60]
mov edx, ecx
sub edx, ebx
mov eax, 066666667h
imul edx
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
mov esi, edx
mov dx, word ptr [edi]
mov word ptr [ecx], dx
mov edx, edi
sub edx, ebx
mov ebx, dword ptr [esp + 010h]
mov eax, 066666667h
imul edx
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
mov word ptr [ecx + 2], dx
mov word ptr [edi], si
movsx eax, word ptr [ecx]
mov edx, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr [esp + 014h]
lea ecx, [eax + eax*4]
mov word ptr [edx + ecx*4 + 2], si
jmp short loc_40a8d6
loc_40a8c8:
test dl, 8
jne short loc_40a8d6
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40a8d6:
mov eax, dword ptr [ebx]
imul eax, eax, 015h
add eax, ebp
movzx ecx, word ptr [eax*2 + unk_c0f358]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx esi, word ptr [edx + 0Ah]
add esi, 04E20h
lea eax, [esi + esi*4]
shl eax, 2
mov dl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and dl, 0FDh
mov byte ptr [ecx + 6], dl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne near ptr loc_40a9cc
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40a990
cmp word ptr [ecx], -1
jne near ptr loc_40a9cc
mov ebx, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr ds:[unk_8e4c60]
mov edx, ecx
sub edx, ebx
mov eax, 066666667h
imul edx
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
mov esi, edx
mov dx, word ptr [edi]
mov word ptr [ecx], dx
mov edx, edi
sub edx, ebx
mov ebx, dword ptr [esp + 010h]
mov eax, 066666667h
imul edx
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
mov word ptr [ecx + 2], dx
mov word ptr [edi], si
movsx eax, word ptr [ecx]
mov edx, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr [esp + 014h]
lea ecx, [eax + eax*4]
mov word ptr [edx + ecx*4 + 2], si
jmp short loc_40a9cc
loc_40a990:
test dl, 8
jne short loc_40a9cc
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
jmp short loc_40a9cc
loc_40a9a0:
cmp ebp, ecx
je short loc_40a9a8
cmp ebp, edx
jne short loc_40a9cc
loc_40a9a8:
cmp ebp, eax
je short loc_40a9cc
cmp ebp, dword ptr [esp + 018h]
je short loc_40a9cc
mov eax, dword ptr [ebx]
imul eax, eax, 015h
add eax, ebp
movzx ecx, word ptr [eax*2 + unk_c0f358]
push 2
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_40a9cc:
inc ebp
cmp ebp, edi
jl near ptr loc_40a7f9
mov esi, dword ptr ds:[unk_9654d4]
loc_40a9db:
mov ecx, dword ptr [esp + 01Ch]
add ebx, 0Ch
inc ecx
cmp ebx, offset unk_8d2690
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 010h], ebx
jl near ptr loc_40a792
pop ebp
pop ebx
pop edi
pop esi
add esp, 024h
ret
loc_40a9ff:
dec dword ptr ds:[unk_9654d0]
pop ebx
loc_40aa06:
pop edi
pop esi
add esp, 024h
ret
db 090h,090h,090h,090h
.text ends
end
