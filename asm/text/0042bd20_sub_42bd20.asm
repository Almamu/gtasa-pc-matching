.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ThePaths:byte
extern _ZN10CCollision10DistToLineEPK7CVectorS2_S2_:near
extern _ZN7CVector9NormaliseEv:near
extern dummy_44D890:near
extern dummy_44D8C0:near
extern dummy_44D8F0:near
extern dummy_44D910:near
extern fOne:byte
extern fTrainPlaneLODDistance:byte
extern unk_858a48:byte
extern unk_858b3c:byte
extern unk_858c48:byte
extern unk_858c80:byte
extern unk_858ff0:byte
extern unk_96f854:byte
extern unk_96fa94:byte
extern unk_970114:byte
public sub_42bd20
public loc_42bd54
public loc_42bd57
public loc_42bd72
public loc_42bd75
public loc_42bd92
public loc_42bdb1
public loc_42bddf
public loc_42bdef
public loc_42be05
public loc_42be17
public loc_42be42
public loc_42be4c
public loc_42be60
public loc_42be85
public loc_42beb0
public loc_42bec4
public loc_42bf61
public loc_42c01d
public loc_42c027
public loc_42c18b
public loc_42c18d
public loc_42c191
public loc_42c1a5
public loc_42c1cf
public loc_42c1f0
public loc_42c226
.text segment byte public use32 'CODE'
sub_42bd20:
sub esp, 09Ch
push ebx
mov ebx, dword ptr [esp + 0A4h]
mov eax, 0FFFFh
push ebp
mov word ptr [esp + 018h], ax
mov word ptr [esp + 01Ch], ax
mov eax, dword ptr [ebx + 014h]
test eax, eax
push esi
push edi
mov dword ptr [esp + 038h], 047C34FF3h
je short loc_42bd54
add eax, 030h
jmp short loc_42bd57
loc_42bd54:
lea eax, [ebx + 4]
loc_42bd57:
mov eax, dword ptr [eax]
push eax
mov ecx, offset ThePaths
call near ptr dummy_44D890
mov edi, eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_42bd72
add eax, 030h
jmp short loc_42bd75
loc_42bd72:
lea eax, [ebx + 4]
loc_42bd75:
mov ecx, dword ptr [eax + 4]
push ecx
mov ecx, offset ThePaths
call near ptr dummy_44D8C0
mov esi, eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_42bd92
lea ebp, [ebx + 4]
loc_42bd92:
push edi
mov ecx, offset ThePaths
call near ptr dummy_44D8F0
fsubr dword ptr [ebp]
mov eax, dword ptr [ebx + 014h]
test eax, eax
fstp dword ptr [esp + 014h]
lea ebp, [eax + 030h]
jne short loc_42bdb1
lea ebp, [ebx + 4]
loc_42bdb1:
push esi
mov ecx, offset ThePaths
call near ptr dummy_44D910
fsubr dword ptr [ebp + 4]
fld dword ptr [esp + 014h]
mov edx, edi
fcomp dword ptr ds:[unk_858a48]
mov dword ptr [esp + 018h], edi
mov ecx, esi
mov dword ptr [esp + 01Ch], esi
fnstsw ax
test ah, 5
jp short loc_42bddf
lea edx, [edi - 1]
loc_42bddf:
fcom dword ptr ds:[unk_858a48]
fnstsw ax
test ah, 5
jp short loc_42bdef
lea ecx, [esi - 1]
loc_42bdef:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858ff0]
fnstsw ax
test ah, 041h
jne short loc_42be05
inc edi
mov dword ptr [esp + 018h], edi
loc_42be05:
fcomp dword ptr ds:[unk_858ff0]
fnstsw ax
test ah, 041h
jne short loc_42be17
inc esi
mov dword ptr [esp + 01Ch], esi
loc_42be17:
xor eax, eax
test edx, edx
setl al
dec eax
and eax, edx
xor edx, edx
test ecx, ecx
setl dl
dec edx
and edx, ecx
mov esi, edx
mov edx, dword ptr [esp + 018h]
mov ecx, 7
cmp edx, ecx
mov dword ptr [esp + 060h], esi
jle short loc_42be42
mov dword ptr [esp + 018h], ecx
loc_42be42:
cmp dword ptr [esp + 01Ch], ecx
jle short loc_42be4c
mov dword ptr [esp + 01Ch], ecx
loc_42be4c:
cmp eax, dword ptr [esp + 018h]
mov ecx, eax
mov dword ptr [esp + 03Ch], ecx
jg near ptr loc_42c226
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_42be60:
mov eax, dword ptr [esp + 01Ch]
cmp esi, eax
jg near ptr loc_42c1f0
lea ecx, [ecx + esi*8]
sub eax, esi
lea edx, [ecx*4]
inc eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
loc_42be85:
mov ecx, dword ptr [edx + unk_96f854]
xor edi, edi
cmp ecx, edi
je near ptr loc_42c1cf
cmp dword ptr [edx + unk_970114], edi
mov dword ptr [esp + 02Ch], edi
jle near ptr loc_42c1cf
mov ecx, dword ptr [ebx + 014h]
mov dword ptr [esp + 028h], edi
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_42beb0:
mov edi, dword ptr [edx + unk_96f854]
add edi, dword ptr [esp + 028h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_42bec4
lea eax, [ebx + 4]
loc_42bec4:
movsx esi, word ptr [edi + 8]
mov dword ptr [esp + 010h], esi
movsx esi, word ptr [edi + 0Ah]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], esi
fmul dword ptr ds:[unk_858c48]
movsx esi, word ptr [edi + 0Ch]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], esi
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 09Ch]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 088h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 09Ch]
fsub dword ptr [eax + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 088h]
fmul dword ptr [esp + 088h]
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[fTrainPlaneLODDistance]
fnstsw ax
test ah, 5
jp near ptr loc_42c1a5
xor eax, eax
mov al, byte ptr [edi + 018h]
mov ebp, 0
and eax, 0Fh
mov dword ptr [esp + 050h], eax
jle near ptr loc_42c1a5
loc_42bf61:
movsx eax, word ptr [edi + 010h]
mov esi, dword ptr [edx + unk_96fa94]
add eax, ebp
mov ebx, dword ptr [esi + eax*4]
movzx eax, bx
mov eax, dword ptr [eax*4 + unk_96f854]
test eax, eax
mov dword ptr [esp + 010h], ebx
je near ptr loc_42c191
movsx edx, word ptr [edi + 8]
mov esi, ebx
shr esi, 010h
imul esi, esi, 01Ch
mov dword ptr [esp + 010h], edx
movsx edx, word ptr [edi + 0Ch]
fild dword ptr [esp + 010h]
add esi, eax
test ecx, ecx
fmul dword ptr ds:[unk_858c48]
movsx eax, word ptr [edi + 0Ah]
mov dword ptr [esp + 010h], eax
fstp dword ptr [esp + 064h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 068h]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 06Ch]
movsx eax, word ptr [esi + 0Ch]
movsx edx, word ptr [esi + 0Ah]
mov dword ptr [esp + 010h], eax
movsx eax, word ptr [esi + 8]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 070h]
fstp dword ptr [esp + 074h]
fst dword ptr [esp + 078h]
je short loc_42c01d
lea eax, [ecx + 030h]
jmp short loc_42c027
loc_42c01d:
mov eax, dword ptr [esp + 0B0h]
add eax, 4
loc_42c027:
mov ecx, dword ptr [eax]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858b3c]
mov dword ptr [esp + 054h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 058h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 06Ch]
mov dword ptr [esp + 05Ch], eax
fmul dword ptr ds:[unk_858b3c]
lea ecx, [esp + 054h]
push ecx
lea edx, [esp + 074h]
fstp dword ptr [esp + 07Ch]
push edx
fld dword ptr [esp + 064h]
lea eax, [esp + 06Ch]
fmul dword ptr ds:[unk_858b3c]
push eax
fstp dword ptr [esp + 068h]
call near ptr _ZN10CCollision10DistToLineEPK7CVectorS2_S2_
movsx ecx, word ptr [edi + 8]
fstp dword ptr [esp + 058h]
movsx edx, word ptr [edi + 0Ah]
movsx eax, word ptr [edi + 0Ch]
mov dword ptr [esp + 01Ch], ecx
movsx ecx, word ptr [esi + 8]
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], edx
fmul dword ptr ds:[unk_858c48]
movsx edx, word ptr [esi + 0Ah]
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], eax
fmul dword ptr ds:[unk_858c48]
movsx eax, word ptr [esi + 0Ch]
add esp, 0Ch
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 040h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 0A8h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 080h]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 084h]
fsub st(0), st(2)
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 080h]
fsub st(0), st(1)
fstp dword ptr [esp + 044h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 084h]
fsub dword ptr [esp + 0A8h]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 0B0h]
mov ecx, dword ptr [ecx + 014h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 044h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858c80]
fadd dword ptr [esp + 04Ch]
fcom dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_42c18b
mov dx, word ptr [esp + 014h]
fstp dword ptr [esp + 038h]
mov ax, word ptr [esp + 02Ch]
mov word ptr [esp + 020h], dx
mov word ptr [esp + 022h], ax
mov dword ptr [esp + 024h], ebx
jmp short loc_42c18d
loc_42c18b:
fstp st(0)
loc_42c18d:
mov edx, dword ptr [esp + 030h]
loc_42c191:
mov eax, dword ptr [esp + 050h]
inc ebp
cmp ebp, eax
jl near ptr loc_42bf61
mov ebx, dword ptr [esp + 0B0h]
loc_42c1a5:
mov eax, dword ptr [esp + 02Ch]
mov edi, dword ptr [esp + 028h]
mov esi, dword ptr [edx + unk_970114]
inc eax
add edi, 01Ch
cmp eax, esi
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 028h], edi
jl near ptr loc_42beb0
mov esi, dword ptr [esp + 060h]
mov eax, dword ptr [esp + 034h]
loc_42c1cf:
mov edi, dword ptr [esp + 014h]
add edx, 020h
add edi, 8
dec eax
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 014h], edi
mov dword ptr [esp + 034h], eax
jne near ptr loc_42be85
mov ecx, dword ptr [esp + 03Ch]
loc_42c1f0:
mov eax, dword ptr [esp + 018h]
inc ecx
cmp ecx, eax
mov dword ptr [esp + 03Ch], ecx
jle near ptr loc_42be60
mov ecx, dword ptr [esp + 0B4h]
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 0B8h]
pop edi
pop esi
mov dword ptr [ecx], edx
mov ecx, dword ptr [esp + 01Ch]
pop ebp
mov dword ptr [eax], ecx
pop ebx
add esp, 09Ch
ret
loc_42c226:
mov edx, dword ptr [esp + 0B4h]
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 0B8h]
pop edi
pop esi
mov dword ptr [edx], eax
mov edx, dword ptr [esp + 01Ch]
pop ebp
mov dword ptr [ecx], edx
pop ebx
add esp, 09Ch
ret
db 090h,090h,090h,090h,090h
.text ends
end
