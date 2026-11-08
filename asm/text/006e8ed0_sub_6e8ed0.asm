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
extern unk_c21168:byte
extern unk_c2116a:byte
extern unk_c21178:byte
extern unk_c2117c:byte
extern unk_c21180:byte
extern unk_c21184:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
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
public sub_6e8ed0
public loc_6e8ef1
public loc_6e8efc
public loc_6e8f7f
public loc_6e8ff3
public loc_6e8ff7
public loc_6e901f
public loc_6e9025
.text segment byte public use32 'CODE'
sub_6e8ed0:
mov eax, dword ptr ds:[TempBufferIndicesStored]
sub esp, 010h
cmp eax, 0FFDh
push ebx
push ebp
push esi
push edi
jge short loc_6e8ef1
mov edi, dword ptr ds:[TempBufferVerticesStored]
cmp edi, 07FDh
jl short loc_6e8efc
loc_6e8ef1:
call near ptr _ZN11CWaterLevel26RenderAndEmptyRenderBufferEv
mov edi, dword ptr ds:[TempBufferVerticesStored]
loc_6e8efc:
mov eax, dword ptr [esp + 06Ch]
sub eax, 0
je short loc_6e8f7f
dec eax
jne near ptr loc_6e8ff3
fild dword ptr [esp + 024h]
sub esp, 8
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c2117c]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_c21178]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 018h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
fstp qword ptr [esp]
call near ptr _floor
mov al, byte ptr ds:[unk_8d380c]
mov edi, dword ptr ds:[TempBufferVerticesStored]
fsubr dword ptr [esp + 074h]
add esp, 8
mov dword ptr [esp + 014h], 03D23D70Ah
mov byte ptr [esp + 06Ch], al
mov dword ptr [esp + 018h], 0
jmp short loc_6e8ff7
loc_6e8f7f:
fild dword ptr [esp + 024h]
sub esp, 8
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21184]
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 030h]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_c21180]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 018h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
fstp qword ptr [esp]
call near ptr _floor
mov cl, byte ptr ds:[unk_8d3808]
mov edi, dword ptr ds:[TempBufferVerticesStored]
fsubr dword ptr [esp + 074h]
add esp, 8
mov dword ptr [esp + 014h], 03DA3D70Ah
mov byte ptr [esp + 06Ch], cl
mov dword ptr [esp + 018h], 0
jmp short loc_6e8ff7
loc_6e8ff3:
fld dword ptr [esp + 06Ch]
loc_6e8ff7:
fld dword ptr [esp + 010h]
mov eax, dword ptr [esp + 058h]
mov ebp, dword ptr [esp + 028h]
fsub dword ptr ds:[unk_858f48]
sub eax, ebp
test eax, eax
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], eax
jle short loc_6e901f
fsub dword ptr ds:[unk_858f48]
jmp short loc_6e9025
loc_6e901f:
fadd dword ptr ds:[unk_858f48]
loc_6e9025:
mov edx, dword ptr [esp + 010h]
mov ebx, dword ptr ds:[unk_c21168]
lea esi, [edi + edi*8]
shl esi, 2
mov dword ptr [esi + unk_c4d974], edx
fst dword ptr [esi + unk_c4d978]
fild dword ptr [esp + 024h]
movzx eax, bl
fstp dword ptr [esi + TempVertexBuffer]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esi + unk_c4d95c]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esi + unk_c4d960]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
movzx eax, al
mov ah, byte ptr [esp + 06Ch]
movzx ecx, bh
mov dword ptr [esp + 028h], ecx
fild dword ptr [esp + 028h]
shl eax, 8
fmul dword ptr ds:[unk_872004]
mov dword ptr [esp + 028h], eax
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_c2116a]
movzx edx, al
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
or eax, edx
shl eax, 8
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_872004]
call near ptr __ftol2
mov ecx, dword ptr [esp + 024h]
movzx edx, al
mov eax, dword ptr [esp + 028h]
or eax, edx
mov edx, dword ptr [esp + 03Ch]
sub edx, ecx
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [esi + unk_c4d970], eax
fild dword ptr [esp + 028h]
sub edx, ebp
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 054h]
fmul dword ptr [esp + 014h]
sub edx, ecx
fadd dword ptr [esp + 010h]
fstp dword ptr [esi + unk_c4d998]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
fmul dword ptr [esp + 014h]
fadd st(0), st(1)
fstp dword ptr [esi + unk_c4d99c]
fild dword ptr [esp + 03Ch]
fstp dword ptr [esi + unk_c4d97c]
fild dword ptr [esp + 040h]
fstp dword ptr [esi + unk_c4d980]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esi + unk_c4d984]
mov dword ptr [esi + unk_c4d994], eax
fild dword ptr [esp + 028h]
fmul dword ptr [esp + 014h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esi + unk_c4d9bc]
fild dword ptr [esp + 01Ch]
fmul dword ptr [esp + 014h]
fadd st(0), st(1)
fstp dword ptr [esi + unk_c4d9c0]
fstp st(0)
fild dword ptr [esp + 054h]
fstp dword ptr [esi + unk_c4d9a0]
lea ecx, [edi + 1]
fild dword ptr [esp + 058h]
lea edx, [edi + 2]
fstp dword ptr [esi + unk_c4d9a4]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esi + unk_c4d9a8]
mov dword ptr [esi + unk_c4d9b8], eax
mov eax, dword ptr ds:[TempBufferIndicesStored]
mov word ptr [eax*2 + TempBufferRenderIndexList], di
add edi, 3
mov dword ptr ds:[TempBufferVerticesStored], edi
pop edi
mov word ptr [eax*2 + unk_c4b95a], cx
pop esi
mov word ptr [eax*2 + unk_c4b95c], dx
add eax, 3
pop ebp
mov dword ptr ds:[TempBufferIndicesStored], eax
pop ebx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
