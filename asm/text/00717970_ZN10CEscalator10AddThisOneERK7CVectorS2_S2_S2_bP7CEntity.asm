.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_ESCALATORSTEP:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fOne:byte
extern unk_858b8c:byte
extern unk_858fa0:byte
extern unk_872898:byte
public _ZN10CEscalator10AddThisOneERK7CVectorS2_S2_S2_bP7CEntity
.text segment byte public use32 'CODE'
_ZN10CEscalator10AddThisOneERK7CVectorS2_S2_S2_bP7CEntity:
sub esp, 024h
mov eax, dword ptr [esp + 028h]
push ebx
push ebp
push esi
mov esi, ecx
mov byte ptr [esi + 078h], 1
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [esp + 038h]
lea eax, [esi + 0Ch]
push edi
mov edi, dword ptr [ecx]
mov edx, eax
mov dword ptr [edx], edi
mov edi, dword ptr [ecx + 4]
mov dword ptr [edx + 4], edi
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esp + 040h]
mov ebx, dword ptr [edx]
lea ecx, [esi + 018h]
mov edi, ecx
mov dword ptr [edi], ebx
mov ebx, dword ptr [edx + 4]
mov dword ptr [edi + 4], ebx
mov edx, dword ptr [edx + 8]
mov dword ptr [edi + 8], edx
mov edx, dword ptr [esp + 044h]
mov ebp, dword ptr [edx]
lea edi, [esi + 024h]
mov ebx, edi
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edx + 4]
mov dword ptr [ebx + 4], ebp
mov edx, dword ptr [edx + 8]
mov dword ptr [ebx + 8], edx
movzx edx, word ptr ds:[MI_ESCALATORSTEP]
mov edx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [edx + 014h]
fld dword ptr [edx + 014h]
fld dword ptr [esi + 8]
fsub st(0), st(1)
fst dword ptr [esi + 8]
fld dword ptr [esi + 014h]
fsub st(0), st(2)
fstp dword ptr [esi + 014h]
fld dword ptr [esi + 020h]
fsub st(0), st(2)
fstp dword ptr [esi + 020h]
fld dword ptr [esi + 02Ch]
fsub st(0), st(2)
fstp dword ptr [esi + 02Ch]
fld dword ptr [esi]
fsub dword ptr [eax]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fsub dword ptr [eax + 8]
fstp st(1)
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [ecx]
fsub dword ptr [edi]
fstp dword ptr [esp + 010h]
fld dword ptr [ecx + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [ecx + 8]
fsub dword ptr [edi + 8]
fstp dword ptr [esp + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fmul dword ptr ds:[unk_858fa0]
fadd dword ptr ds:[fOne]
call near ptr __ftol2
fld st(0)
fmulp st(1), st(0)
mov dword ptr [esi + 07Ch], eax
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_872898]
call near ptr __ftol2
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
mov ecx, 1
fld dword ptr [esp + 014h]
sub ecx, eax
fmul dword ptr [esp + 014h]
mov dword ptr [esi + 080h], ecx
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_872898]
call near ptr __ftol2
mov ecx, dword ptr [esp + 03Ch]
mov edx, 1
sub edx, eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [esi + 084h], edx
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 01Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 01Ch]
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 010h], eax
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 018h], 0
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fchs
mov edx, dword ptr [esp + 014h]
fstp dword ptr [esi + 034h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esi + 040h], ecx
mov dword ptr [esi + 044h], edx
xor eax, eax
mov ecx, edx
mov dl, byte ptr [esp + 048h]
mov dword ptr [esi + 030h], ecx
mov byte ptr [esi + 07Ah], dl
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 054h], eax
mov dword ptr [esi + 048h], eax
mov dword ptr [esi + 038h], eax
mov dword ptr [esi + 068h], eax
mov dword ptr [esi + 064h], eax
mov dword ptr [esi + 060h], eax
mov dword ptr [esi + 058h], 03F800000h
fld dword ptr [edi]
fadd dword ptr [esi]
lea eax, [esi + 090h]
fld dword ptr [edi + 4]
mov ecx, eax
fadd dword ptr [esi + 4]
add esi, 0A4h
fld dword ptr [edi + 8]
push esi
fadd dword ptr [esi - 09Ch]
fstp dword ptr [esp + 034h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
mov edx, dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fld dword ptr [esi - 0A4h]
mov dword ptr [ecx + 8], edx
fsub dword ptr [eax]
fld dword ptr [esi - 0A0h]
mov ecx, dword ptr [esp + 050h]
fsub dword ptr [eax + 4]
fld dword ptr [esi - 09Ch]
fsub dword ptr [eax + 8]
mov dword ptr [esi], ecx
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esi - 8]
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret 018h
db 090h,090h,090h
.text ends
end
