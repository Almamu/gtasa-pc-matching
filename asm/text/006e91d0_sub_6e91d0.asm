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
extern unk_858b90:byte
extern unk_858cec:byte
extern unk_858f34:byte
extern unk_859018:byte
extern unk_8d37d0:byte
extern unk_8d3808:byte
extern unk_8d380c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c1f960:byte
extern unk_c1f968:byte
extern unk_c20168:byte
extern unk_c20968:byte
extern unk_c2116c:byte
extern unk_c2116d:byte
extern unk_c2116e:byte
extern unk_c21178:byte
extern unk_c2117c:byte
extern unk_c21180:byte
extern unk_c21184:byte
extern unk_c278d4:byte
extern unk_c278e0:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
public sub_6e91d0
public loc_6e9403
public loc_6e942d
public loc_6e945f
public loc_6e946f
public loc_6e9474
public loc_6e94c8
public loc_6e9511
public loc_6e95a5
public loc_6e960f
public loc_6e9696
public loc_6e96b9
public loc_6e9733
public loc_6e9852
public loc_6e9859
public loc_6e98c0
public loc_6e98c7
public loc_6e9916
public loc_6e9934
.text segment byte public use32 'CODE'
sub_6e91d0:
sub esp, 0C4h
push ebx
push ebp
push esi
push edi
mov dword ptr ds:[unk_c1f960], 0
call near ptr _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv
fild dword ptr [esp + 0134h]
mov ecx, dword ptr [esp + 0DCh]
mov edi, dword ptr [esp + 0D8h]
mov ebx, dword ptr [esp + 0134h]
fdivr dword ptr ds:[fOne]
mov eax, ecx
sub eax, edi
cdq
idiv ebx
mov ebp, dword ptr [esp + 0E4h]
mov esi, dword ptr [esp + 0138h]
fstp dword ptr [esp + 024h]
fild dword ptr [esp + 0138h]
fdivr dword ptr ds:[fOne]
mov dword ptr [esp + 098h], eax
mov dword ptr [esp + 05Ch], edx
mov edx, dword ptr [esp + 0E0h]
mov eax, ebp
sub eax, edx
cdq
idiv esi
mov edx, dword ptr [esp + 0F0h]
mov dword ptr [esp + 0A4h], edx
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 0F8h]
fsub dword ptr [esp + 0E8h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0ACh]
fld dword ptr [esp + 0108h]
fsub dword ptr [esp + 0E8h]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 0FCh]
fsub dword ptr [esp + 0ECh]
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 05Ch], eax
mov eax, dword ptr [esp + 0ECh]
mov dword ptr [esp + 07Ch], eax
fstp dword ptr [esp + 09Ch]
mov eax, edi
fld dword ptr [esp + 010Ch]
sub eax, ecx
fsub dword ptr [esp + 0ECh]
cdq
idiv ebx
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 0100h]
fsub dword ptr [esp + 0F0h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0B0h]
fld dword ptr [esp + 0110h]
fsub dword ptr [esp + 0F0h]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 0108h]
fsub dword ptr [esp + 0118h]
mov dword ptr [esp + 0A8h], eax
mov eax, dword ptr [esp + 0E0h]
sub eax, ebp
mov dword ptr [esp + 064h], edx
cdq
idiv esi
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 0F8h]
fsub dword ptr [esp + 0118h]
mov edi, eax
fmul dword ptr [esp + 020h]
mov eax, dword ptr [esp + 011Ch]
mov ecx, dword ptr [esp + 0120h]
fstp dword ptr [esp + 08Ch]
mov dword ptr [esp + 070h], eax
fld dword ptr [esp + 010Ch]
mov eax, dword ptr [esp + 0128h]
sub eax, 0
fsub dword ptr [esp + 011Ch]
mov dword ptr [esp + 088h], ecx
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 0FCh]
fsub dword ptr [esp + 011Ch]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 0110h]
fsub dword ptr [esp + 0120h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 080h]
fld dword ptr [esp + 0100h]
fsub dword ptr [esp + 0120h]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 078h]
je short loc_6e9403
dec eax
jne near ptr loc_6e945f
fild dword ptr [esp + 0D8h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c2117c]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 0E0h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c21178]
jmp short loc_6e942d
loc_6e9403:
fild dword ptr [esp + 0D8h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21184]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 0E0h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21180]
loc_6e942d:
fstp dword ptr [esp + 01Ch]
sub esp, 8
fld dword ptr [esp + 020h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 024h]
add esp, 8
fstp dword ptr [esp + 01Ch]
loc_6e945f:
mov eax, dword ptr ds:[unk_b6f03c]
xor ecx, ecx
cmp eax, ecx
je short loc_6e946f
add eax, 030h
jmp short loc_6e9474
loc_6e946f:
mov eax, offset unk_b6f02c
loc_6e9474:
cmp esi, ecx
mov edx, dword ptr [eax]
mov dword ptr [esp + 0C4h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0C8h], edx
mov dword ptr [esp + 0CCh], eax
mov dword ptr [esp + 034h], ecx
jl near ptr loc_6e9934
mov edx, dword ptr ds:[TempBufferIndicesStored]
mov eax, edi
imul edi, esi
neg eax
add edi, ebp
mov dword ptr [esp + 038h], ecx
mov ecx, dword ptr ds:[unk_c1f960]
mov dword ptr [esp + 048h], edi
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov dword ptr [esp + 058h], esi
mov dword ptr [esp + 064h], eax
loc_6e94c8:
xor ebp, ebp
cmp ebx, ebp
mov dword ptr [esp + 03Ch], ebp
jl near ptr loc_6e9916
fild dword ptr [esp + 034h]
mov dword ptr [esp + 030h], ebp
mov ebp, dword ptr [esp + 0A8h]
mov eax, ebp
imul ebp, ebx
fst dword ptr [esp + 040h]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 0A0h]
neg eax
mov dword ptr [esp + 090h], eax
add ebp, dword ptr [esp + 0DCh]
mov dword ptr [esp + 054h], ebx
mov dword ptr [esp + 060h], ebp
loc_6e9511:
fild dword ptr [esp + 03Ch]
fst dword ptr [esp + 010h]
fmul dword ptr [esp + 024h]
fadd dword ptr [esp + 0A0h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6e95a5
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 0D8h]
fmul dword ptr [esp + 068h]
mov esi, dword ptr [esp + 030h]
fld dword ptr [esp + 010h]
mov ebx, dword ptr [esp + 0E0h]
fmul dword ptr [esp + 0ACh]
add esi, eax
mov eax, dword ptr [esp + 038h]
add ebx, eax
faddp st(1), st(0)
fadd dword ptr [esp + 0E8h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 09Ch]
faddp st(1), st(0)
fadd dword ptr [esp + 07Ch]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 0B0h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 084h]
faddp st(1), st(0)
fadd dword ptr [esp + 0A4h]
jmp short loc_6e960f
loc_6e95a5:
fild dword ptr [esp + 054h]
mov ebx, dword ptr [esp + 048h]
mov esi, ebp
fstp dword ptr [esp + 02Ch]
fild dword ptr [esp + 058h]
fst dword ptr [esp + 010h]
fmul dword ptr [esp + 08Ch]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fadd dword ptr [esp + 0118h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 094h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 06Ch]
faddp st(1), st(0)
fadd dword ptr [esp + 070h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 078h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 080h]
faddp st(1), st(0)
fadd dword ptr [esp + 088h]
loc_6e960f:
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 044h], esi
fild dword ptr [esp + 044h]
mov dword ptr [esp + 014h], ebx
fst dword ptr [esp + 044h]
fild dword ptr [esp + 014h]
fst dword ptr [esp + 014h]
fld dword ptr [esp + 0C4h]
fsub st(0), st(2)
fstp dword ptr [esp + 0B8h]
fld dword ptr [esp + 0C8h]
fsub st(0), st(1)
fstp dword ptr [esp + 0BCh]
fstp st(0)
fstp st(0)
fld dword ptr ds:[fOne]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 0BCh]
fld dword ptr [esp + 0B8h]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fsqrt
fidiv dword ptr ds:[unk_8d37d0]
fst dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6e9696
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_6e96b9
loc_6e9696:
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 041h
jne short loc_6e96b9
fstp st(0)
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b90]
loc_6e96b9:
mov eax, dword ptr [esp + 0128h]
sub eax, 0
je short loc_6e9733
dec eax
fstp st(0)
fstp st(0)
jne near ptr loc_6e9859
fild dword ptr [esp + 030h]
movzx esi, byte ptr [ecx + unk_c20968]
mov ebx, dword ptr ds:[unk_8d380c]
lea eax, [edi + edi*8]
fmul dword ptr ds:[unk_858cec]
shl eax, 2
shl ebx, 8
or esi, ebx
fadd dword ptr [esp + 018h]
movzx ebx, byte ptr [ecx + unk_c20168]
shl esi, 8
fstp dword ptr [eax + unk_c4d974]
or esi, ebx
fild dword ptr [esp + 038h]
movzx ebx, byte ptr [ecx + unk_c1f968]
shl esi, 8
fmul dword ptr ds:[unk_858cec]
or esi, ebx
fadd dword ptr [esp + 01Ch]
fstp dword ptr [eax + unk_c4d978]
mov dword ptr [eax + unk_c4d970], esi
jmp near ptr loc_6e9852
loc_6e9733:
fld dword ptr [esp + 010h]
push offset unk_c278d4
lea ecx, [esp + 0D4h]
fmul st(0), st(1)
push ecx
lea edx, [esp + 058h]
push edx
lea eax, [esp + 058h]
push eax
sub esp, 8
fstp dword ptr [esp + 4]
fmul st(0), st(1)
fstp dword ptr [esp]
push ebx
push esi
fstp st(0)
call near ptr sub_6e6ef0
fild dword ptr [esp + 050h]
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 034h]
fmul dword ptr ds:[unk_859018]
mov eax, dword ptr [esp + 06Ch]
lea esi, [edi + edi*8]
shl esi, 2
fadd dword ptr [esp + 038h]
add esp, 020h
fstp dword ptr [esi + unk_c4d974]
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esi + unk_c4d978]
mov dword ptr [esi + TempVertexBuffer], ecx
movzx ecx, byte ptr ds:[unk_c2116c]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esi + unk_c4d95c], edx
mov dword ptr [esi + unk_c4d960], eax
fild dword ptr [esp + 014h]
fmul dword ptr [esp + 050h]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_c2116d]
mov dword ptr [esp + 014h], edx
mov bl, al
fild dword ptr [esp + 014h]
fmul dword ptr [esp + 050h]
call near ptr __ftol2
mov byte ptr [esp + 02Bh], al
movzx eax, byte ptr ds:[unk_c2116e]
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr [esp + 050h]
call near ptr __ftol2
mov ecx, dword ptr ds:[unk_8d3808]
shl ecx, 8
movzx edx, bl
or ecx, edx
mov dl, byte ptr [esp + 02Bh]
movzx ebp, dl
shl ecx, 8
or ecx, ebp
movzx ebp, al
shl ecx, 8
or ecx, ebp
mov ebp, dword ptr [esp + 060h]
mov dword ptr [esi + unk_c4d970], ecx
mov ecx, dword ptr ds:[unk_c1f960]
mov byte ptr [ecx + unk_c20168], dl
mov edx, dword ptr ds:[TempBufferIndicesStored]
mov byte ptr [ecx + unk_c20968], bl
mov byte ptr [ecx + unk_c1f968], al
loc_6e9852:
inc ecx
mov dword ptr ds:[unk_c1f960], ecx
loc_6e9859:
mov al, byte ptr ds:[unk_c278e0]
test al, al
jne short loc_6e98c7
mov eax, dword ptr [esp + 034h]
test eax, eax
je short loc_6e98c0
mov eax, dword ptr [esp + 03Ch]
test eax, eax
je short loc_6e98c0
mov esi, dword ptr [esp + 0134h]
mov eax, edi
sub eax, esi
lea esi, [eax - 2]
mov word ptr [edx*2 + TempBufferRenderIndexList], si
dec eax
mov word ptr [edx*2 + unk_c4b95a], ax
lea esi, [edi - 1]
mov word ptr [edx*2 + unk_c4b95c], si
add edx, 3
mov word ptr [edx*2 + TempBufferRenderIndexList], di
mov word ptr [edx*2 + unk_c4b95a], ax
mov word ptr [edx*2 + unk_c4b95c], si
add edx, 3
mov dword ptr ds:[TempBufferIndicesStored], edx
loc_6e98c0:
inc edi
mov dword ptr ds:[TempBufferVerticesStored], edi
loc_6e98c7:
mov eax, dword ptr [esp + 03Ch]
mov ebx, dword ptr [esp + 090h]
mov esi, dword ptr [esp + 054h]
add ebp, ebx
mov ebx, dword ptr [esp + 030h]
inc eax
dec esi
mov dword ptr [esp + 054h], esi
mov esi, dword ptr [esp + 098h]
add ebx, esi
cmp eax, dword ptr [esp + 0134h]
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 060h], ebp
mov dword ptr [esp + 030h], ebx
jle near ptr loc_6e9511
mov eax, dword ptr [esp + 064h]
mov esi, dword ptr [esp + 0138h]
mov ebx, dword ptr [esp + 0134h]
loc_6e9916:
inc dword ptr [esp + 034h]
dec dword ptr [esp + 058h]
add dword ptr [esp + 048h], eax
mov ebp, dword ptr [esp + 05Ch]
add dword ptr [esp + 038h], ebp
cmp dword ptr [esp + 034h], esi
jle near ptr loc_6e94c8
loc_6e9934:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0C4h
ret
db 090h
.text ends
end
