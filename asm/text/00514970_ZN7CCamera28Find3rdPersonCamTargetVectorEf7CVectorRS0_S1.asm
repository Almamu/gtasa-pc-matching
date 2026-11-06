.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern sub_513e40:near
extern unk_858b8c:byte
extern unk_8595ec:byte
extern unk_b6ec10:byte
extern unk_b6ec14:byte
public _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_
public loc_514a38
public loc_514ac3
.text segment byte public use32 'CODE'
_ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_:
sub esp, 010h
movzx eax, byte ptr [ecx + 059h]
imul eax, eax, 0238h
fld dword ptr [eax + ecx*1 + 0228h]
fmul dword ptr ds:[unk_858b8c]
add eax, ecx
push ebx
fmul dword ptr ds:[unk_8595ec]
add eax, 0310h
push esi
fptan
mov esi, dword ptr [eax]
push edi
mov edi, dword ptr [esp + 030h]
mov edx, edi
fstp st(0)
fld dword ptr ds:[unk_b6ec14]
fsub dword ptr ds:[unk_858b8c]
db 0DCh,0C0h ; fadd st(0), st(0)
fmul st(0), st(1)
fstp dword ptr [esp + 0Ch]
fld dword ptr ds:[unk_858b8c]
fsub dword ptr ds:[unk_b6ec10]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
mov dword ptr [edx], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [edx + 4], esi
mov eax, dword ptr [eax + 8]
mov esi, dword ptr [esp + 034h]
mov dword ptr [edx + 8], eax
movzx edx, byte ptr [ecx + 059h]
imul edx, edx, 0238h
lea eax, [edx + ecx*1 + 0304h]
mov ebx, dword ptr [eax]
mov edx, esi
mov dword ptr [edx], ebx
mov ebx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ebx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
movzx edx, byte ptr [ecx + 059h]
imul edx, edx, 0238h
cmp word ptr [edx + ecx*1 + 0180h], 031h
lea eax, [edx + ecx*1]
fmulp st(1), st(0)
fmulp st(1), st(0)
jne short loc_514a38
push esi
fstp st(0)
lea ecx, [eax + 0174h]
call near ptr sub_513e40
jmp near ptr loc_514ac3
loc_514a38:
fld st(0)
lea edx, [esp + 010h]
fmul dword ptr [eax + 0328h]
fld st(1)
fmul dword ptr [eax + 032Ch]
fxch st(2)
fmul dword ptr [eax + 0330h]
fstp dword ptr [esp + 018h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 018h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
movzx eax, byte ptr [ecx + 059h]
imul eax, eax, 0238h
add eax, ecx
lea ecx, [eax + 0328h]
push ecx
add eax, 0304h
push eax
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
fld dword ptr [esp + 0Ch]
mov ecx, esi
fmul dword ptr [eax]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 018h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 018h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
call near ptr _ZN7CVector9NormaliseEv
loc_514ac3:
fld dword ptr [esp + 024h]
fsub dword ptr [edi]
fld dword ptr [esp + 028h]
fsub dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fsub dword ptr [edi + 8]
fxch st(2)
fmul dword ptr [esi]
fld st(2)
fmul dword ptr [esi + 8]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esi + 4]
faddp st(1), st(0)
fxch st(1)
fstp st(0)
fld st(0)
fmul dword ptr [esi]
fld st(1)
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 028h]
fxch st(1)
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 02Ch]
fadd dword ptr [edi]
fst dword ptr [edi]
fld dword ptr [esp + 028h]
fadd dword ptr [edi + 4]
fst dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fadd dword ptr [edi + 8]
fst dword ptr [esp + 030h]
fstp dword ptr [edi + 8]
pop edi
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 014h]
fxch st(2)
fadd st(0), st(2)
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [esi], eax
fstp st(1)
mov al, 1
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 024h]
fadd dword ptr [esp + 014h]
mov dword ptr [esi + 4], ecx
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [esi + 8], edx
pop esi
pop ebx
add esp, 010h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
