.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CWaterManager__CreateWaterVertex:near
extern _ZN11CWaterLevel11m_aVerticesE:byte
extern _ZN11CWaterLevel18m_nNumOfWaterQuadsE:byte
extern _ZN11CWaterLevel8m_aQuadsE:byte
extern unk_c21c92:byte
extern unk_c21c94:byte
extern unk_c21c96:byte
extern unk_c21c98:byte
extern unk_c22912:byte
public _ZN11CWaterLevel17AddWaterLevelQuadEii7CRenPariiS0_iiS0_iiS0_j
public loc_6e7f16
public loc_6e7f39
public loc_6e8041
public loc_6e806f
public loc_6e8081
public loc_6e8090
public loc_6e8097
public loc_6e80af
public loc_6e80bc
public loc_6e80cc
public loc_6e80d1
public loc_6e80e9
public loc_6e80f2
public loc_6e8109
public loc_6e810d
public loc_6e8134
public loc_6e815b
public loc_6e81a4
public loc_6e81a7
public loc_6e81c9
public loc_6e81d7
.text segment byte public use32 'CODE'
_ZN11CWaterLevel17AddWaterLevelQuadEii7CRenPariiS0_iiS0_iiS0_j:
mov ecx, dword ptr [esp + 4]
mov eax, dword ptr [esp + 01Ch]
sub esp, 02Ch
cmp ecx, eax
push ebx
push ebp
push esi
push edi
jne short loc_6e7f16
cmp ecx, dword ptr [esp + 070h]
jne short loc_6e7f16
cmp ecx, dword ptr [esp + 088h]
je near ptr loc_6e81d7
loc_6e7f16:
mov eax, dword ptr [esp + 044h]
mov edi, dword ptr [esp + 05Ch]
cmp eax, edi
mov ebx, dword ptr [esp + 08Ch]
mov ebp, dword ptr [esp + 074h]
jne short loc_6e7f39
cmp eax, ebp
jne short loc_6e7f39
cmp eax, ebx
je near ptr loc_6e81d7
loc_6e7f39:
mov esi, dword ptr [esp + 048h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], esi
mov esi, dword ptr [esp + 05Ch]
mov dword ptr [edx + 4], esi
mov esi, dword ptr [esp + 060h]
mov dword ptr [edx + 8], esi
mov esi, dword ptr [esp + 064h]
push eax
push ecx
mov dword ptr [edx + 0Ch], esi
call near ptr CWaterManager__CreateWaterVertex
mov ecx, dword ptr [esp + 078h]
mov edx, dword ptr [esp + 07Ch]
mov esi, eax
add esp, 8
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 078h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 07Ch]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 068h]
push edi
push eax
call near ptr CWaterManager__CreateWaterVertex
mov edx, dword ptr [esp + 090h]
add esp, 8
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 090h]
mov edi, eax
mov eax, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 080h]
push ebp
push ecx
call near ptr CWaterManager__CreateWaterVertex
mov ecx, dword ptr [esp + 0ACh]
add esp, 8
mov dword ptr [esp + 044h], eax
mov eax, dword ptr [esp + 0A0h]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0ACh]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
mov edx, dword ptr [esp + 098h]
push ebx
push edx
call near ptr CWaterManager__CreateWaterVertex
mov ebp, eax
xor eax, eax
lea ecx, [esi + esi*4]
shl ecx, 2
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 02Ch], eax
mov ax, word ptr [ecx + unk_c22912]
lea edx, [edi + edi*4]
shl edx, 2
mov bx, word ptr [edx + unk_c22912]
add esp, 018h
cmp ax, bx
mov dword ptr [esp + 038h], ebp
mov dword ptr [esp + 058h], eax
jl short loc_6e8041
mov dword ptr [esp + 058h], ebx
loc_6e8041:
lea eax, [ebp + ebp*4]
xor ebp, ebp
mov bp, word ptr [eax*4 + unk_c22912]
mov eax, dword ptr [esp + 034h]
lea eax, [eax + eax*4]
shl eax, 2
mov dword ptr [esp + 040h], eax
movsx eax, word ptr [eax + unk_c22912]
cmp ax, bp
mov dword ptr [esp + 010h], ebp
jl short loc_6e806f
mov eax, ebp
loc_6e806f:
cmp word ptr [esp + 058h], ax
jge short loc_6e8081
xor eax, eax
mov ax, word ptr [ecx + unk_c22912]
jmp short loc_6e8090
loc_6e8081:
mov eax, dword ptr [esp + 040h]
movsx eax, word ptr [eax + unk_c22912]
mov ebx, dword ptr [esp + 010h]
loc_6e8090:
cmp ax, bx
jge short loc_6e8097
mov ebx, eax
loc_6e8097:
cmp word ptr [ecx + unk_c22912], bx
jne short loc_6e80af
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 01Ch], esi
mov esi, 1
jmp short loc_6e80bc
loc_6e80af:
mov dword ptr [esp + 024h], esi
mov esi, dword ptr [esp + 018h]
mov ecx, 1
loc_6e80bc:
cmp word ptr [edx + unk_c22912], bx
jne short loc_6e80cc
mov dword ptr [esp + esi*4 + 01Ch], edi
inc esi
jmp short loc_6e80d1
loc_6e80cc:
mov dword ptr [esp + ecx*4 + 024h], edi
inc ecx
loc_6e80d1:
mov edx, dword ptr [esp + 040h]
cmp word ptr [edx + unk_c22912], bx
jne short loc_6e80e9
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + esi*4 + 01Ch], eax
inc esi
jmp short loc_6e80f2
loc_6e80e9:
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + ecx*4 + 024h], edx
inc ecx
loc_6e80f2:
mov eax, dword ptr [esp + 038h]
lea edx, [eax + eax*4]
cmp word ptr [edx*4 + unk_c22912], bx
jne short loc_6e8109
mov dword ptr [esp + esi*4 + 01Ch], eax
jmp short loc_6e810d
loc_6e8109:
mov dword ptr [esp + ecx*4 + 024h], eax
loc_6e810d:
mov esi, dword ptr [esp + 01Ch]
mov edi, dword ptr [esp + 020h]
lea ecx, [esi + esi*4]
mov dx, word ptr [ecx*4 + _ZN11CWaterLevel11m_aVerticesE]
lea eax, [edi + edi*4]
cmp dx, word ptr [eax*4 + _ZN11CWaterLevel11m_aVerticesE]
jle short loc_6e8134
mov eax, esi
mov esi, edi
movsx edi, ax
loc_6e8134:
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
lea ebx, [ecx + ecx*4]
mov bx, word ptr [ebx*4 + _ZN11CWaterLevel11m_aVerticesE]
lea eax, [edx + edx*4]
cmp bx, word ptr [eax*4 + _ZN11CWaterLevel11m_aVerticesE]
jle short loc_6e815b
mov eax, ecx
mov ecx, edx
movsx edx, ax
loc_6e815b:
mov ebp, dword ptr ds:[_ZN11CWaterLevel18m_nNumOfWaterQuadsE]
lea eax, [ebp + ebp*4]
shl eax, 1
mov word ptr [eax + _ZN11CWaterLevel8m_aQuadsE], si
mov word ptr [eax + unk_c21c92], di
mov word ptr [eax + unk_c21c94], cx
mov word ptr [eax + unk_c21c96], dx
and byte ptr [eax + unk_c21c98], 0FEh
mov dl, byte ptr [esp + 0A0h]
xor ecx, ecx
test dl, 1
mov cx, word ptr [eax + unk_c21c98]
je short loc_6e81a4
and ecx, 0FFFFFFFDh
jmp short loc_6e81a7
loc_6e81a4:
or ecx, 2
loc_6e81a7:
test dl, 2
mov word ptr [eax + unk_c21c98], cx
je short loc_6e81c9
or byte ptr [eax + unk_c21c98], 4
inc ebp
mov dword ptr ds:[_ZN11CWaterLevel18m_nNumOfWaterQuadsE], ebp
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret
loc_6e81c9:
and byte ptr [eax + unk_c21c98], 0FBh
inc ebp
mov dword ptr ds:[_ZN11CWaterLevel18m_nNumOfWaterQuadsE], ebp
loc_6e81d7:
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret
db 090h
.text ends
end
