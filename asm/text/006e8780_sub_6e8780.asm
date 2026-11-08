.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern __ftol2:near
extern _floor:near
extern fOne:byte
extern fZero:byte
extern sub_6e6ef0:near
extern _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv:near
extern unk_858b1c:byte
extern unk_858b90:byte
extern unk_858cec:byte
extern unk_858f34:byte
extern unk_859018:byte
extern unk_872004:byte
extern unk_8d37d0:byte
extern unk_8d3808:byte
extern unk_8d380c:byte
extern unk_8d3810:byte
extern unk_8d3834:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c1f960:byte
extern unk_c1f968:byte
extern unk_c20168:byte
extern unk_c20968:byte
extern unk_c2116c:byte
extern unk_c2116d:byte
extern unk_c2116e:byte
extern unk_c21170:byte
extern unk_c21174:byte
extern unk_c21178:byte
extern unk_c2117c:byte
extern unk_c21180:byte
extern unk_c21184:byte
extern unk_c278d4:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
public sub_6e8780
public loc_6e887a
public loc_6e8939
public loc_6e8981
public loc_6e89a5
public loc_6e89d7
public loc_6e89e5
public loc_6e89ea
public loc_6e8a40
public loc_6e8a90
public loc_6e8b48
public loc_6e8b6b
public loc_6e8c13
public loc_6e8c7d
public loc_6e8dbe
public loc_6e8dc2
public loc_6e8e21
public loc_6e8e55
public loc_6e8e90
public loc_6e8ebd
.text segment byte public use32 'CODE'
sub_6e8780:
sub esp, 09Ch
push esi
push edi
xor edi, edi
mov dword ptr ds:[unk_c1f960], edi
call near ptr _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv
fild dword ptr [esp + 0FCh]
mov ecx, dword ptr [esp + 0A8h]
mov eax, dword ptr [esp + 0D8h]
cmp ecx, eax
fdivr dword ptr ds:[fOne]
jne near ptr loc_6e887a
mov eax, dword ptr [esp + 0B0h]
fld dword ptr [esp + 0C8h]
fsub dword ptr [esp + 0B0h]
mov dword ptr [esp + 070h], eax
mov eax, dword ptr [esp + 0C0h]
sub eax, ecx
cdq
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [esp + 0FCh]
idiv ecx
mov esi, dword ptr [esp + 0ACh]
fmul st(0), st(1)
mov dword ptr [esp + 010h], esi
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 0E0h]
fsub dword ptr [esp + 0B0h]
fmul st(0), st(1)
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 0CCh]
fsub dword ptr [esp + 0B4h]
fmul st(0), st(1)
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 0E4h]
fsub dword ptr [esp + 0B4h]
fmul st(0), st(1)
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [esp + 0DCh]
fstp dword ptr [esp + 054h]
sub eax, esi
fld dword ptr [esp + 0D0h]
cdq
fsub dword ptr [esp + 0B8h]
idiv ecx
mov ecx, dword ptr [esp + 0B4h]
mov edx, dword ptr [esp + 0B8h]
fmul st(0), st(1)
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 0E8h]
fsub dword ptr [esp + 0B8h]
jmp near ptr loc_6e8939
loc_6e887a:
mov eax, dword ptr [esp + 0C8h]
fld dword ptr [esp + 0B0h]
fsub dword ptr [esp + 0C8h]
mov edx, dword ptr [esp + 0C0h]
mov dword ptr [esp + 070h], eax
mov eax, ecx
mov ecx, dword ptr [esp + 0FCh]
sub eax, edx
mov dword ptr [esp + 02Ch], edx
cdq
idiv ecx
mov esi, dword ptr [esp + 0C4h]
fmul st(0), st(1)
mov dword ptr [esp + 010h], esi
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 0E0h]
fsub dword ptr [esp + 0C8h]
fmul st(0), st(1)
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 0B4h]
fsub dword ptr [esp + 0CCh]
fmul st(0), st(1)
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 0E4h]
fsub dword ptr [esp + 0CCh]
fmul st(0), st(1)
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [esp + 0DCh]
fstp dword ptr [esp + 054h]
sub eax, esi
fld dword ptr [esp + 0B8h]
cdq
fsub dword ptr [esp + 0D0h]
idiv ecx
mov ecx, dword ptr [esp + 0CCh]
mov edx, dword ptr [esp + 0D0h]
fmul st(0), st(1)
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 0E8h]
fsub dword ptr [esp + 0D0h]
loc_6e8939:
fmul st(0), st(1)
mov dword ptr [esp + 060h], eax
mov eax, dword ptr [esp + 0F0h]
sub eax, edi
fstp dword ptr [esp + 04Ch]
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [esp + 050h], edx
fstp st(0)
je short loc_6e8981
dec eax
jne short loc_6e89d7
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c2117c]
fstp dword ptr [esp + 0Ch]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c21178]
jmp short loc_6e89a5
loc_6e8981:
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21184]
fstp dword ptr [esp + 0Ch]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21180]
loc_6e89a5:
fstp dword ptr [esp + 8]
sub esp, 8
fld dword ptr [esp + 014h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 010h]
add esp, 8
fstp dword ptr [esp + 8]
loc_6e89d7:
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, edi
je short loc_6e89e5
add eax, 030h
jmp short loc_6e89ea
loc_6e89e5:
mov eax, offset unk_b6f02c
loc_6e89ea:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 098h], ecx
mov ecx, dword ptr [esp + 0FCh]
mov dword ptr [esp + 09Ch], edx
xor edx, edx
cmp ecx, edi
mov dword ptr [esp + 0A0h], eax
mov dword ptr [esp + 030h], edx
jl near ptr loc_6e8ebd
push ebx
push ebp
mov ebp, dword ptr ds:[unk_c1f960]
mov dword ptr [esp + 028h], edi
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov dword ptr [esp + 018h], esi
mov esi, dword ptr ds:[TempBufferIndicesStored]
mov dword ptr [esp + 050h], ecx
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_6e8a40:
xor eax, eax
cmp ecx, eax
mov dword ptr [esp + 030h], eax
jl near ptr loc_6e8e55
fild dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 034h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 02Ch], ecx
fmul st(0), st(1)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 05Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 080h]
fmul dword ptr [esp + 054h]
fstp dword ptr [esp + 084h]
fild dword ptr [esp + 018h]
fstp dword ptr [esp + 044h]
jmp short loc_6e8a90
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_6e8a90:
fild dword ptr [esp + 030h]
fld dword ptr [esp + 04Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 07Ch]
fadd dword ptr [esp + 078h]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 06Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 080h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 074h]
fadd dword ptr [esp + 084h]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 08Ch]
fild dword ptr [esp + 02Ch]
fst dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fld dword ptr [esp + 0A0h]
fsub st(0), st(2)
fstp dword ptr [esp + 090h]
fld dword ptr [esp + 0A4h]
fsub st(0), st(1)
fstp dword ptr [esp + 094h]
fstp st(0)
fstp st(0)
fld dword ptr ds:[fOne]
fld dword ptr [esp + 094h]
fmul dword ptr [esp + 094h]
fld dword ptr [esp + 090h]
fmul dword ptr [esp + 090h]
faddp st(1), st(0)
fsqrt
fidiv dword ptr ds:[unk_8d37d0]
fst dword ptr [esp + 048h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6e8b48
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_6e8b6b
loc_6e8b48:
fld dword ptr [esp + 048h]
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 041h
jne short loc_6e8b6b
fstp st(0)
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 048h]
fmul dword ptr ds:[unk_858b90]
loc_6e8b6b:
mov eax, dword ptr [esp + 0F8h]
sub eax, 0
je near ptr loc_6e8c7d
dec eax
fstp st(0)
je near ptr loc_6e8c13
dec eax
jne near ptr loc_6e8dc2
fild dword ptr [esp + 024h]
mov edx, dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 044h]
lea ebx, [edi + edi*8]
fmul dword ptr ds:[unk_8d3834]
shl ebx, 2
fadd dword ptr ds:[unk_c21174]
fstp dword ptr [ebx + unk_c4d974]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8d3834]
fadd dword ptr ds:[unk_c21170]
fstp dword ptr [ebx + unk_c4d978]
fld dword ptr [esp + 040h]
mov dword ptr [ebx + TempVertexBuffer], edx
fadd dword ptr ds:[unk_858b1c]
mov dword ptr [ebx + unk_c4d95c], eax
fstp dword ptr [ebx + unk_c4d960]
fild dword ptr ds:[unk_8d3810]
fmul dword ptr [esp + 09Ch]
call near ptr __ftol2
movzx eax, al
mov ecx, eax
or ecx, 0FFFFFF00h
shl ecx, 8
or ecx, eax
shl ecx, 8
or ecx, eax
mov dword ptr [ebx + unk_c4d970], ecx
jmp near ptr loc_6e8dbe
loc_6e8c13:
fild dword ptr [esp + 024h]
movzx ecx, byte ptr [ebp + unk_c20968]
mov ebx, dword ptr ds:[unk_8d380c]
lea eax, [edi + edi*8]
fmul dword ptr ds:[unk_858cec]
shl eax, 2
shl ebx, 8
or ecx, ebx
fadd dword ptr [esp + 014h]
movzx ebx, byte ptr [ebp + unk_c20168]
shl ecx, 8
fstp dword ptr [eax + unk_c4d974]
or ecx, ebx
fild dword ptr [esp + 028h]
movzx ebx, byte ptr [ebp + unk_c1f968]
shl ecx, 8
fmul dword ptr ds:[unk_858cec]
or ecx, ebx
inc ebp
mov dword ptr ds:[unk_c1f960], ebp
fadd dword ptr [esp + 010h]
fstp dword ptr [eax + unk_c4d978]
mov dword ptr [eax + unk_c4d970], ecx
jmp near ptr loc_6e8dc2
loc_6e8c7d:
fld dword ptr [esp + 08Ch]
push offset unk_c278d4
lea edx, [esp + 0A0h]
fmul st(0), st(1)
push edx
mov edx, dword ptr [esp + 020h]
lea eax, [esp + 090h]
push eax
mov eax, dword ptr [esp + 038h]
lea ecx, [esp + 04Ch]
push ecx
sub esp, 8
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp]
push edx
push eax
call near ptr sub_6e6ef0
fild dword ptr [esp + 044h]
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov ecx, dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_859018]
mov edx, dword ptr [esp + 064h]
mov eax, dword ptr [esp + 060h]
lea esi, [edi + edi*8]
fadd dword ptr [esp + 034h]
shl esi, 2
add esp, 020h
mov dword ptr [esp + 088h], 03F13B646h
fstp dword ptr [esi + unk_c4d974]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr [esp + 010h]
fstp dword ptr [esi + unk_c4d978]
mov dword ptr [esi + TempVertexBuffer], ecx
movzx ecx, byte ptr ds:[unk_c2116c]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esi + unk_c4d95c], edx
mov dword ptr [esi + unk_c4d960], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_c2116d]
mov dword ptr [esp + 020h], edx
mov bl, al
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
mov byte ptr [esp + 01Fh], al
movzx eax, byte ptr ds:[unk_c2116e]
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
mov edx, dword ptr ds:[unk_8d3808]
shl edx, 8
movzx ecx, bl
or edx, ecx
mov cl, byte ptr [esp + 01Fh]
shl edx, 8
movzx ebp, cl
or edx, ebp
movzx ebp, al
shl edx, 8
or edx, ebp
mov ebp, dword ptr ds:[unk_c1f960]
mov byte ptr [ebp + unk_c20968], bl
mov byte ptr [ebp + unk_c20168], cl
mov byte ptr [ebp + unk_c1f968], al
inc ebp
mov dword ptr [esi + unk_c4d970], edx
mov esi, dword ptr ds:[TempBufferIndicesStored]
mov dword ptr ds:[unk_c1f960], ebp
loc_6e8dbe:
mov edx, dword ptr [esp + 038h]
loc_6e8dc2:
test edx, edx
je short loc_6e8e21
mov eax, dword ptr [esp + 030h]
test eax, eax
je short loc_6e8e21
mov word ptr [esi*2 + TempBufferRenderIndexList], di
lea eax, [edi - 1]
mov word ptr [esi*2 + unk_c4b95a], ax
mov eax, dword ptr [esp + 0104h]
mov ecx, edx
sub ecx, eax
lea eax, [ecx + edi*1]
lea ecx, [eax - 3]
mov word ptr [esi*2 + unk_c4b95c], cx
add esi, 3
mov word ptr [esi*2 + TempBufferRenderIndexList], di
add eax, -2
mov word ptr [esi*2 + unk_c4b95a], ax
mov word ptr [esi*2 + unk_c4b95c], cx
add esi, 3
mov dword ptr ds:[TempBufferIndicesStored], esi
loc_6e8e21:
mov eax, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 030h]
add ecx, eax
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [esp + 02Ch]
add ecx, eax
inc edi
inc ebx
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [esp + 050h]
cmp ebx, ecx
mov dword ptr ds:[TempBufferVerticesStored], edi
mov dword ptr [esp + 030h], ebx
jle near ptr loc_6e8a90
loc_6e8e55:
test edx, edx
je short loc_6e8e90
mov ebx, dword ptr [esp + 0104h]
lea eax, [edi - 1]
mov word ptr [esi*2 + TempBufferRenderIndexList], ax
mov eax, edx
sub eax, ebx
add eax, edi
lea ebx, [eax - 2]
add eax, -3
mov word ptr [esi*2 + unk_c4b95a], bx
mov word ptr [esi*2 + unk_c4b95c], ax
add esi, 3
mov dword ptr ds:[TempBufferIndicesStored], esi
loc_6e8e90:
mov eax, dword ptr [esp + 068h]
add dword ptr [esp + 028h], eax
mov ebx, dword ptr [esp + 018h]
add ebx, eax
mov eax, dword ptr [esp + 0104h]
inc edx
dec ecx
cmp edx, eax
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 018h], ebx
mov dword ptr [esp + 050h], ecx
jle near ptr loc_6e8a40
pop ebp
pop ebx
loc_6e8ebd:
pop edi
pop esi
add esp, 09Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
