.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fOne:byte
extern unk_858c54:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c7c750:byte
extern unk_c7ca10:byte
public _ZN13CBulletTraces6RenderEv
public loc_723cc2
public loc_723cdb
public loc_723ce0
public loc_723d83
public loc_723d93
public loc_723f54
.text segment byte public use32 'CODE'
_ZN13CBulletTraces6RenderEv:
sub esp, 014Ch
push ebp
push esi
push edi
mov eax, 2
mov ebp, 3
mov esi, 1
mov word ptr [esp + 046h], ax
mov word ptr [esp + 04Ch], ax
mov eax, dword ptr ds:[_RwEngineInstance]
push 0
push 8
mov word ptr [esp + 040h], 4
mov word ptr [esp + 042h], si
mov word ptr [esp + 044h], bp
mov word ptr [esp + 046h], si
mov word ptr [esp + 048h], 0
mov word ptr [esp + 04Ah], bp
mov word ptr [esp + 04Ch], 0
mov word ptr [esp + 050h], bp
mov word ptr [esp + 052h], bp
mov word ptr [esp + 056h], 5
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push esi
push 014h
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push esi
call dword ptr [edx + 020h]
add esp, 030h
mov esi, offset unk_c7c750
mov edi, 0FFFF80h
loc_723cc2:
mov al, byte ptr [esi + 010h]
test al, al
je near ptr loc_723f54
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_723cdb
add eax, 030h
jmp short loc_723ce0
loc_723cdb:
mov eax, offset unk_b6f02c
loc_723ce0:
fld dword ptr [esi]
lea ecx, [esp + 050h]
fsub dword ptr [eax + 8]
fld dword ptr [esi - 4]
fsub dword ptr [eax + 4]
fld dword ptr [esi - 8]
fsub dword ptr [eax]
fstp dword ptr [esp + 050h]
fstp dword ptr [esp + 054h]
fstp dword ptr [esp + 058h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 4]
lea ecx, [esp + 0Ch]
fsub dword ptr [esi - 8]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esi + 8]
fsub dword ptr [esi - 4]
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 0Ch]
fsub dword ptr [esi]
fst dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 0Ch]
push eax
lea ecx, [esp + 054h]
push ecx
lea edx, [esp + 064h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 05Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_723d83
fadd dword ptr ds:[unk_858c54]
loc_723d83:
mov ecx, dword ptr [esi + 018h]
fild dword ptr [esi + 018h]
test ecx, ecx
jge short loc_723d93
fadd dword ptr ds:[unk_858c54]
loc_723d93:
fdivp st(1), st(0)
movzx edx, byte ptr [esi + 020h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 098h], edi
mov dword ptr [esp + 0BCh], edi
mov dword ptr [esp + 0E0h], edi
fsubr dword ptr ds:[fOne]
fild dword ptr [esp + 01Ch]
fmul st(0), st(1)
call near ptr __ftol2
fld st(0)
fmul dword ptr [esi + 01Ch]
movzx eax, al
fld dword ptr [esp + 05Ch]
shl eax, 018h
or eax, edi
fmul st(0), st(1)
mov dword ptr [esp + 0104h], eax
mov eax, dword ptr [esi + 4]
mov dword ptr [esp + 0128h], edi
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 014Ch], edi
fld dword ptr [esp + 060h]
mov dword ptr [esp + 0ECh], eax
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 07Ch]
fxch st(1)
fmul st(0), st(3)
fstp dword ptr [esp + 068h]
fmul st(0), st(2)
fld dword ptr [esp + 07Ch]
fmul st(0), st(3)
fld dword ptr [esi + 4]
fsub dword ptr [esp + 068h]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
fld dword ptr [esi + 8]
mov dword ptr [esp + 080h], ecx
fsub st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr [esi + 0Ch]
mov edx, dword ptr [esp + 030h]
fsub st(0), st(1)
mov dword ptr [esp + 084h], edx
fstp st(2)
fstp st(0)
fst dword ptr [esp + 088h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0A4h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 0A8h]
fld st(1)
fadd st(0), st(1)
fstp dword ptr [esp + 0ACh]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 0C8h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 0CCh]
fsub st(0), st(1)
fstp dword ptr [esp + 0D0h]
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esi + 8]
fadd dword ptr [esi + 4]
mov edx, dword ptr [esi + 0Ch]
push 010h
push 0
fstp dword ptr [esp + 0118h]
lea eax, [esp + 088h]
fld dword ptr [esp + 02Ch]
push 6
fadd dword ptr [esi + 8]
push eax
mov dword ptr [esp + 0100h], ecx
mov dword ptr [esp + 0104h], edx
fstp dword ptr [esp + 0124h]
fld st(0)
fadd dword ptr [esi + 0Ch]
fstp dword ptr [esp + 0128h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 0144h]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 0148h]
fld dword ptr [esi + 0Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 014Ch]
fstp st(0)
fstp st(0)
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_723f54
push 0Ch
lea ecx, [esp + 03Ch]
push ecx
push ebp
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_723f54:
add esi, 02Ch
cmp esi, offset unk_c7ca10
jl near ptr loc_723cc2
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 2
push 014h
call dword ptr [edx + 020h]
add esp, 020h
pop edi
pop esi
pop ebp
add esp, 014Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
