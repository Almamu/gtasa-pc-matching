.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern GangPedsGrp:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN11CPopulation16m_LoadedGangCarsE:byte
extern _ZN11CPopulation23m_AppropriateLoadedCarsE:byte
extern _ZN14CStreamingInfo13ms_pArrayBaseE:byte
extern _ZN14CStreamingInfo9AddToListEPS_:near
extern _ZN15CLoadedCarGroup12CountMembersEv:near
extern _ZN15CLoadedCarGroup9GetMemberEi:near
extern _ZN9CGangWars32TellStreamingWhichGangsAreNeededEPi:near
extern _ZN9CPopCycle15m_pCurrZoneInfoE:byte
extern _rand:near
extern unk_8d2690:byte
extern unk_8e4ba8:byte
extern unk_8e4bac:byte
extern unk_8e4c60:byte
extern unk_8e4cc6:byte
extern unk_8e4cd0:byte
extern unk_9654d4:byte
extern unk_96915b:byte
extern unk_c0ec9c:byte
extern unk_c0ecc0:byte
extern unk_c0f074:byte
extern unk_c0f240:byte
extern unk_c0f358:byte
public _ZN10CStreaming22StreamZoneModels_GangsERK7CVector
public loc_40aa34
public loc_40aa40
public loc_40aa4c
public loc_40aa58
public loc_40aa64
public loc_40aa70
public loc_40aa7c
public loc_40aa8b
public loc_40aa9a
public loc_40aaa9
public loc_40aaba
public loc_40aae9
public loc_40ab09
public loc_40ab10
public loc_40ab86
public loc_40abb0
public loc_40abff
public loc_40ac0d
public loc_40ac6e
public loc_40ac7c
public loc_40ac8f
public loc_40ac9a
public loc_40ad09
public loc_40ad42
public loc_40ad70
public loc_40ad84
public loc_40ad93
public loc_40ada1
public loc_40adc0
public loc_40add5
public loc_40addb
public loc_40ae7d
public loc_40ae8b
public loc_40af26
public loc_40af34
public loc_40af52
public loc_40af92
.text segment byte public use32 'CODE'
_ZN10CStreaming22StreamZoneModels_GangsERK7CVector:
mov eax, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
sub esp, 050h
push esi
xor esi, esi
cmp eax, esi
je near ptr loc_40af92
mov dword ptr [esp + 8], esi
cmp byte ptr [eax], 0
je short loc_40aa34
mov dword ptr [esp + 8], 1
loc_40aa34:
mov cl, byte ptr [eax + 1]
test cl, cl
je short loc_40aa40
or dword ptr [esp + 8], 2
loc_40aa40:
mov cl, byte ptr [eax + 2]
test cl, cl
je short loc_40aa4c
or dword ptr [esp + 8], 4
loc_40aa4c:
mov cl, byte ptr [eax + 3]
test cl, cl
je short loc_40aa58
or dword ptr [esp + 8], 8
loc_40aa58:
mov cl, byte ptr [eax + 4]
test cl, cl
je short loc_40aa64
or dword ptr [esp + 8], 010h
loc_40aa64:
mov cl, byte ptr [eax + 5]
test cl, cl
je short loc_40aa70
or dword ptr [esp + 8], 020h
loc_40aa70:
mov cl, byte ptr [eax + 6]
test cl, cl
je short loc_40aa7c
or dword ptr [esp + 8], 040h
loc_40aa7c:
mov cl, byte ptr [eax + 7]
test cl, cl
je short loc_40aa8b
or dword ptr [esp + 8], 080h
loc_40aa8b:
mov cl, byte ptr [eax + 8]
test cl, cl
je short loc_40aa9a
or dword ptr [esp + 8], 0100h
loc_40aa9a:
mov cl, byte ptr [eax + 9]
test cl, cl
je short loc_40aaa9
or dword ptr [esp + 8], 0200h
loc_40aaa9:
mov al, byte ptr ds:[unk_96915b]
test al, al
je short loc_40aaba
or dword ptr [esp + 8], 0FFh
loc_40aaba:
lea eax, [esp + 8]
push eax
call near ptr _ZN9CGangWars32TellStreamingWhichGangsAreNeededEPi
movsx ecx, word ptr ds:[unk_8e4bac]
mov edx, dword ptr [esp + 0Ch]
add esp, 4
cmp edx, ecx
mov dword ptr [esp + 020h], edx
jne short loc_40aae9
movsx eax, word ptr ds:[unk_8e4ba8]
cmp edx, eax
je near ptr loc_40af92
loc_40aae9:
push ebx
push ebp
xor ecx, ecx
mov ebx, offset GangPedsGrp
push edi
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 020h], esi
mov dword ptr [esp + 024h], offset _ZN11CPopulation16m_LoadedGangCarsE
mov dword ptr [esp + 028h], ebx
jmp short loc_40ab10
loc_40ab09:
mov edx, dword ptr [esp + 014h]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_40ab10:
mov ebp, 1
shl ebp, cl
mov eax, ebp
and eax, edx
je short loc_40ab86
movsx ecx, word ptr ds:[unk_8e4bac]
db 085h,0CDh ; test ebp, ecx
jne short loc_40ab86
mov ecx, dword ptr [ebx]
movsx esi, word ptr [ecx*2 + unk_c0ecc0]
imul ecx, ecx, 015h
mov eax, dword ptr ds:[unk_9654d4]
cdq
idiv esi
push 8
add edx, ecx
movzx edx, word ptr [edx*2 + unk_c0f358]
push edx
call near ptr _ZN10CStreaming12RequestModelEii
mov ecx, dword ptr [ebx]
mov eax, dword ptr ds:[unk_9654d4]
movsx esi, word ptr [ecx*2 + unk_c0ecc0]
imul ecx, ecx, 015h
inc eax
cdq
idiv esi
push 8
add edx, ecx
movzx eax, word ptr [edx*2 + unk_c0f358]
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 010h
or word ptr ds:[unk_8e4bac], bp
jmp near ptr loc_40ac9a
loc_40ab86:
test eax, eax
jne near ptr loc_40ac9a
movsx ecx, word ptr ds:[unk_8e4bac]
db 085h,0CDh ; test ebp, ecx
je near ptr loc_40ac9a
mov edx, dword ptr [ebx]
xor edi, edi
cmp word ptr [edx*2 + unk_c0ecc0], di
jle near ptr loc_40ac8f
nop
loc_40abb0:
mov eax, dword ptr [ebx]
imul eax, eax, 015h
add eax, edi
movzx esi, word ptr [eax*2 + unk_c0f358]
lea eax, [esi + esi*4]
shl eax, 2
mov dl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and dl, 0FDh
mov byte ptr [ecx + 6], dl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne short loc_40ac0d
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40abff
cmp word ptr [ecx], -1
jne short loc_40ac0d
mov edx, dword ptr ds:[unk_8e4c60]
push edx
call near ptr _ZN14CStreamingInfo9AddToListEPS_
jmp short loc_40ac0d
loc_40abff:
test dl, 8
jne short loc_40ac0d
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40ac0d:
mov eax, dword ptr [ebx]
imul eax, eax, 015h
add eax, edi
movzx ecx, word ptr [eax*2 + unk_c0f358]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [edx + 0Ah]
add edx, 04E20h
lea eax, [edx + edx*4]
shl eax, 2
mov cl, byte ptr [eax + unk_8e4cc6]
lea esi, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and cl, 0FDh
mov byte ptr [esi + 6], cl
mov cl, byte ptr [eax + unk_8e4cc6]
test cl, 4
jne short loc_40ac7c
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40ac6e
cmp word ptr [esi], -1
jne short loc_40ac7c
mov eax, dword ptr ds:[unk_8e4c60]
push eax
mov ecx, esi
call near ptr _ZN14CStreamingInfo9AddToListEPS_
jmp short loc_40ac7c
loc_40ac6e:
test cl, 8
jne short loc_40ac7c
push edx
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40ac7c:
mov ecx, dword ptr [ebx]
movsx edx, word ptr [ecx*2 + unk_c0ecc0]
inc edi
cmp edi, edx
jl near ptr loc_40abb0
loc_40ac8f:
mov eax, ebp
not eax
and word ptr ds:[unk_8e4bac], ax
loc_40ac9a:
mov esi, dword ptr [esp + 024h]
mov ecx, esi
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
cmp eax, 1
jge near ptr loc_40af52
mov ecx, dword ptr [esp + 02Ch]
mov eax, ebp
and eax, ecx
mov cx, word ptr ds:[unk_8e4ba8]
je short loc_40ad09
movsx edx, cx
db 085h,0D5h ; test ebp, edx
jne short loc_40ad09
mov eax, dword ptr [esp + 018h]
movsx esi, word ptr [eax*2 + unk_c0ec9c]
call near ptr _rand
cdq
idiv esi
mov ecx, dword ptr [esp + 020h]
add ecx, edx
movzx eax, word ptr [ecx*2 + unk_c0f074]
lea edx, [eax + eax*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
je near ptr loc_40af52
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
jmp near ptr loc_40af52
loc_40ad09:
test eax, eax
jne near ptr loc_40af52
movsx eax, cx
db 085h,0C5h ; test ebp, eax
je near ptr loc_40af52
mov ecx, 0Bh
lea edi, [esp + 030h]
rep movsd
lea ecx, [esp + 030h]
movsw
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
test eax, eax
jle near ptr loc_40af52
loc_40ad42:
mov ecx, dword ptr [esp + 01Ch]
push ecx
lea ecx, [esp + 034h]
call near ptr _ZN15CLoadedCarGroup9GetMemberEi
mov ecx, offset _ZN11CPopulation23m_AppropriateLoadedCarsE
mov ebx, eax
mov byte ptr [esp + 013h], 0
xor esi, esi
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
test eax, eax
jle short loc_40ad93
jmp short loc_40ad70
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_40ad70:
push esi
mov ecx, offset _ZN11CPopulation23m_AppropriateLoadedCarsE
call near ptr _ZN15CLoadedCarGroup9GetMemberEi
cmp ebx, eax
jne short loc_40ad84
mov byte ptr [esp + 013h], 1
loc_40ad84:
mov ecx, offset _ZN11CPopulation23m_AppropriateLoadedCarsE
inc esi
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
cmp esi, eax
jl short loc_40ad70
loc_40ad93:
mov bp, word ptr ds:[unk_8e4bac]
xor ecx, ecx
mov edi, offset unk_c0f074
loc_40ada1:
cmp ecx, dword ptr [esp + 018h]
je short loc_40addb
mov edx, 1
shl edx, cl
movsx eax, bp
db 085h,0D0h ; test eax, edx
je short loc_40addb
mov edx, edi
mov esi, 017h
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_40adc0:
mov ax, word ptr [edx]
cmp ax, 07D0h
je short loc_40add5
movzx eax, ax
cmp eax, ebx
jne short loc_40add5
mov byte ptr [esp + 013h], 1
loc_40add5:
add edx, 2
dec esi
jne short loc_40adc0
loc_40addb:
add edi, 02Eh
inc ecx
cmp edi, offset unk_c0f240
jl short loc_40ada1
mov al, byte ptr [esp + 013h]
test al, al
jne near ptr loc_40af34
lea eax, [ebx + ebx*4]
shl eax, 2
mov dl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and dl, 0FDh
mov byte ptr [ecx + 6], dl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne short loc_40ae8b
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40ae7d
cmp word ptr [ecx], -1
jne short loc_40ae8b
mov ebp, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr ds:[unk_8e4c60]
mov edx, ecx
sub edx, ebp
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
sub edx, ebp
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
lea ecx, [eax + eax*4]
mov word ptr [edx + ecx*4 + 2], si
jmp short loc_40ae8b
loc_40ae7d:
test dl, 8
jne short loc_40ae8b
push ebx
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40ae8b:
mov eax, dword ptr [ebx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx esi, word ptr [eax + 0Ah]
add esi, 04E20h
lea eax, [esi + esi*4]
shl eax, 2
mov bl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and bl, 0FDh
mov byte ptr [ecx + 6], bl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne short loc_40af34
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40af26
cmp word ptr [ecx], -1
jne short loc_40af34
mov ebp, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
mov edi, dword ptr ds:[unk_8e4c60]
mov edx, ecx
sub edx, ebp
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
sub edx, ebp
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
lea ecx, [eax + eax*4]
mov word ptr [edx + ecx*4 + 2], si
jmp short loc_40af34
loc_40af26:
test dl, 8
jne short loc_40af34
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40af34:
mov esi, dword ptr [esp + 01Ch]
inc esi
lea ecx, [esp + 030h]
mov dword ptr [esp + 01Ch], esi
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
cmp esi, eax
jl near ptr loc_40ad42
mov ebx, dword ptr [esp + 028h]
loc_40af52:
mov ecx, dword ptr [esp + 018h]
mov esi, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
add ebx, 0Ch
inc ecx
add esi, 017h
add edx, 02Eh
cmp ebx, offset unk_8d2690
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 020h], esi
mov dword ptr [esp + 024h], edx
jl near ptr loc_40ab09
mov ax, word ptr [esp + 02Ch]
pop edi
pop ebp
mov word ptr ds:[unk_8e4ba8], ax
pop ebx
loc_40af92:
pop esi
add esp, 050h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
