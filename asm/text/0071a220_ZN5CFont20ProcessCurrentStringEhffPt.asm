.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN5CFont10ParseTokenEPcR5CRGBAhPc:near
extern _ZN5CFont12RenderStringEffPtS0_f:near
extern _ZN5CFont14GetStringWidthEPthh:near
extern _ZN5CFont7NewLineE:byte
extern _ZN5CFont8SetColorE5CRGBA:near
extern _ZN5CFont9PS2SymbolE:byte
extern aC_0:byte
extern gString:byte
extern sprintf:near
extern sub_719750:near
extern _ZN5CFont7DetailsE:byte
extern unk_858b8c:byte
extern unk_85950c:byte
extern unk_c71a68:byte
extern unk_c71a78:byte
extern unk_c71a79:byte
extern unk_c71a7a:byte
extern unk_c71a88:byte
extern unk_c71a8c:byte
extern unk_c71a90:byte
public _ZN5CFont20ProcessCurrentStringEhffPt
public loc_71a273
public loc_71a27b
public loc_71a299
public loc_71a2ce
public loc_71a2f0
public loc_71a2f8
public loc_71a2fe
public loc_71a31e
public loc_71a326
public loc_71a33b
public loc_71a344
public loc_71a36e
public loc_71a372
public loc_71a388
public loc_71a39e
public loc_71a3a8
public loc_71a3b3
public loc_71a3e6
public loc_71a421
public loc_71a42c
public loc_71a43b
public loc_71a450
public loc_71a458
public loc_71a460
public loc_71a46b
public loc_71a47d
public loc_71a4c2
public loc_71a4ca
public loc_71a4e3
public loc_71a4f1
public loc_71a501
public loc_71a521
public loc_71a52e
public loc_71a53f
public loc_71a543
public loc_71a56f
public loc_71a577
public loc_71a58e
public loc_71a598
public loc_71a5a8
public loc_71a5b1
public loc_71a5b2
public loc_71a5cd
.text segment byte public use32 'CODE'
_ZN5CFont20ProcessCurrentStringEhffPt:
sub esp, 012Ch
xor eax, eax
push ebx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[_ZN5CFont7DetailsE]
push ebp
mov dword ptr [esp + 02Ch], eax
mov al, byte ptr ds:[unk_c71a79]
test al, al
push esi
mov esi, dword ptr [esp + 0148h]
mov bl, 1
mov byte ptr [esp + 0Fh], 0
mov dword ptr [esp + 028h], 0
mov ebp, esi
jne short loc_71a273
mov al, byte ptr ds:[unk_c71a7a]
test al, al
jne short loc_71a273
mov ecx, dword ptr [esp + 0140h]
mov dword ptr [esp + 010h], ecx
jmp short loc_71a27b
loc_71a273:
mov dword ptr [esp + 010h], 0
loc_71a27b:
cmp byte ptr [esi], 0
mov edx, dword ptr [esp + 0144h]
mov dword ptr [esp + 024h], edx
je near ptr loc_71a5b2
cmp byte ptr [esi], 0
push edi
je near ptr loc_71a5b1
loc_71a299:
push 0
push 0
push esi
mov byte ptr ds:[_ZN5CFont9PS2SymbolE], 0
call near ptr _ZN5CFont14GetStringWidthEPthh
fstp dword ptr [esp + 02Ch]
mov al, byte ptr [esi]
add esp, 0Ch
cmp al, 07Eh
jne short loc_71a2ce
lea eax, [esp + 013h]
push eax
push 1
lea ecx, [esp + 040h]
push ecx
push esi
call near ptr _ZN5CFont10ParseTokenEPcR5CRGBAhPc
add esp, 010h
mov esi, eax
loc_71a2ce:
mov cl, byte ptr ds:[unk_c71a79]
test cl, cl
jne short loc_71a2f8
mov al, byte ptr ds:[unk_c71a7a]
test al, al
je short loc_71a2f0
fld dword ptr [esp + 0144h]
fsub dword ptr ds:[unk_c71a90]
jmp short loc_71a2fe
loc_71a2f0:
fld dword ptr ds:[unk_c71a88]
jmp short loc_71a2fe
loc_71a2f8:
fld dword ptr ds:[unk_c71a8c]
loc_71a2fe:
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 014h]
fst dword ptr [esp + 020h]
fcomp st(1)
fnstsw ax
mov al, byte ptr ds:[_ZN5CFont7NewLineE]
fstp st(0)
test ah, 041h
jne short loc_71a31e
test bl, bl
je short loc_71a326
loc_71a31e:
test al, al
je near ptr loc_71a4e3
loc_71a326:
mov dl, byte ptr ds:[_ZN5CFont9PS2SymbolE]
test dl, dl
mov dword ptr [esp + 030h], 0
je short loc_71a33b
sub esi, 3
loc_71a33b:
test al, al
lea edi, [esi - 3]
jne short loc_71a344
mov edi, esi
loc_71a344:
mov al, byte ptr ds:[unk_c71a78]
test al, al
je short loc_71a36e
test cl, cl
jne short loc_71a39e
movsx edx, word ptr [esp + 024h]
fld dword ptr ds:[unk_c71a88]
fsub dword ptr [esp + 02Ch]
mov dword ptr [esp + 020h], edx
fidiv dword ptr [esp + 020h]
fstp dword ptr [esp + 030h]
jmp short loc_71a372
loc_71a36e:
test cl, cl
jne short loc_71a39e
loc_71a372:
mov al, byte ptr ds:[unk_c71a7a]
test al, al
jne short loc_71a388
mov eax, dword ptr [esp + 0144h]
mov dword ptr [esp + 018h], eax
jmp short loc_71a3b3
loc_71a388:
push 0
call near ptr sub_719750
fsubr dword ptr [esp + 018h]
mov cl, byte ptr ds:[unk_c71a79]
add esp, 4
jmp short loc_71a3a8
loc_71a39e:
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b8c]
loc_71a3a8:
fsubr dword ptr [esp + 0144h]
fstp dword ptr [esp + 018h]
loc_71a3b3:
mov edx, dword ptr [esp + 01Ch]
mov al, byte ptr [esp + 0140h]
inc edx
test al, al
mov dword ptr [esp + 01Ch], edx
je short loc_71a3e6
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 018h]
push ecx
push edi
push ebp
push edx
push eax
call near ptr _ZN5CFont12RenderStringEffPtS0_f
mov cl, byte ptr ds:[unk_c71a79]
add esp, 014h
loc_71a3e6:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_71a47d
movzx ecx, al
push ecx
push offset aC_0
push offset gString
call near ptr sprintf
mov cl, byte ptr ds:[gString]
add esp, 0Ch
test cl, cl
lea eax, [esp + 03Ch]
je short loc_71a42c
mov edx, offset gString
lea esi, [esp + 03Ch]
sub edx, esi
loc_71a421:
mov byte ptr [eax], cl
mov cl, byte ptr [edx + eax*1 + 1]
inc eax
test cl, cl
jne short loc_71a421
loc_71a42c:
mov byte ptr [eax], 0
mov al, byte ptr ds:[_ZN5CFont7NewLineE]
test al, al
je short loc_71a43b
add edi, 3
loc_71a43b:
mov cl, byte ptr [esp + 03Ch]
test cl, cl
mov edx, edi
lea eax, [esp + 03Ch]
je short loc_71a458
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_71a450:
mov cl, byte ptr [eax + 1]
inc eax
test cl, cl
jne short loc_71a450
loc_71a458:
mov cl, byte ptr [edi]
test cl, cl
je short loc_71a46b
mov edi, edi
loc_71a460:
mov byte ptr [eax], cl
mov cl, byte ptr [edx + 1]
inc eax
inc edx
test cl, cl
jne short loc_71a460
loc_71a46b:
mov cl, byte ptr ds:[unk_c71a79]
mov byte ptr [eax], 0
lea esi, [esp + 03Ch]
mov byte ptr [esp + 013h], 0
loc_71a47d:
test cl, cl
fld dword ptr ds:[unk_c71a68]
fmul dword ptr ds:[unk_85950c]
mov byte ptr ds:[_ZN5CFont7NewLineE], 0
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_c71a68]
db 0DCh,0C0h ; fadd st(0), st(0)
faddp st(1), st(0)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
jne short loc_71a4c2
mov al, byte ptr ds:[unk_c71a7a]
test al, al
jne short loc_71a4c2
mov edx, dword ptr [esp + 0144h]
mov dword ptr [esp + 014h], edx
jmp short loc_71a4ca
loc_71a4c2:
mov dword ptr [esp + 014h], 0
loc_71a4ca:
mov ebp, esi
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 02Ch], 0
mov bl, 1
jmp near ptr loc_71a598
loc_71a4e3:
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 014h], eax
mov al, byte ptr [esi]
cmp al, 020h
je short loc_71a501
loc_71a4f1:
test al, al
je short loc_71a501
cmp al, 07Eh
je short loc_71a501
mov al, byte ptr [esi + 1]
inc esi
cmp al, 020h
jne short loc_71a4f1
loc_71a501:
mov al, byte ptr [esi]
test al, al
jne short loc_71a56f
test cl, cl
jne short loc_71a52e
mov al, byte ptr ds:[unk_c71a7a]
test al, al
jne short loc_71a521
mov ecx, dword ptr [esp + 0144h]
mov dword ptr [esp + 018h], ecx
jmp short loc_71a543
loc_71a521:
fld dword ptr [esp + 0144h]
fsub dword ptr [esp + 014h]
jmp short loc_71a53f
loc_71a52e:
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr [esp + 0144h]
loc_71a53f:
fstp dword ptr [esp + 018h]
loc_71a543:
mov ecx, dword ptr [esp + 01Ch]
mov al, byte ptr [esp + 0140h]
inc ecx
test al, al
mov dword ptr [esp + 01Ch], ecx
je short loc_71a598
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 018h]
push 0
push esi
push ebp
push edx
push eax
call near ptr _ZN5CFont12RenderStringEffPtS0_f
add esp, 014h
jmp short loc_71a598
loc_71a56f:
test bl, bl
jne short loc_71a577
inc dword ptr [esp + 024h]
loc_71a577:
cmp al, 07Eh
je short loc_71a58e
push 0
call near ptr sub_719750
fadd dword ptr [esp + 018h]
add esp, 4
inc esi
fstp dword ptr [esp + 014h]
loc_71a58e:
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 02Ch], ecx
xor bl, bl
loc_71a598:
mov al, byte ptr ds:[_ZN5CFont9PS2SymbolE]
test al, al
je short loc_71a5a8
mov byte ptr ds:[_ZN5CFont9PS2SymbolE], 0
loc_71a5a8:
cmp byte ptr [esi], 0
jne near ptr loc_71a299
loc_71a5b1:
pop edi
loc_71a5b2:
mov al, byte ptr [esp + 013Ch]
test al, al
pop esi
pop ebp
pop ebx
je short loc_71a5cd
mov edx, dword ptr [esp + 024h]
push edx
call near ptr _ZN5CFont8SetColorE5CRGBA
add esp, 4
loc_71a5cd:
mov ax, word ptr [esp + 0Ch]
add esp, 012Ch
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
