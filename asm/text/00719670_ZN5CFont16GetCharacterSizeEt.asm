.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CTheScripts14IntroTextLinesE:byte
extern _ZN11CTheScripts31NumberOfIntroTextLinesThisFrameE:byte
extern _ZN5CFont20FindSubFontCharacterEch:near
extern _ZN5CFont4SizeE:byte
extern unk_a91404:byte
extern unk_a9140a:byte
extern unk_a91410:byte
extern unk_c71981:byte
public _ZN5CFont26GetCharacterSizeFromScriptEh
public loc_719682
public loc_7196c2
public loc_7196ca
public loc_7196d1
public loc_7196e5
public loc_7196ec
public loc_719722
.text segment byte public use32 'CODE'
_ZN5CFont26GetCharacterSizeFromScriptEh:
mov dl, byte ptr [esp + 4]
sub esp, 8
cmp dl, 03Fh
jne short loc_719682
xor dl, dl
mov byte ptr [esp + 0Ch], dl
loc_719682:
movzx eax, word ptr ds:[_ZN11CTheScripts31NumberOfIntroTextLinesThisFrameE]
imul eax, eax, 044h
mov cl, byte ptr [eax + unk_a91404]
mov byte ptr [esp + 3], cl
mov ecx, dword ptr [eax + unk_a91410]
fld dword ptr [eax + _ZN11CTheScripts14IntroTextLinesE]
sub ecx, 2
push ebx
mov bl, byte ptr [eax + unk_a9140a]
je short loc_7196ca
dec ecx
je short loc_7196c2
cmp dl, 091h
mov cl, byte ptr [eax + unk_a91410]
mov al, dl
jne short loc_7196e5
mov al, 040h
jmp short loc_7196ec
loc_7196c2:
mov cl, 1
mov byte ptr [esp + 8], cl
jmp short loc_7196d1
loc_7196ca:
xor cl, cl
mov byte ptr [esp + 8], 2
loc_7196d1:
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 010h]
push edx
push eax
call near ptr _ZN5CFont20FindSubFontCharacterEch
add esp, 8
jmp short loc_7196ec
loc_7196e5:
cmp dl, 09Bh
jbe short loc_7196ec
xor al, al
loc_7196ec:
mov dl, byte ptr [esp + 7]
test dl, dl
je short loc_719722
movzx ecx, cl
imul ecx, ecx, 0D2h
movzx edx, al
movzx eax, byte ptr [ecx + edx*1 + _ZN5CFont4SizeE]
movsx ecx, bl
mov dword ptr [esp + 010h], eax
pop ebx
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], ecx
fiadd dword ptr [esp + 0Ch]
fmulp st(1), st(0)
add esp, 8
ret
loc_719722:
movzx edx, cl
imul edx, edx, 0D2h
movzx eax, byte ptr [edx + unk_c71981]
movsx ecx, bl
mov dword ptr [esp + 010h], eax
pop ebx
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], ecx
fiadd dword ptr [esp + 0Ch]
fmulp st(1), st(0)
add esp, 8
ret
db 090h,090h,090h,090h
.text ends
end
