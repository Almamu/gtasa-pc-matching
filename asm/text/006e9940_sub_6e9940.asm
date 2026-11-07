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
extern _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv:near
extern unk_858cec:byte
extern unk_858f48:byte
extern unk_859018:byte
extern unk_872004:byte
extern unk_8d3808:byte
extern unk_8d380c:byte
extern unk_c2116c:byte
extern unk_c2116e:byte
extern unk_c21178:byte
extern unk_c2117c:byte
extern unk_c21180:byte
extern unk_c21184:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4b95e:byte
extern unk_c4b960:byte
extern unk_c4b962:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c4d998:byte
extern unk_c4d99c:byte
extern unk_c4d9a0:byte
extern unk_c4d9a4:byte
extern unk_c4d9a8:byte
extern unk_c4d9b8:byte
extern unk_c4d9bc:byte
extern unk_c4d9c0:byte
extern unk_c4d9c4:byte
extern unk_c4d9c8:byte
extern unk_c4d9cc:byte
extern unk_c4d9dc:byte
extern unk_c4d9e0:byte
extern unk_c4d9e4:byte
public sub_6e9940
public loc_6e9963
public loc_6e9974
public loc_6e9a01
public loc_6e9a7b
public loc_6e9a7f
public loc_6e9aa7
public loc_6e9aad
.text segment byte public use32 'CODE'
sub_6e9940:
sub esp, 010h
push ebx
push ebp
mov ebp, dword ptr ds:[TempBufferIndicesStored]
cmp ebp, 0FFAh
push esi
push edi
jge short loc_6e9963
mov edi, dword ptr ds:[TempBufferVerticesStored]
cmp edi, 07FCh
jl short loc_6e9974
loc_6e9963:
call near ptr _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv
mov ebp, dword ptr ds:[TempBufferIndicesStored]
mov edi, dword ptr ds:[TempBufferVerticesStored]
loc_6e9974:
mov eax, dword ptr [esp + 074h]
sub eax, 0
je near ptr loc_6e9a01
dec eax
jne near ptr loc_6e9a7b
fild dword ptr [esp + 024h]
sub esp, 8
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c2117c]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c21178]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 018h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 07Ch]
fstp qword ptr [esp]
call near ptr _floor
mov al, byte ptr ds:[unk_8d380c]
mov ebp, dword ptr ds:[TempBufferIndicesStored]
mov edi, dword ptr ds:[TempBufferVerticesStored]
fsubr dword ptr [esp + 07Ch]
add esp, 8
mov dword ptr [esp + 018h], 03D23D70Ah
mov byte ptr [esp + 074h], al
mov dword ptr [esp + 014h], 0
jmp short loc_6e9a7f
loc_6e9a01:
fild dword ptr [esp + 024h]
sub esp, 8
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21184]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21180]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 018h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 07Ch]
fstp qword ptr [esp]
call near ptr _floor
mov cl, byte ptr ds:[unk_8d3808]
mov ebp, dword ptr ds:[TempBufferIndicesStored]
mov edi, dword ptr ds:[TempBufferVerticesStored]
fsubr dword ptr [esp + 07Ch]
add esp, 8
mov dword ptr [esp + 018h], 03DA3D70Ah
mov byte ptr [esp + 074h], cl
mov dword ptr [esp + 014h], 0
jmp short loc_6e9a7f
loc_6e9a7b:
fld dword ptr [esp + 074h]
loc_6e9a7f:
fld dword ptr [esp + 010h]
mov eax, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 02Ch]
fsub dword ptr ds:[unk_858f48]
sub eax, edx
test eax, eax
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], eax
jle short loc_6e9aa7
fsub dword ptr ds:[unk_858f48]
jmp short loc_6e9aad
loc_6e9aa7:
fadd dword ptr ds:[unk_858f48]
loc_6e9aad:
mov edx, dword ptr [esp + 010h]
mov ebx, dword ptr ds:[unk_c2116c]
lea esi, [edi + edi*8]
shl esi, 2
mov dword ptr [esi + unk_c4d974], edx
fst dword ptr [esi + unk_c4d978]
fild dword ptr [esp + 024h]
movzx eax, bl
fst dword ptr [esi + TempVertexBuffer]
fild dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], eax
fst dword ptr [esi + unk_c4d95c]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esi + unk_c4d960]
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
movzx eax, al
mov ah, byte ptr [esp + 074h]
movzx ecx, bh
mov dword ptr [esp + 02Ch], ecx
fild dword ptr [esp + 02Ch]
shl eax, 8
fmul dword ptr ds:[unk_872004]
mov dword ptr [esp + 02Ch], eax
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_c2116e]
movzx edx, al
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], ecx
or eax, edx
shl eax, 8
fild dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], eax
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
mov ecx, dword ptr [esp + 028h]
movzx edx, al
mov eax, dword ptr [esp + 02Ch]
or eax, edx
sub ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esi + unk_c4d970], eax
mov edx, dword ptr [esp + 010h]
fild dword ptr [esp + 02Ch]
fmul dword ptr [esp + 018h]
fadd dword ptr [esp + 010h]
fst dword ptr [esp + 02Ch]
fstp dword ptr [esi + unk_c4d998]
mov ecx, dword ptr [esp + 02Ch]
fld st(2)
fstp dword ptr [esi + unk_c4d99c]
fild dword ptr [esp + 028h]
fst dword ptr [esp + 028h]
fstp dword ptr [esi + unk_c4d97c]
fstp dword ptr [esi + unk_c4d980]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esi + unk_c4d984]
mov dword ptr [esi + unk_c4d994], eax
fild dword ptr [esp + 01Ch]
mov dword ptr [esi + unk_c4d9bc], edx
fmul dword ptr [esp + 018h]
fadd st(0), st(2)
fst dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fstp dword ptr [esi + unk_c4d9c0]
fstp dword ptr [esi + unk_c4d9a0]
fstp st(0)
fild dword ptr [esp + 030h]
fst dword ptr [esi + unk_c4d9a4]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esi + unk_c4d9a8]
mov dword ptr [esi + unk_c4d9b8], eax
mov dword ptr [esi + unk_c4d9e0], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esi + unk_c4d9e4], edx
mov dword ptr [esi + unk_c4d9c4], ecx
fstp dword ptr [esi + unk_c4d9c8]
mov word ptr [ebp*2 + TempBufferRenderIndexList], di
fld dword ptr [esp + 064h]
lea ecx, [edi + 2]
fadd dword ptr [esp + 014h]
lea edx, [edi + 3]
fstp dword ptr [esi + unk_c4d9cc]
mov dword ptr [esi + unk_c4d9dc], eax
lea eax, [edi + 1]
mov word ptr [ebp*2 + unk_c4b95a], ax
mov word ptr [ebp*2 + unk_c4b95c], cx
mov word ptr [ebp*2 + unk_c4b95e], dx
add edi, 4
mov word ptr [ebp*2 + unk_c4b960], ax
mov word ptr [ebp*2 + unk_c4b962], cx
mov dword ptr ds:[TempBufferVerticesStored], edi
pop edi
add ebp, 6
pop esi
mov dword ptr ds:[TempBufferIndicesStored], ebp
pop ebp
pop ebx
add esp, 010h
ret
db 090h
.text ends
end
