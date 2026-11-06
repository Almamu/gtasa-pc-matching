.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fZero:byte
extern unk_858b88:byte
extern unk_858bf4:byte
extern unk_858bf8:byte
extern unk_858bfc:byte
public sub_411660
public loc_411872
public loc_411889
public loc_4118a7
public loc_4118be
public loc_4118e5
public loc_4118f2
public loc_41190b
public loc_411922
public loc_41194d
public loc_41195a
public loc_411978
.text segment byte public use32 'CODE'
sub_411660:
sub esp, 03Ch
mov edx, dword ptr [esp + 040h]
push ebx
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 04Ch]
movzx eax, word ptr [ecx]
lea eax, [eax + eax*2]
lea eax, [edx + eax*2]
push edi
movsx edi, word ptr [eax]
mov dword ptr [esp + 050h], edi
movsx edi, word ptr [eax + 2]
fild dword ptr [esp + 050h]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 050h], edi
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], eax
movzx eax, word ptr [ecx + 2]
lea eax, [eax + eax*2]
fmul dword ptr ds:[unk_858b88]
movsx edi, word ptr [edx + eax*2]
lea eax, [edx + eax*2]
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], edi
movsx edi, word ptr [eax + 2]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], edi
fmul dword ptr ds:[unk_858b88]
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], eax
movzx eax, word ptr [ecx + 4]
lea ecx, [eax + eax*2]
fmul dword ptr ds:[unk_858b88]
lea eax, [edx + ecx*2]
fild dword ptr [esp + 050h]
movsx edx, word ptr [eax]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 050h], edx
fstp dword ptr [esp + 038h]
fild dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 0Ch]
movsx ecx, word ptr [eax + 2]
mov dword ptr [esp + 050h], ecx
fild dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 010h]
movsx edx, word ptr [eax + 4]
mov dword ptr [esp + 050h], edx
fild dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 014h]
fxch st(1)
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 024h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 01Ch]
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 034h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
push ecx
fsub dword ptr [esp + 028h]
lea edx, [esp + 044h]
push edx
fstp dword ptr [esp + 044h]
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 014h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858bf8]
call near ptr __ftol2
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858bf8]
mov di, ax
mov word ptr [esi], di
call near ptr __ftol2
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858bf8]
mov bx, ax
mov word ptr [esi + 2], bx
call near ptr __ftol2
movsx ecx, di
mov dword ptr [esp + 050h], ecx
movsx edx, bx
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], edx
mov word ptr [esi + 4], ax
fmul dword ptr ds:[unk_858bfc]
movsx eax, ax
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], eax
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 010h]
fild dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul st(0), st(2)
faddp st(1), st(0)
fmul dword ptr ds:[unk_858bf4]
call near ptr __ftol2
fcom dword ptr ds:[fZero]
mov word ptr [esi + 6], ax
fld st(0)
fnstsw ax
test ah, 5
jp short loc_411872
fchs
loc_411872:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_411889
fchs
loc_411889:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_4118f2
fcom dword ptr ds:[fZero]
fld st(0)
fnstsw ax
test ah, 5
jp short loc_4118a7
fchs
loc_4118a7:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_4118be
fchs
loc_4118be:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_4118f2
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4118e5
pop edi
mov byte ptr [esi + 8], 0
pop esi
pop ebx
add esp, 03Ch
ret 8
loc_4118e5:
pop edi
mov byte ptr [esi + 8], 1
pop esi
pop ebx
add esp, 03Ch
ret 8
loc_4118f2:
fstp st(0)
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_41190b
fchs
loc_41190b:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_411922
fchs
loc_411922:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_41195a
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_41194d
pop edi
mov byte ptr [esi + 8], 2
pop esi
pop ebx
add esp, 03Ch
ret 8
loc_41194d:
pop edi
mov byte ptr [esi + 8], 3
pop esi
pop ebx
add esp, 03Ch
ret 8
loc_41195a:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_411978
pop edi
mov byte ptr [esi + 8], 4
pop esi
pop ebx
add esp, 03Ch
ret 8
loc_411978:
pop edi
mov byte ptr [esi + 8], 5
pop esi
pop ebx
add esp, 03Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
