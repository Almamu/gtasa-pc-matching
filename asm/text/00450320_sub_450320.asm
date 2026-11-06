.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _radToDeg:byte
extern fZero:byte
extern unk_858c48:byte
public sub_450320
public loc_450343
public loc_450357
public loc_450364
public loc_450381
public loc_4503c0
public loc_4503c4
public loc_4503c6
public loc_4503ce
public loc_4503d3
.text segment byte public use32 'CODE'
sub_450320:
sub esp, 028h
movzx edx, word ptr [esp + 02Ch]
mov eax, dword ptr [ecx + edx*4 + 0804h]
test eax, eax
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
jne short loc_450343
fld dword ptr ds:[fZero]
add esp, 028h
ret 4
loc_450343:
push esi
mov esi, dword ptr [esp + 030h]
shr esi, 010h
imul esi, esi, 01Ch
add esi, eax
mov al, byte ptr [esi + 018h]
test al, 0Fh
jne short loc_450364
loc_450357:
fld dword ptr ds:[fZero]
pop esi
add esp, 028h
ret 4
loc_450364:
push ebx
and eax, 0Fh
push ebp
lea ebx, [eax - 1]
xor ebp, ebp
test ebx, ebx
jle short loc_4503d3
movsx eax, word ptr [esi + 010h]
mov edx, dword ptr [ecx + edx*4 + 0DA4h]
push edi
lea edi, [edx + eax*2]
loc_450381:
movzx eax, word ptr [edi]
mov edx, eax
shr edx, 0Ah
cmp dword ptr [ecx + edx*4 + 0804h], 0
je short loc_4503c6
mov edx, dword ptr [ecx + edx*4 + 0924h]
and eax, 03FFh
imul eax, eax, 0Eh
add eax, edx
mov dx, word ptr [esp + 03Ch]
cmp word ptr [eax + 4], dx
jne short loc_4503c0
mov dx, word ptr [esp + 03Eh]
cmp word ptr [eax + 6], dx
jne short loc_4503c0
test byte ptr [eax + 0Bh], 038h
jmp short loc_4503c4
loc_4503c0:
test byte ptr [eax + 0Bh], 7
loc_4503c4:
jne short loc_4503ce
loc_4503c6:
inc ebp
add edi, 2
cmp ebp, ebx
jl short loc_450381
loc_4503ce:
mov edx, dword ptr [esp + 010h]
pop edi
loc_4503d3:
movsx eax, word ptr [esi + 010h]
mov edx, dword ptr [ecx + edx*4 + 0A44h]
add eax, ebp
mov eax, dword ptr [edx + eax*4]
mov dword ptr [esp + 038h], eax
movzx eax, ax
mov ecx, dword ptr [ecx + eax*4 + 0804h]
test ecx, ecx
pop ebp
pop ebx
je near ptr loc_450357
mov eax, dword ptr [esp + 030h]
movsx edx, word ptr [esi + 0Ah]
shr eax, 010h
imul eax, eax, 01Ch
add eax, ecx
movsx ecx, word ptr [esi + 8]
mov dword ptr [esp + 030h], ecx
movsx ecx, word ptr [esi + 0Ch]
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], edx
fmul dword ptr ds:[unk_858c48]
movsx edx, word ptr [eax + 8]
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], ecx
fmul dword ptr ds:[unk_858c48]
movsx ecx, word ptr [eax + 0Ah]
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 028h]
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], ecx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 0Ch]
movsx edx, word ptr [eax + 0Ch]
mov dword ptr [esp + 030h], edx
fild dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fld dword ptr [esp + 0Ch]
mov dword ptr [esp + 8], eax
fsub st(0), st(1)
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [esp + 0Ch], ecx
fstp st(0)
lea ecx, [esp + 8]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 010h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 8]
fchs
pop esi
fld dword ptr [esp + 8]
fpatan
fmul dword ptr ds:[_radToDeg]
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
