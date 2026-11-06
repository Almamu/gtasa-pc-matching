.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CMatrix10SetRotateXEf:near
extern _ZN7CMatrix7RotateZEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern unk_a94d80:byte
public _ZN11CTheScripts22ProcessAllSearchLightsEv
public loc_493a06
public loc_493a33
public loc_493aae
public loc_493b29
public loc_493b38
public loc_493b3b
public loc_493ba7
public loc_493baa
public loc_493bbf
public loc_493c42
public loc_493c86
public loc_493c9d
public loc_493ca0
public loc_493d8b
public loc_493d93
public loc_493df6
public loc_493dfe
public loc_493e06
public loc_493e20
.text segment byte public use32 'CODE'
_ZN11CTheScripts22ProcessAllSearchLightsEv:
sub esp, 060h
push ebx
push ebp
push esi
push edi
mov esi, offset unk_a94d80
mov dword ptr [esp + 010h], 8
xor ebx, ebx
loc_493a06:
cmp byte ptr [esi - 018h], bl
db 0Fh,084h,0F7h,03h,00h,00h ; je 0x493e06
mov al, byte ptr [esi - 015h]
test al, al
db 0Fh,089h,0ECh,03h,00h,00h ; jns 0x493e06
movzx eax, al
and eax, 0FFFFFF7Fh
dec eax
cmp eax, 3
db 0Fh,087h,05Ah,02h,00h,00h ; ja 0x493c86
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x493e20]
dd offset loc_493e20
loc_493a33:
fld dword ptr [esi + 010h]
fsub dword ptr [esi - 4]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
fld dword ptr [esi + 014h]
mov dword ptr [esp + 01Ch], eax
fsub dword ptr [esi]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esi + 018h]
mov ecx, dword ptr [esp + 02Ch]
fsub dword ptr [esi + 4]
mov dword ptr [esp + 020h], ecx
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
mov dword ptr [esp + 024h], edx
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr [esi + 028h]
fnstsw ax
test ah, 041h
jp near ptr loc_493c42
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esi + 018h]
mov dword ptr [esi - 4], eax
mov dword ptr [esi], ecx
mov dword ptr [esi + 4], edx
mov byte ptr [esi - 015h], 082h
jmp near ptr loc_493c86
loc_493aae:
fld dword ptr [esi + 01Ch]
fsub dword ptr [esi - 4]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
fld dword ptr [esi + 020h]
mov dword ptr [esp + 01Ch], eax
fsub dword ptr [esi]
fstp dword ptr [esp + 038h]
fld dword ptr [esi + 024h]
mov ecx, dword ptr [esp + 038h]
fsub dword ptr [esi + 4]
mov dword ptr [esp + 020h], ecx
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
fmul dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], edx
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr [esi + 028h]
fnstsw ax
test ah, 041h
jp near ptr loc_493c42
mov eax, dword ptr [esi + 01Ch]
mov ecx, dword ptr [esi + 020h]
mov edx, dword ptr [esi + 024h]
mov dword ptr [esi - 4], eax
mov dword ptr [esi], ecx
mov dword ptr [esi + 4], edx
mov byte ptr [esi - 015h], 081h
jmp near ptr loc_493c86
loc_493b29:
mov ecx, dword ptr [esi + 030h]
mov eax, dword ptr [ecx + 014h]
cmp eax, ebx
je short loc_493b38
add eax, 030h
jmp short loc_493b3b
loc_493b38:
lea eax, [ecx + 4]
loc_493b3b:
fld dword ptr [eax]
fsub dword ptr [esi - 4]
fstp dword ptr [esp + 040h]
fld dword ptr [eax + 4]
fsub dword ptr [esi]
fstp dword ptr [esp + 044h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 040h]
fsub dword ptr [esi + 4]
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
fmul dword ptr [esp + 048h]
mov dword ptr [esp + 024h], eax
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 044h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr [esi + 028h]
fnstsw ax
test ah, 041h
jp near ptr loc_493c42
mov eax, dword ptr [ecx + 014h]
cmp eax, ebx
je short loc_493ba7
add eax, 030h
jmp short loc_493baa
loc_493ba7:
lea eax, [ecx + 4]
loc_493baa:
mov ecx, dword ptr [eax]
mov dword ptr [esi - 4], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esi], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esi + 4], eax
jmp near ptr loc_493c86
loc_493bbf:
fld dword ptr [esi + 010h]
lea ecx, [esi + 010h]
fsub dword ptr [esi - 4]
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [esi + 014h]
mov dword ptr [esp + 01Ch], edx
fsub dword ptr [esi]
fstp dword ptr [esp + 050h]
fld dword ptr [esi + 018h]
mov eax, dword ptr [esp + 050h]
fsub dword ptr [esi + 4]
mov dword ptr [esp + 020h], eax
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
fmul dword ptr [esp + 054h]
mov dword ptr [esp + 024h], edx
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 050h]
faddp st(1), st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 04Ch]
faddp st(1), st(0)
fsqrt
fcomp dword ptr [esi + 028h]
fnstsw ax
test ah, 041h
jp short loc_493c42
mov eax, ecx
mov edx, dword ptr [eax]
mov dword ptr [esi - 4], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esi], edx
mov dword ptr [esi + 4], eax
mov byte ptr [esi - 015h], 080h
mov dword ptr [ecx], ebx
mov dword ptr [esi + 014h], ebx
mov dword ptr [esi + 018h], ebx
mov dword ptr [esi + 028h], ebx
jmp short loc_493c86
loc_493c42:
lea ecx, [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 028h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esi - 4]
fstp dword ptr [esi - 4]
fld dword ptr [esp + 020h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [esp + 024h]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
loc_493c86:
mov eax, dword ptr [esi + 03Ch]
cmp eax, ebx
je near ptr loc_493e06
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_493c9d
lea eax, [ecx + 030h]
jmp short loc_493ca0
loc_493c9d:
add eax, 4
loc_493ca0:
fld dword ptr [esi - 4]
fsub dword ptr [eax]
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
fld dword ptr [esi]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 068h]
fld dword ptr [esi + 4]
mov edx, dword ptr [esp + 068h]
fsub dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], ecx
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fchs
mov ecx, dword ptr [esi + 03Ch]
fld dword ptr [esp + 020h]
fpatan
mov ecx, dword ptr [ecx + 014h]
lea edx, [ecx + 030h]
mov eax, dword ptr [edx]
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 05Ch], eax
mov dword ptr [esp + 060h], edx
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fsqrt
fxch st(1)
fxch st(1)
fpatan
fstp dword ptr [esp + 014h]
mov edi, dword ptr [esp + 014h]
push edi
call near ptr _ZN7CMatrix10SetRotateXEf
mov eax, dword ptr [esi + 03Ch]
mov ebp, dword ptr [esp + 018h]
mov ecx, dword ptr [eax + 014h]
push ebp
call near ptr _ZN7CMatrix7RotateZEf
fld dword ptr [esp + 058h]
mov ecx, dword ptr [esi + 03Ch]
mov eax, dword ptr [ecx + 014h]
fadd dword ptr [eax + 030h]
fstp dword ptr [eax + 030h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [eax + 034h]
fstp dword ptr [eax + 034h]
fld dword ptr [esp + 060h]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
mov eax, dword ptr [esi + 03Ch]
mov ecx, dword ptr [eax + 018h]
cmp ecx, ebx
je short loc_493d93
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax + 014h]
add ecx, 010h
cmp edx, ebx
push ecx
je short loc_493d8b
mov ecx, edx
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_493d93
loc_493d8b:
lea ecx, [eax + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_493d93:
mov ecx, dword ptr [esi + 03Ch]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov edx, dword ptr [esi + 038h]
mov ecx, dword ptr [edx + 014h]
push edi
call near ptr _ZN7CMatrix10SetRotateXEf
mov eax, dword ptr [esi + 038h]
mov ecx, dword ptr [eax + 014h]
push ebp
call near ptr _ZN7CMatrix7RotateZEf
fld dword ptr [esp + 058h]
mov ecx, dword ptr [esi + 038h]
mov eax, dword ptr [ecx + 014h]
fadd dword ptr [eax + 030h]
fstp dword ptr [eax + 030h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [eax + 034h]
fstp dword ptr [eax + 034h]
fld dword ptr [esp + 060h]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
mov edx, dword ptr [esi + 038h]
mov eax, dword ptr [edx + 018h]
cmp eax, ebx
je short loc_493dfe
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
cmp ecx, ebx
push eax
je short loc_493df6
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_493dfe
loc_493df6:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_493dfe:
mov ecx, dword ptr [esi + 038h]
call near ptr _ZN7CEntity13UpdateRwFrameEv
loc_493e06:
mov eax, dword ptr [esp + 010h]
add esi, 07Ch
dec eax
mov dword ptr [esp + 010h], eax
db 0Fh,085h,0EEh,0FBh,0FFh,0FFh ; jne 0x493a06
pop edi
pop esi
pop ebp
pop ebx
add esp, 060h
ret
loc_493e20:
dd offset loc_493a33
dd offset loc_493aae
dd offset loc_493b29
dd offset loc_493bbf
.text ends
end
