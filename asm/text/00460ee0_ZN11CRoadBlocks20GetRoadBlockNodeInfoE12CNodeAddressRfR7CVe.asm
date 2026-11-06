.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern unk_858c48:byte
extern unk_858c80:byte
extern unk_96f854:byte
extern unk_96f974:byte
extern unk_96fdf4:byte
public _ZN11CRoadBlocks20GetRoadBlockNodeInfoE12CNodeAddressRfR7CVector
public loc_460f91
public loc_46100d
.text segment byte public use32 'CODE'
_ZN11CRoadBlocks20GetRoadBlockNodeInfoE12CNodeAddressRfR7CVector:
mov eax, dword ptr [esp + 4]
movzx ecx, word ptr [esp + 4]
shr eax, 010h
imul eax, eax, 01Ch
shl ecx, 2
mov edx, dword ptr [ecx + unk_96f854]
mov ecx, dword ptr [ecx + unk_96fdf4]
add eax, edx
movsx eax, word ptr [eax + 010h]
lea eax, [ecx + eax*2]
mov cx, word ptr [eax]
push esi
mov si, word ptr [eax + 2]
movzx eax, cx
mov edx, eax
shr edx, 0Ah
shl edx, 2
mov ecx, dword ptr [edx + unk_96f854]
test ecx, ecx
push edi
je near ptr loc_46100d
movzx ecx, si
mov esi, ecx
shr esi, 0Ah
shl esi, 2
mov edi, dword ptr [esi + unk_96f854]
test edi, edi
je near ptr loc_46100d
mov edi, dword ptr [edx + unk_96f974]
mov edx, dword ptr [esi + unk_96f974]
and ecx, 03FFh
imul ecx, ecx, 0Eh
add ecx, edx
movzx edx, byte ptr [ecx + 0Bh]
and eax, 03FFh
imul eax, eax, 0Eh
mov esi, edx
shr esi, 3
and edx, 7
add eax, edi
and esi, 7
add esi, edx
movzx edx, byte ptr [eax + 0Bh]
mov edi, edx
shr edi, 3
and edi, 7
and edx, 7
add edx, edi
cmp edx, esi
mov dword ptr [esp + 0Ch], edx
jg short loc_460f91
mov dword ptr [esp + 0Ch], esi
loc_460f91:
fild dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [edx]
movsx edx, word ptr [ecx]
movsx ecx, word ptr [ecx + 2]
mov dword ptr [esp + 0Ch], edx
movsx edx, word ptr [eax]
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], edx
fmul dword ptr ds:[unk_858c48]
movsx edx, word ptr [eax + 2]
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], ecx
fmul dword ptr ds:[unk_858c48]
mov ecx, dword ptr [esp + 014h]
fsubp st(1), st(0)
mov dword ptr [ecx + 8], 0
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858c48]
fsubp st(1), st(0)
fstp dword ptr [ecx]
fchs
fstp dword ptr [ecx + 4]
call near ptr _ZN7CVector9NormaliseEv
pop edi
mov al, 1
pop esi
ret
loc_46100d:
pop edi
xor al, al
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
