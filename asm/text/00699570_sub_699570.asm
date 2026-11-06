.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CVector9NormaliseEv:near
extern dummy_699F00:near
extern sub_699ff0:near
extern unk_858ee8:byte
public sub_699570
public loc_69958e
public loc_69959b
public loc_6995d4
public loc_69964b
public loc_699673
public loc_699676
public loc_6996cc
public loc_6996f2
public loc_69971d
public loc_699720
public loc_699736
public loc_699739
public loc_69978b
public loc_69978e
public loc_6997d4
.text segment byte public use32 'CODE'
sub_699570:
mov eax, dword ptr [esp + 4]
mov edx, dword ptr [eax + 014h]
sub esp, 0164h
push esi
push edi
mov edi, dword ptr [esp + 0174h]
xor cl, cl
cmp edx, edi
jne short loc_69958e
mov cl, 1
loc_69958e:
cmp dword ptr [eax + 018h], edi
je short loc_69959b
test cl, cl
je near ptr loc_6997d4
loc_69959b:
movsx ecx, byte ptr [eax]
dec ecx
je near ptr loc_6996f2
dec ecx
je short loc_6995d4
dec ecx
jne near ptr loc_6997d4
mov ecx, dword ptr [esp + 017Ch]
add eax, 4
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov al, 1
pop edi
pop esi
add esp, 0164h
ret
loc_6995d4:
mov esi, dword ptr [eax + 010h]
test esi, esi
je near ptr loc_6997d4
lea ecx, [esp + 030h]
call near ptr dummy_699F00
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
mov edx, dword ptr [esi + 014h]
lea ecx, [eax + 0Ch]
push 049742400h
push ecx
push eax
add eax, 018h
push eax
mov eax, dword ptr [esp + 0188h]
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 050h]
push ecx
call near ptr sub_699ff0
mov eax, dword ptr [esp + 054h]
add esp, 024h
cmp eax, 2
jne near ptr loc_6997d4
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_69964b
lea ecx, [edi + 4]
loc_69964b:
test eax, eax
fld dword ptr [esp + 034h]
fsub dword ptr [ecx]
fld dword ptr [esp + 038h]
fsub dword ptr [ecx + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 8]
fstp st(0)
fstp st(0)
je short loc_699673
add eax, 030h
jmp short loc_699676
loc_699673:
lea eax, [edi + 4]
loc_699676:
fld dword ptr [esp + 040h]
fsub dword ptr [eax]
fld dword ptr [esp + 044h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 8]
fsqrt
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_6996cc
mov eax, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 017Ch]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov al, 1
pop edi
pop esi
add esp, 0164h
ret
loc_6996cc:
mov edx, dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 017Ch]
mov eax, dword ptr [esp + 044h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov al, 1
pop edi
pop esi
add esp, 0164h
ret
loc_6996f2:
mov esi, dword ptr [eax + 010h]
test esi, esi
je near ptr loc_6997d4
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
fld dword ptr [ecx + 0Ch]
fcomp dword ptr [ecx + 010h]
fnstsw ax
test ah, 041h
jne short loc_69971d
fld dword ptr [ecx + 0Ch]
jmp short loc_699720
loc_69971d:
fld dword ptr [ecx + 010h]
loc_699720:
fadd dword ptr ds:[unk_858ee8]
mov eax, dword ptr [esi + 014h]
test eax, eax
fstp dword ptr [esp + 8]
je short loc_699736
add eax, 030h
jmp short loc_699739
loc_699736:
lea eax, [esi + 4]
loc_699739:
mov ecx, dword ptr [esp + 0178h]
fld dword ptr [ecx + 4]
fsub dword ptr [eax + 4]
fld dword ptr [ecx]
lea ecx, [esp + 0Ch]
fsub dword ptr [eax]
mov dword ptr [esp + 014h], 0
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [esp + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 02Ch]
je short loc_69978b
add eax, 030h
jmp short loc_69978e
loc_69978b:
lea eax, [esi + 4]
loc_69978e:
fld dword ptr [eax]
mov edx, dword ptr [esp + 017Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
fstp st(0)
fstp st(0)
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 018h]
fsub dword ptr [esp + 02Ch]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx + 8], eax
mov al, 1
pop edi
pop esi
add esp, 0164h
ret
loc_6997d4:
pop edi
xor al, al
pop esi
add esp, 0164h
ret
db 090h
.text ends
end
