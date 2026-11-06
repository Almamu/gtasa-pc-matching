.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858c84:byte
extern unk_858f48:byte
extern unk_8631c8:byte
extern unk_b7cf28:byte
public sub_5132d0
public loc_513354
public loc_513367
public loc_5133a8
public loc_5133ab
public loc_5133b5
public loc_513416
public loc_513419
public loc_513449
public loc_51344c
.text segment byte public use32 'CODE'
sub_5132d0:
sub esp, 024h
fld dword ptr [ecx + 0ACh]
push ebx
fcos
push ebp
push esi
push edi
mov edi, dword ptr [esp + 040h]
mov eax, edi
mov dword ptr [esp + 018h], 0
fld dword ptr [esp + 038h]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [ecx + 0ACh]
mov ecx, dword ptr [esp + 01Ch]
fsin
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 8], ecx
mov edx, dword ptr [edi]
mov eax, dword ptr [edi + 4]
lea ecx, [esp + 010h]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 014h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ebx, dword ptr ds:[unk_b7cf28]
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_513354
lea edx, [ebx + 4]
loc_513354:
mov ebp, dword ptr ds:[_ZN6CWorld7PlayersE]
mov esi, dword ptr [ebp + 014h]
test esi, esi
lea eax, [esi + 030h]
jne short loc_513367
lea eax, [ebp + 4]
loc_513367:
test ecx, ecx
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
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
fmul dword ptr ds:[unk_8631c8]
fadd dword ptr ds:[unk_858f48]
fstp dword ptr [esp + 040h]
je short loc_5133a8
add ecx, 030h
jmp short loc_5133ab
loc_5133a8:
lea ecx, [ebx + 4]
loc_5133ab:
test esi, esi
lea eax, [esi + 030h]
jne short loc_5133b5
lea eax, [ebp + 4]
loc_5133b5:
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], 0
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
mov ecx, dword ptr ds:[unk_b7cf28]
fmul dword ptr [esp + 014h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fmul dword ptr ds:[unk_858c84]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 038h]
je short loc_513416
add eax, 030h
jmp short loc_513419
loc_513416:
lea eax, [ecx + 4]
loc_513419:
fld dword ptr ds:[fOne]
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
fsub dword ptr [esp + 038h]
fld st(0)
fmul dword ptr [eax]
fstp dword ptr [esp + 028h]
fld st(0)
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 02Ch]
fmul dword ptr [eax + 8]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_513449
add eax, 030h
jmp short loc_51344c
loc_513449:
lea eax, [ecx + 4]
loc_51344c:
fld dword ptr [esp + 038h]
fmul dword ptr [eax]
fld dword ptr [esp + 038h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 038h]
fmul dword ptr [eax + 8]
mov eax, dword ptr [esp + 044h]
mov ecx, eax
fstp dword ptr [esp + 018h]
fxch st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx], edx
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 020h]
fadd st(0), st(1)
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fstp st(0)
mov dword ptr [ecx + 8], edx
fld dword ptr [esp + 040h]
fmul dword ptr [edi]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 8]
pop edi
pop esi
pop ebp
fstp dword ptr [esp + 024h]
fld dword ptr [eax]
fsub st(0), st(2)
pop ebx
fstp dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fstp st(0)
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 02Ch]
fsub dword ptr [esp + 020h]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
mov dword ptr [ecx + 4], edx
fmul dword ptr ds:[unk_858b1c]
mov edx, dword ptr [esp + 014h]
mov dword ptr [ecx + 8], edx
fadd dword ptr [eax + 8]
fstp dword ptr [eax + 8]
add esp, 024h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
