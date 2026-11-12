.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_:near
extern _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_:near
extern fOne:byte
public sub_6ecf00
public loc_6ed2e6
.text segment byte public use32 'CODE'
sub_6ecf00:
sub esp, 054h
mov eax, dword ptr [esp + 08Ch]
push ebx
push ebp
mov ebp, dword ptr [esp + 060h]
push esi
push edi
mov edi, dword ptr [esp + 06Ch]
mov edx, ebp
sub edx, edi
cmp edi, eax
mov dword ptr [esp + 06Ch], edx
fild dword ptr [esp + 06Ch]
jne near ptr loc_6ed2e6
mov esi, dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 0A0h]
mov eax, dword ptr [esp + 070h]
sub esi, edi
mov dword ptr [esp + 010h], esi
fidiv dword ptr [esp + 010h]
sub eax, ecx
sub esp, 010h
xor bl, bl
mov byte ptr [esp + 050h], bl
mov byte ptr [esp + 051h], bl
mov byte ptr [esp + 060h], bl
mov byte ptr [esp + 061h], bl
fld dword ptr ds:[fOne]
imul eax, edx
fsub st(0), st(1)
fst dword ptr [esp + 07Ch]
fmul dword ptr [esp + 0B4h]
fld dword ptr [esp + 09Ch]
cdq
fmul st(0), st(2)
idiv esi
fst dword ptr [esp + 020h]
fadd st(0), st(1)
fst dword ptr [esp + 030h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 0B8h]
fld dword ptr [esp + 0A0h]
fmul st(0), st(3)
fst dword ptr [esp + 028h]
fadd st(0), st(1)
fst dword ptr [esp + 034h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 0BCh]
mov edx, dword ptr [esp + 0B4h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0A4h]
fmul st(0), st(3)
fst dword ptr [esp + 02Ch]
fadd dword ptr [esp + 024h]
fst dword ptr [esp + 038h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 084h]
fmul st(0), st(3)
fadd st(0), st(2)
fst dword ptr [esp + 03Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 088h]
fmul st(0), st(3)
mov esi, eax
fadd st(0), st(1)
mov eax, esp
mov dword ptr [eax], edx
mov edx, dword ptr [esp + 0B8h]
fst dword ptr [esp + 040h]
mov dword ptr [eax + 4], edx
fstp st(2)
mov edx, dword ptr [esp + 0BCh]
fstp st(0)
mov dword ptr [eax + 8], edx
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 0C0h]
fmul dword ptr [esp + 08Ch]
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 0ACh]
mov edx, dword ptr [esp + 044h]
fadd dword ptr [esp + 024h]
push ecx
add esi, ecx
push eax
mov eax, dword ptr [esp + 050h]
fst dword ptr [esp + 02Ch]
sub esp, 010h
fstp dword ptr [esp + 074h]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov eax, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 06Ch]
push esi
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 074h]
push ebp
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
push esi
push edi
mov dword ptr [ecx + 0Ch], eax
call near ptr _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_
fld dword ptr [esp + 0B4h]
fmul dword ptr [esp + 0BCh]
mov ecx, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 070h]
fadd dword ptr [esp + 058h]
mov dword ptr [esp + 08Ch], ecx
mov ecx, dword ptr [esp + 074h]
mov dword ptr [esp + 07Ch], ecx
fst dword ptr [esp + 058h]
mov dword ptr [esp + 090h], edx
mov edx, dword ptr [esp + 078h]
fstp dword ptr [esp + 09Ch]
fld dword ptr [esp + 0B4h]
mov dword ptr [esp + 094h], eax
fmul dword ptr [esp + 0C0h]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 080h], edx
mov edx, dword ptr [esp + 08Ch]
fadd dword ptr [esp + 060h]
mov dword ptr [esp + 084h], eax
mov eax, dword ptr [esp + 090h]
add esp, 038h
mov ecx, esp
fst dword ptr [esp + 024h]
mov dword ptr [ecx], edx
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 05Ch]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 044h]
fadd dword ptr [esp + 02Ch]
mov byte ptr [esp + 060h], bl
mov byte ptr [esp + 061h], bl
mov eax, dword ptr [esp + 060h]
mov dword ptr [ecx + 0Ch], eax
fst dword ptr [esp + 0ACh]
mov eax, dword ptr [esp + 048h]
fstp dword ptr [esp + 06Ch]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 074h]
mov byte ptr [esp + 060h], bl
mov byte ptr [esp + 061h], bl
mov eax, dword ptr [esp + 060h]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 078h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], eax
mov byte ptr [esp + 090h], bl
mov byte ptr [esp + 091h], bl
mov eax, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
sub esp, 010h
mov edx, dword ptr [esp + 0B4h]
mov eax, dword ptr [esp + 0B8h]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0BCh]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0C0h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 0B0h]
push esi
push ecx
push ebp
push edi
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
mov edx, dword ptr [esp + 070h]
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
mov dword ptr [esp + 0A4h], edx
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 094h], edx
mov dword ptr [esp + 0ACh], ecx
mov ecx, dword ptr [esp + 0ECh]
mov dword ptr [esp + 0A8h], eax
mov eax, dword ptr [esp + 064h]
add esp, 040h
mov dword ptr [esp + 05Ch], ecx
mov ecx, dword ptr [esp + 068h]
mov edx, esp
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 09Ch]
push esi
push ebp
sub esp, 010h
mov byte ptr [esp + 088h], bl
mov byte ptr [esp + 089h], bl
mov ecx, dword ptr [esp + 088h]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 0B8h]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0BCh]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0C0h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 098h]
mov dword ptr [edx + 0Ch], ecx
mov edx, dword ptr [esp + 0ACh]
push eax
push edx
mov edx, dword ptr [esp + 074h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 8], edx
push eax
mov byte ptr [esp + 094h], bl
mov byte ptr [esp + 095h], bl
mov edx, dword ptr [esp + 094h]
push ebp
mov dword ptr [ecx + 0Ch], edx
call near ptr _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_
add esp, 048h
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret
loc_6ed2e6:
mov ecx, dword ptr [esp + 084h]
mov esi, ecx
sub esi, edi
mov dword ptr [esp + 010h], esi
fidiv dword ptr [esp + 010h]
mov ebx, dword ptr [esp + 070h]
mov eax, dword ptr [esp + 0A0h]
sub eax, ebx
sub esp, 010h
fstp dword ptr [esp + 0ACh]
imul eax, edx
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 0ACh]
fld dword ptr [esp + 0B4h]
fmul dword ptr [esp + 0ACh]
fld st(1)
fmul dword ptr [esp + 09Ch]
cdq
idiv esi
fadd st(0), st(1)
fst dword ptr [esp + 040h]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 0B8h]
fmul dword ptr [esp + 0ACh]
fld st(2)
fmul dword ptr [esp + 0A0h]
fadd st(0), st(1)
fst dword ptr [esp + 03Ch]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 0ACh]
fstp dword ptr [esp + 07Ch]
mov edx, dword ptr [esp + 0B4h]
fld st(2)
fmul dword ptr [esp + 0A4h]
fadd dword ptr [esp + 07Ch]
fst dword ptr [esp + 024h]
fstp dword ptr [esp + 06Ch]
fld st(2)
fmul dword ptr [esp + 084h]
fstp dword ptr [esp + 038h]
fxch st(1)
fadd dword ptr [esp + 038h]
fst dword ptr [esp + 02Ch]
fstp dword ptr [esp + 054h]
fld st(1)
fmul dword ptr [esp + 088h]
fstp dword ptr [esp + 034h]
fadd dword ptr [esp + 034h]
mov esi, eax
mov eax, esp
mov dword ptr [eax], edx
fst dword ptr [esp + 028h]
mov edx, dword ptr [esp + 0B8h]
fstp dword ptr [esp + 058h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 0BCh]
fmul dword ptr [esp + 08Ch]
mov dword ptr [eax + 8], edx
mov edx, dword ptr [esp + 0C0h]
mov dword ptr [eax + 0Ch], edx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 0B0h]
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 030h]
push eax
mov eax, dword ptr [esp + 068h]
add esi, ebx
xor bl, bl
fst dword ptr [esp + 080h]
push ecx
fstp dword ptr [esp + 064h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 080h]
mov byte ptr [esp + 088h], bl
mov byte ptr [esp + 089h], bl
mov byte ptr [esp + 078h], bl
mov byte ptr [esp + 079h], bl
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 0Ch], eax
mov edx, dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 070h]
push esi
push ecx
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
push esi
push ebp
mov dword ptr [ecx + 0Ch], eax
call near ptr _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_
fld dword ptr [esp + 0D4h]
fmul dword ptr [esp + 0E4h]
mov ecx, dword ptr [esp + 078h]
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 05Ch]
fadd dword ptr [esp + 070h]
mov dword ptr [esp + 09Ch], ecx
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 08Ch], ecx
mov dword ptr [esp + 0A0h], edx
fst dword ptr [esp + 058h]
mov edx, dword ptr [esp + 060h]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 0D8h]
mov dword ptr [esp + 0A4h], eax
fmul dword ptr [esp + 0E4h]
mov eax, dword ptr [esp + 0B4h]
mov dword ptr [esp + 090h], edx
mov edx, dword ptr [esp + 09Ch]
fadd dword ptr [esp + 06Ch]
mov dword ptr [esp + 094h], eax
mov eax, dword ptr [esp + 0A0h]
add esp, 038h
mov ecx, esp
fst dword ptr [esp + 024h]
mov dword ptr [ecx], edx
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 06Ch]
fld dword ptr [esp + 0A4h]
fmul dword ptr [esp + 0ACh]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 054h]
fadd dword ptr [esp + 030h]
mov byte ptr [esp + 070h], bl
mov byte ptr [esp + 071h], bl
mov eax, dword ptr [esp + 070h]
mov dword ptr [ecx + 0Ch], eax
fst dword ptr [esp + 0ACh]
mov eax, dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 06Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 0ACh]
mov byte ptr [esp + 070h], bl
mov byte ptr [esp + 071h], bl
mov eax, dword ptr [esp + 070h]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 0B0h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0C4h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0C8h]
mov byte ptr [esp + 070h], bl
mov byte ptr [esp + 071h], bl
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 068h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 07Ch]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 080h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 0C4h]
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 0B0h]
push esi
push ecx
push edx
push ebp
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
mov eax, dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 0BCh]
mov dword ptr [esp + 0A4h], eax
mov eax, dword ptr [esp + 060h]
mov dword ptr [esp + 0A8h], ecx
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 0ACh], edx
mov edx, dword ptr [esp + 0ECh]
mov dword ptr [esp + 094h], eax
mov dword ptr [esp + 098h], ecx
mov ecx, dword ptr [esp + 0A4h]
add esp, 040h
mov dword ptr [esp + 05Ch], edx
mov edx, dword ptr [esp + 068h]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 06Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esp + 054h]
push esi
push ebp
sub esp, 010h
mov byte ptr [esp + 088h], bl
mov byte ptr [esp + 089h], bl
mov edx, dword ptr [esp + 088h]
mov dword ptr [eax + 0Ch], edx
mov edx, dword ptr [esp + 070h]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 074h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov byte ptr [esp + 078h], bl
mov byte ptr [esp + 079h], bl
mov edx, dword ptr [esp + 078h]
mov dword ptr [eax + 0Ch], edx
mov eax, dword ptr [esp + 098h]
mov edx, dword ptr [esp + 09Ch]
push eax
push ebp
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0B8h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 0BCh]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 0C0h]
push eax
push edi
mov dword ptr [ecx + 0Ch], edx
call near ptr _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_
add esp, 048h
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
