.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern fOne:byte
public _ZN14CGrassRenderer18GenPointInTriangleEP7CVectorPKS0_S3_S3_ff
public loc_5dab27
.text segment byte public use32 'CODE'
_ZN14CGrassRenderer18GenPointInTriangleEP7CVectorPKS0_S3_S3_ff:
fld dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fld st(0)
fadd st(0), st(2)
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_5dab27
fsubr dword ptr ds:[fOne]
fld dword ptr ds:[fOne]
fsubrp st(2), st(0)
loc_5dab27:
fld dword ptr ds:[fOne]
mov eax, dword ptr [esp + 8]
fsub st(0), st(1)
mov ecx, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
push esi
fsub st(0), st(2)
mov esi, dword ptr [esp + 8]
fld st(0)
fmul dword ptr [eax]
fld st(2)
fmul dword ptr [ecx]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [edx]
faddp st(1), st(0)
fstp dword ptr [esi]
fld st(0)
fmul dword ptr [eax + 4]
fld st(2)
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [edx + 4]
faddp st(1), st(0)
fstp dword ptr [esi + 4]
fmul dword ptr [eax + 8]
fxch st(1)
fmul dword ptr [ecx + 8]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [edx + 8]
faddp st(1), st(0)
fstp dword ptr [esi + 8]
pop esi
ret
.text ends
end
