.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern TheCamera:byte
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CPedIntelligence11GetTaskHoldEb:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern fMinusOne:byte
extern g_blendDistInv_:byte
extern sub_509ce0:near
extern sub_50cde0:near
extern sub_50cfa0:near
extern sub_516b20:near
extern sub_520190:near
extern unk_858b8c:byte
extern unk_858c24:byte
extern unk_858c84:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858f54:byte
extern unk_8a5b14:byte
extern unk_8a5b15:byte
extern unk_8a5b17:byte
extern unk_8cce1c:byte
extern unk_8cce28:byte
extern unk_8cce34:byte
extern unk_8cce40:byte
extern unk_8cce4c:byte
extern unk_b6f018:byte
extern unk_b6f01c:byte
extern unk_b6f020:byte
extern unk_b6f0f0:byte
extern unk_b6f0fc:byte
extern unk_b6fc70:byte
extern unk_b6fc74:byte
public sub_520690
public loc_5206ad
public loc_5206c3
public loc_5206c8
public loc_5206eb
public loc_5206f0
public loc_52070c
public loc_520718
public loc_52071b
public loc_52073b
public loc_52073e
public loc_5207c1
public loc_5207c9
public loc_5207e3
public loc_5208be
public loc_5208c1
public loc_52091d
public loc_520960
public loc_5209a0
public loc_520a1c
public loc_520a50
public loc_520ab3
public loc_520b06
public loc_520b6c
public loc_520c10
public loc_520d08
public loc_520d7e
public loc_520e28
.text segment byte public use32 'CODE'
sub_520690:
sub esp, 03Ch
push ebx
push edi
mov edi, ecx
mov cx, word ptr [edi + 0Ch]
cmp cx, 012h
je short loc_5206ad
cmp cx, 016h
je short loc_5206ad
cmp cx, 3
jne short loc_5206c3
loc_5206ad:
mov eax, dword ptr [edi + 021Ch]
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
mov byte ptr [esp + 9], 1
je short loc_5206c8
loc_5206c3:
mov byte ptr [esp + 9], 0
loc_5206c8:
mov ebx, dword ptr [edi + 021Ch]
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 3
sete dl
cmp cx, 010h
mov byte ptr [esp + 0Bh], dl
jne short loc_5206eb
cmp al, 2
mov byte ptr [esp + 0Ah], 1
je short loc_5206f0
loc_5206eb:
mov byte ptr [esp + 0Ah], 0
loc_5206f0:
mov al, byte ptr [esp + 9]
test al, al
jne short loc_52070c
mov al, byte ptr [esp + 0Ah]
test al, al
jne short loc_52070c
test dl, dl
jne short loc_52070c
pop edi
xor al, al
pop ebx
add esp, 03Ch
ret
loc_52070c:
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_520718
add eax, 030h
jmp short loc_52071b
loc_520718:
lea eax, [ebx + 4]
loc_52071b:
mov edx, dword ptr [eax]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_52073b
add eax, 030h
jmp short loc_52073e
loc_52073b:
lea eax, [ebx + 4]
loc_52073e:
fld dword ptr [eax]
push ebp
fsub dword ptr [edi + 019Ch]
push esi
lea esi, [edi + 019Ch]
lea ebp, [edi + 0190h]
fstp dword ptr [esp + 028h]
mov edx, ebp
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 028h]
fsub dword ptr [esi + 8]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [edx + 8], eax
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_52091d
cmp cx, 012h
mov edx, dword ptr ds:[unk_b6f018]
mov eax, dword ptr ds:[unk_b6f01c]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr ds:[unk_b6f020]
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], edx
mov byte ptr [edi + 7], 1
jne short loc_5207c1
mov eax, dword ptr [edi + 0D0h]
mov dword ptr [esp + 014h], eax
jmp short loc_5207c9
loc_5207c1:
mov dword ptr [esp + 014h], 041780000h
loc_5207c9:
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_5207e3
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5207e3:
mov edx, dword ptr [ebx + 014h]
add edx, 010h
mov ecx, dword ptr [edx]
mov eax, esi
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
fld dword ptr [edi + 01A4h]
fadd dword ptr ds:[unk_858cc4]
fstp dword ptr [edi + 01A4h]
fld dword ptr [esp + 014h]
fmul dword ptr [esi]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 4]
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(2)
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
mov dword ptr [eax], ecx
fadd st(0), st(1)
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fstp st(0)
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 048h]
mov dword ptr [esp + 034h], edx
fadd dword ptr [esp + 024h]
mov edx, dword ptr [edi + 021Ch]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 038h], eax
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edx
mov dword ptr ds:[unk_b6fc70], 0
mov eax, dword ptr [edi + 021Ch]
mov dword ptr [esp + 03Ch], ecx
push eax
mov ecx, offset TheCamera
call near ptr sub_50cde0
lea ecx, [esp + 034h]
push ecx
push esi
mov ecx, offset TheCamera
call near ptr sub_520190
mov eax, dword ptr [edi + 021Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5208be
lea eax, [ecx + 030h]
jmp short loc_5208c1
loc_5208be:
add eax, 4
loc_5208c1:
fld dword ptr [eax]
mov edx, ebp
fsub dword ptr [esi]
fstp dword ptr [esp + 028h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 028h]
fsub dword ptr [esi + 8]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr sub_509ce0
mov edx, dword ptr [edi + 021Ch]
lea ecx, [esp + 034h]
push ecx
push esi
push 0
push edx
mov ecx, offset TheCamera
call near ptr sub_516b20
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
loc_52091d:
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_520b6c
mov byte ptr [edi + 7], 1
mov eax, dword ptr ds:[Camera]
push 03D4CCCCDh
push eax
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
mov ebx, dword ptr [edi + 021Ch]
mov eax, dword ptr [ebx + 014h]
add esp, 8
test eax, eax
jne short loc_520960
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_520960:
mov edx, dword ptr [ebx + 014h]
add edx, 010h
mov ecx, dword ptr [edx]
mov eax, ebp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov ecx, ebp
mov dword ptr [eax + 8], edx
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [edi + 021Ch]
cmp dword ptr [ecx + 0590h], 5
jne short loc_5209a0
fld dword ptr [edi + 01A4h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [edi + 01A4h]
loc_5209a0:
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 2
jne short loc_520a1c
fld dword ptr [ebp]
mov eax, ebp
fmul dword ptr ds:[unk_858f54]
fld dword ptr [ebp + 4]
fmul dword ptr ds:[unk_858f54]
fld dword ptr [ebp + 8]
fmul dword ptr ds:[unk_858f54]
fstp dword ptr [esp + 048h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 048h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [ebp]
fchs
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [ebp + 4]
fchs
fstp dword ptr [esp + 02Ch]
fld dword ptr [ebp + 8]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [eax], ecx
fchs
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, edi
call near ptr sub_509ce0
jmp near ptr loc_520b6c
loc_520a1c:
mov ecx, dword ptr [edi + 021Ch]
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
jne near ptr loc_520b06
mov ebx, dword ptr [edi + 021Ch]
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_520a50
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebx + 014h]
push edx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_520a50:
mov eax, dword ptr [ebx + 014h]
fld dword ptr [eax + 020h]
add eax, 020h
fmul dword ptr ds:[fMinusOne]
mov ebx, dword ptr [edi + 021Ch]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [eax + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 02Ch]
fmul dword ptr ds:[fMinusOne]
mov eax, ebp
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_520ab3
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebx + 014h]
push edx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_520ab3:
mov eax, dword ptr [ebx + 014h]
add eax, 010h
mov edx, dword ptr [eax]
lea ecx, [edi + 01B4h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
fld dword ptr [ebp]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [ebp + 4]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [ebp + 8]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 048h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 048h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
jmp short loc_520b6c
loc_520b06:
fld dword ptr [ebp]
mov ecx, ebp
fmul dword ptr ds:[unk_858c84]
fld dword ptr [ebp + 4]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [ebp + 8]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 048h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 048h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [ebp]
fchs
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fld dword ptr [ebp + 4]
fchs
fstp dword ptr [esp + 02Ch]
fld dword ptr [ebp + 8]
mov eax, dword ptr [esp + 02Ch]
fchs
mov dword ptr [ecx], edx
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
loc_520b6c:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_520e28
fld dword ptr [edi + 0BCh]
mov eax, esi
fcos
mov dword ptr [esp + 030h], 0
fchs
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [edi + 0BCh]
mov dword ptr [eax], ecx
fsin
mov ecx, dword ptr [esp + 030h]
fchs
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [edi + 021Ch]
fld dword ptr [eax + 0580h]
add eax, 0578h
fmul dword ptr [esi + 8]
mov ecx, esi
fld dword ptr [eax + 4]
fmul dword ptr [esi + 4]
faddp st(1), st(0)
fld dword ptr [eax]
fmul dword ptr [esi]
faddp st(1), st(0)
fsubr dword ptr [edi + 01A4h]
fadd dword ptr ds:[unk_858c24]
fstp dword ptr [edi + 01A4h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8cce4c]
fadd dword ptr ds:[unk_b6f0fc]
fld dword ptr ds:[unk_858cc8]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_520c10
fstp st(0)
fld dword ptr ds:[unk_858cc8]
loc_520c10:
fld st(0)
mov edx, esi
fmul dword ptr [esi]
fld st(1)
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 03Ch]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
fld dword ptr [esp + 038h]
mov dword ptr [edx], eax
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 02Ch]
fadd dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [edx + 8], eax
mov ebx, dword ptr ds:[unk_b6f0f0]
mov eax, dword ptr [edi + 021Ch]
lea ebx, [ebx*4 - 4]
mov ecx, dword ptr [ebx + unk_8cce40]
mov edx, dword ptr [ebx + unk_8cce34]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr [eax + 047Ch]
mov dword ptr [esp + 018h], edx
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
je short loc_520d08
fld dword ptr [ebx + unk_8cce28]
mov ecx, esi
fld dword ptr [ebx + unk_8cce1c]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esi]
fld dword ptr [esp + 020h]
fsub dword ptr [esi + 4]
fld dword ptr [esp + 024h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 048h]
fxch st(1)
fmul st(0), st(3)
fstp dword ptr [esp + 034h]
fmul st(0), st(2)
fld dword ptr [esp + 048h]
fmul st(0), st(3)
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fxch st(1)
mov dword ptr [ecx], edx
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fadd dword ptr [esp + 024h]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
fadd dword ptr [edi + 01A4h]
fstp dword ptr [edi + 01A4h]
fstp st(0)
loc_520d08:
fld dword ptr [esp + 014h]
mov ecx, dword ptr [edi + 021Ch]
fadd dword ptr [edi + 01A4h]
push 0
lea eax, [esp + 020h]
push eax
fstp dword ptr [edi + 01A4h]
push esi
fld dword ptr [esp + 030h]
push ecx
fadd dword ptr [esp + 028h]
mov ecx, offset TheCamera
fstp dword ptr [esp + 034h]
call near ptr sub_50cfa0
mov eax, dword ptr [edi + 021Ch]
test eax, eax
mov dword ptr ds:[unk_b6fc70], 0
je short loc_520d7e
mov eax, dword ptr [eax + 047Ch]
push 0
mov ecx, eax
call near ptr _ZNK16CPedIntelligence11GetTaskHoldEb
test eax, eax
je short loc_520d7e
mov eax, dword ptr [eax + 8]
test eax, eax
je short loc_520d7e
mov edx, dword ptr ds:[unk_b6fc70]
mov dword ptr [edx*4 + unk_b6fc74], eax
inc dword ptr ds:[unk_b6fc70]
loc_520d7e:
lea eax, [esp + 01Ch]
push eax
push esi
mov ecx, offset TheCamera
mov byte ptr ds:[unk_8a5b14], 1
mov byte ptr ds:[unk_8a5b15], 1
mov byte ptr ds:[unk_8a5b17], 1
call near ptr sub_520190
fld dword ptr [esp + 01Ch]
fsub dword ptr [esi]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
mov edx, dword ptr [esp + 02Ch]
fsub dword ptr [esi + 8]
mov dword ptr [ebp], ecx
mov dword ptr [ebp + 4], edx
mov ecx, edi
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [ebp + 8], eax
call near ptr sub_509ce0
mov edx, dword ptr [edi + 021Ch]
lea ecx, [esp + 01Ch]
push ecx
push esi
push edx
push 0
mov ecx, offset TheCamera
call near ptr sub_516b20
cmp dword ptr ds:[unk_b6f0f0], 1
jne short loc_520e28
mov ecx, dword ptr ds:[Camera]
fld dword ptr [ecx + 080h]
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
jne short loc_520e28
push 03D4CCCCDh
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_520e28:
mov ecx, edi
call near ptr sub_509ce0
pop esi
pop ebp
pop edi
mov al, 1
pop ebx
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
