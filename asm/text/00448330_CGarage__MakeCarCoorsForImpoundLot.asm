.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fZero:byte
extern unk_858628:byte
extern unk_858b8c:byte
extern unk_858b90:byte
public CGarage__MakeCarCoorsForImpoundLot
public loc_4484d7
public loc_44853b
public loc_44853c
.text segment byte public use32 'CODE'
CGarage__MakeCarCoorsForImpoundLot:
sub esp, 02Ch
fld dword ptr [ecx + 4]
mov eax, dword ptr [ecx]
fstp dword ptr [esp + 018h]
fld dword ptr [ecx + 8]
mov dword ptr [esp + 014h], eax
fadd dword ptr ds:[unk_858b8c]
mov edx, eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 0Ch], eax
mov eax, dword ptr [ecx + 020h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [ecx + 0Ch]
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
fld dword ptr [ecx + 010h]
mov dword ptr [esp + 8], edx
fxch st(1)
mov edx, dword ptr [esp + 01Ch]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ecx + 024h]
push edi
fstp dword ptr [esp + 024h]
xor edi, edi
mov dword ptr [esp + 8], edi
fmul dword ptr [esp + 4]
fld dword ptr [esp + 4]
mov dword ptr [esp + 4], edx
fmul dword ptr ds:[fZero]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [ecx + 014h]
fld dword ptr [ecx + 018h]
fld dword ptr [esp + 4]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fmul dword ptr [esp + 4]
fstp st(1)
fld dword ptr [esp + 4]
fmul dword ptr ds:[fZero]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fstp dword ptr [esp + 0Ch]
fstp st(0)
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
mov eax, dword ptr [ecx + 0Ch]
mov ecx, dword ptr [ecx + 010h]
mov edx, eax
mov dword ptr [esp + 024h], eax
mov eax, ecx
mov dword ptr [esp + 028h], ecx
mov ecx, edi
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 018h]
mov dword ptr [esp + 02Ch], edi
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 01Ch]
fchs
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 034h]
cmp word ptr [eax + 012h], di
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b90]
mov dword ptr [esp + 024h], edx
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
je short loc_44853c
push esi
lea esi, [eax + 8]
loc_4484d7:
cmp edi, 3
jge short loc_44853b
fild dword ptr [esp + 0Ch]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esi - 8]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esi - 4]
fmul dword ptr [esp + 024h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esi]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858628]
mov byte ptr [esi + 034h], al
call near ptr __ftol2
mov byte ptr [esi + 035h], al
mov byte ptr [esi + 036h], 0
inc edi
add esi, 040h
cmp word ptr [esi + 0Ah], 0
mov dword ptr [esp + 0Ch], edi
jne short loc_4484d7
loc_44853b:
pop esi
loc_44853c:
pop edi
add esp, 02Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
