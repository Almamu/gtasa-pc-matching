.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _radToDeg:byte
extern unk_858b3c:byte
extern unk_858c48:byte
extern unk_859aa4:byte
public _ZN9CPathFind26FindNodePairClosestToCoorsE7CVectorhP12CNodeAddressS2_Pfffbbb
public loc_44ff20
public loc_44ff53
public loc_44ff64
public loc_44ff68
public loc_44ff80
public loc_44ff95
public loc_450050
public loc_45008b
public loc_450140
public loc_450152
public loc_45016d
public loc_4502e9
.text segment byte public use32 'CODE'
_ZN9CPathFind26FindNodePairClosestToCoorsE7CVectorhP12CNodeAddressS2_Pfffbbb:
sub esp, 060h
fld dword ptr ds:[unk_859aa4]
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov cl, byte ptr [esp + 0A0h]
mov eax, 0FFFFh
lea esi, [edi + 010C4h]
mov dword ptr [esp + 038h], edi
mov word ptr [esp + 010h], ax
mov word ptr [esp + 014h], ax
mov dword ptr [esp + 018h], 0
mov dword ptr [esp + 01Ch], esi
jmp short loc_44ff20
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_44ff20:
mov edx, dword ptr [esi - 08C0h]
test edx, edx
je near ptr loc_45016d
movzx eax, byte ptr [esp + 080h]
sub eax, 0
je short loc_44ff53
dec eax
jne short loc_44ff64
mov ebp, dword ptr [esi]
mov eax, dword ptr [esi - 0120h]
mov dword ptr [esp + 020h], ebp
mov dword ptr [esp + 0A0h], eax
jmp short loc_44ff68
loc_44ff53:
mov eax, dword ptr [esi]
xor ebp, ebp
mov dword ptr [esp + 020h], ebp
mov dword ptr [esp + 0A0h], eax
jmp short loc_44ff68
loc_44ff64:
mov ebp, dword ptr [esp + 020h]
loc_44ff68:
cmp ebp, dword ptr [esp + 0A0h]
jge near ptr loc_45016d
mov eax, ebp
imul eax, eax, 01Ch
lea ebx, [eax + edx*1 + 0Ah]
mov edi, edi
loc_44ff80:
mov al, byte ptr [esp + 098h]
test al, al
je short loc_44ff95
test byte ptr [ebx + 0Eh], 020h
jne near ptr loc_450152
loc_44ff95:
mov dl, byte ptr [ebx + 0Eh]
mov al, dl
shr al, 7
db 03Ah,0C8h ; cmp cl, al
jne near ptr loc_450152
movsx eax, word ptr [ebx - 2]
mov dword ptr [esp + 034h], eax
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 058h], eax
movsx eax, word ptr [ebx]
mov dword ptr [esp + 034h], eax
movsx eax, word ptr [ebx + 2]
fild dword ptr [esp + 034h]
mov dword ptr [esp + 034h], eax
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 028h]
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 02Ch]
fsub dword ptr [esp + 07Ch]
fabs
fmul dword ptr ds:[unk_858b3c]
fxch st(1)
fsub dword ptr [esp + 078h]
fabs
fxch st(1)
fxch st(1)
faddp st(1), st(0)
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 074h]
fabs
fst dword ptr [esp + 034h]
faddp st(1), st(0)
fst dword ptr [esp + 030h]
fcomp st(1)
fnstsw ax
test ah, 5
jp near ptr loc_450152
mov eax, edx
and eax, 0Fh
jle near ptr loc_450152
movsx edx, word ptr [ebx + 6]
mov esi, dword ptr [esp + 01Ch]
mov esi, dword ptr [esi - 0680h]
lea edi, [esi + edx*4]
mov dword ptr [esp + 034h], eax
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_450050:
mov esi, dword ptr [edi]
mov edx, dword ptr [esp + 038h]
movzx eax, si
mov edx, dword ptr [edx + eax*4 + 0804h]
test edx, edx
mov dword ptr [esp + 03Ch], esi
je near ptr loc_450140
mov eax, esi
shr eax, 010h
imul eax, eax, 01Ch
add eax, edx
mov dl, byte ptr [esp + 098h]
test dl, dl
je short loc_45008b
test byte ptr [eax + 018h], 020h
jne near ptr loc_450140
loc_45008b:
mov dl, byte ptr [eax + 018h]
shr dl, 7
db 03Ah,0CAh ; cmp cl, dl
jne near ptr loc_450140
movsx edx, word ptr [eax + 8]
mov dword ptr [esp + 03Ch], edx
movsx edx, word ptr [eax + 0Ah]
fild dword ptr [esp + 03Ch]
movsx eax, word ptr [eax + 0Ch]
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr [esp + 028h]
fild dword ptr [esp + 03Ch]
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 044h], edx
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 048h], eax
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 044h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 06Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 04Ch]
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [esp + 090h]
fnstsw ax
test ah, 041h
jne short loc_450140
mov dx, word ptr [esp + 018h]
fstp st(0)
fld dword ptr [esp + 030h]
mov word ptr [esp + 010h], dx
mov word ptr [esp + 012h], bp
mov dword ptr [esp + 014h], esi
loc_450140:
mov eax, dword ptr [esp + 034h]
add edi, 4
dec eax
mov dword ptr [esp + 034h], eax
jne near ptr loc_450050
loc_450152:
mov eax, dword ptr [esp + 0A0h]
inc ebp
add ebx, 01Ch
cmp ebp, eax
jl near ptr loc_44ff80
mov edi, dword ptr [esp + 038h]
mov esi, dword ptr [esp + 01Ch]
loc_45016d:
mov eax, dword ptr [esp + 018h]
inc eax
add esi, 4
cmp eax, 048h
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], esi
jl near ptr loc_44ff20
fcomp dword ptr [esp + 094h]
fnstsw ax
test ah, 5
jp near ptr loc_4502e9
mov eax, dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 088h]
mov dword ptr [eax], ecx
mov eax, dword ptr [esp + 014h]
mov dword ptr [edx], eax
movzx edx, word ptr [esp + 016h]
movzx eax, word ptr [esp + 012h]
imul edx, edx, 01Ch
movzx ecx, cx
imul eax, eax, 01Ch
mov ebx, dword ptr [edi + ecx*4 + 0804h]
movzx ecx, word ptr [esp + 014h]
mov esi, dword ptr [edi + ecx*4 + 0804h]
movsx ecx, word ptr [edx + esi*1 + 8]
add edx, esi
mov dword ptr [esp + 098h], ecx
movsx ecx, word ptr [edx + 0Ah]
fild dword ptr [esp + 098h]
movsx edx, word ptr [edx + 0Ch]
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 098h], ecx
movsx ecx, word ptr [eax + ebx*1 + 8]
fild dword ptr [esp + 098h]
mov dword ptr [esp + 098h], edx
movsx edx, word ptr [eax + ebx*1 + 0Ah]
fmul dword ptr ds:[unk_858c48]
add eax, ebx
fild dword ptr [esp + 098h]
mov dword ptr [esp + 098h], ecx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 06Ch]
fild dword ptr [esp + 098h]
mov dword ptr [esp + 098h], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 098h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 078h]
movsx eax, word ptr [eax + 0Ch]
mov dword ptr [esp + 098h], eax
fild dword ptr [esp + 098h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 07Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
fld dword ptr [esp + 078h]
mov dword ptr [esp + 074h], ecx
fsub st(0), st(1)
lea ecx, [esp + 074h]
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fstp st(0)
mov dword ptr [esp + 078h], edx
fstp st(0)
fld dword ptr [esp + 07Ch]
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [esp + 07Ch], eax
mov dword ptr [esp + 07Ch], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 074h]
fchs
fld dword ptr [esp + 078h]
fpatan
fmul dword ptr ds:[_radToDeg]
mov ecx, dword ptr [esp + 08Ch]
pop edi
pop esi
pop ebp
fstp dword ptr [ecx]
pop ebx
add esp, 060h
ret 030h
loc_4502e9:
mov edx, dword ptr [esp + 084h]
mov eax, dword ptr [esp + 088h]
mov ecx, dword ptr [esp + 08Ch]
pop edi
pop esi
mov word ptr [edx], 0FFFFh
pop ebp
mov word ptr [eax], 0FFFFh
mov dword ptr [ecx], 0
pop ebx
add esp, 060h
ret 030h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
