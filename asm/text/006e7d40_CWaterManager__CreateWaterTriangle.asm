.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CWaterManager__CreateWaterVertex:near
extern _ZN11CWaterLevel11m_aVerticesE:byte
extern _ZN11CWaterLevel12m_aTrianglesE:byte
extern _ZN11CWaterLevel22m_nNumOfWaterTrianglesE:byte
extern unk_c22856:byte
extern unk_c22858:byte
extern unk_c2285a:byte
extern unk_c22912:byte
public _ZN11CWaterLevel21AddWaterLevelTriangleEii7CRenPariiS0_iiS0_j
public loc_6e7d5a
public loc_6e7d72
public loc_6e7e22
public loc_6e7e28
public loc_6e7e4f
public loc_6e7e57
public loc_6e7e6f
public loc_6e7e73
public loc_6e7e75
public loc_6e7eb3
public loc_6e7eb6
public loc_6e7ed7
public loc_6e7ee6
.text segment byte public use32 'CODE'
_ZN11CWaterLevel21AddWaterLevelTriangleEii7CRenPariiS0_iiS0_j:
mov ecx, dword ptr [esp + 4]
push ebx
push ebp
mov ebp, dword ptr [esp + 024h]
cmp ecx, ebp
push esi
push edi
jne short loc_6e7d5a
cmp ecx, dword ptr [esp + 044h]
je near ptr loc_6e7ee6
loc_6e7d5a:
mov eax, dword ptr [esp + 018h]
mov edi, dword ptr [esp + 030h]
cmp eax, edi
mov ebx, dword ptr [esp + 048h]
jne short loc_6e7d72
cmp eax, ebx
je near ptr loc_6e7ee6
loc_6e7d72:
mov esi, dword ptr [esp + 01Ch]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], esi
mov esi, dword ptr [esp + 030h]
mov dword ptr [edx + 4], esi
mov esi, dword ptr [esp + 034h]
mov dword ptr [edx + 8], esi
mov esi, dword ptr [esp + 038h]
push eax
push ecx
mov dword ptr [edx + 0Ch], esi
call near ptr CWaterManager__CreateWaterVertex
mov ecx, dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 050h]
mov esi, eax
add esp, 8
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [eax + 8], ecx
push edi
push ebp
mov dword ptr [eax + 0Ch], edx
call near ptr CWaterManager__CreateWaterVertex
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 068h]
mov edi, eax
add esp, 8
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 068h]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 054h]
push ebx
push eax
call near ptr CWaterManager__CreateWaterVertex
lea edx, [esi + esi*4]
shl edx, 2
mov bx, word ptr [edx + unk_c22912]
lea ecx, [edi + edi*4]
shl ecx, 2
add esp, 018h
cmp bx, word ptr [ecx + unk_c22912]
jne short loc_6e7e28
mov dx, word ptr [edx + _ZN11CWaterLevel11m_aVerticesE]
cmp dx, word ptr [ecx + _ZN11CWaterLevel11m_aVerticesE]
jge short loc_6e7e22
mov ecx, esi
jmp short loc_6e7e73
loc_6e7e22:
mov ecx, edi
mov edx, esi
jmp short loc_6e7e75
loc_6e7e28:
lea ebp, [eax + eax*4]
shl ebp, 2
cmp bx, word ptr [ebp + unk_c22912]
jne short loc_6e7e57
mov cx, word ptr [edx + _ZN11CWaterLevel11m_aVerticesE]
cmp cx, word ptr [ebp + _ZN11CWaterLevel11m_aVerticesE]
jge short loc_6e7e4f
mov edx, eax
mov ecx, esi
mov eax, edi
jmp short loc_6e7e75
loc_6e7e4f:
mov ecx, eax
mov edx, esi
mov eax, edi
jmp short loc_6e7e75
loc_6e7e57:
mov dx, word ptr [ecx + _ZN11CWaterLevel11m_aVerticesE]
cmp dx, word ptr [ebp + _ZN11CWaterLevel11m_aVerticesE]
jge short loc_6e7e6f
mov edx, eax
mov ecx, edi
mov eax, esi
jmp short loc_6e7e75
loc_6e7e6f:
mov ecx, eax
mov eax, esi
loc_6e7e73:
mov edx, edi
loc_6e7e75:
mov esi, dword ptr ds:[_ZN11CWaterLevel22m_nNumOfWaterTrianglesE]
mov word ptr [esi*8 + _ZN11CWaterLevel12m_aTrianglesE], cx
mov cl, byte ptr [esp + 05Ch]
mov word ptr [esi*8 + unk_c22856], dx
mov word ptr [esi*8 + unk_c22858], ax
and byte ptr [esi*8 + unk_c2285a], 0FEh
xor eax, eax
test cl, 1
mov ax, word ptr [esi*8 + unk_c2285a]
je short loc_6e7eb3
and eax, 0FFFFFFFDh
jmp short loc_6e7eb6
loc_6e7eb3:
or eax, 2
loc_6e7eb6:
test cl, 2
mov word ptr [esi*8 + unk_c2285a], ax
je short loc_6e7ed7
or byte ptr [esi*8 + unk_c2285a], 4
inc esi
mov dword ptr ds:[_ZN11CWaterLevel22m_nNumOfWaterTrianglesE], esi
pop edi
pop esi
pop ebp
pop ebx
ret
loc_6e7ed7:
and byte ptr [esi*8 + unk_c2285a], 0FBh
inc esi
mov dword ptr ds:[_ZN11CWaterLevel22m_nNumOfWaterTrianglesE], esi
loc_6e7ee6:
pop edi
pop esi
pop ebp
pop ebx
ret
db 090h,090h,090h,090h,090h
.text ends
end
