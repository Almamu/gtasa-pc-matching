.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ScriptParams:byte
extern _ZN11CTheScripts15DrawDebugSquareEffff:near
extern _ZN11CTheScripts22HighlightImportantAreaEjfffff:near
extern _ZN11CTheScripts7DbgFlagE:byte
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript17UpdateCompareFlagEh:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
public _ZN14CRunningScript21LocateCharCharCommandEi
public loc_487113
public loc_48711a
public loc_487146
public loc_487148
public loc_487164
public loc_487166
public loc_48718b
public loc_487190
public loc_48719c
public loc_48719f
public loc_4871d4
public loc_4871d9
public loc_4871e5
public loc_4871e8
public loc_487229
public loc_48722f
public loc_4872c4
public loc_487302
public loc_48731e
public loc_487324
public loc_487328
public loc_48732d
public loc_48737a
public loc_4873a4
public loc_4873ac
public loc_4873ec
public loc_4873f8
public loc_487408
.text segment byte public use32 'CODE'
_ZN14CRunningScript21LocateCharCharCommandEi:
mov eax, dword ptr [esp + 4]
sub esp, 030h
cmp eax, 0104h
push ebx
push esi
push edi
mov ebx, ecx
jl short loc_487113
cmp eax, 0106h
jg short loc_487113
mov byte ptr [esp + 0Fh], 1
push 6
jmp short loc_48711a
loc_487113:
mov byte ptr [esp + 0Fh], 0
push 5
loc_48711a:
mov ecx, ebx
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edi, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov esi, dword ptr [edi + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [esi + eax*1], cl
jne short loc_487146
mov ecx, dword ptr [edi]
imul eax, eax, 07C4h
add eax, ecx
jmp short loc_487148
loc_487146:
xor eax, eax
loc_487148:
mov edx, dword ptr ds:[unk_a43c7c]
mov ecx, edx
sar ecx, 8
cmp byte ptr [ecx + esi*1], dl
jne short loc_487164
mov edx, dword ptr [edi]
imul ecx, ecx, 07C4h
add ecx, edx
jmp short loc_487166
loc_487164:
xor ecx, ecx
loc_487166:
push ebp
mov ebp, dword ptr [eax + 046Ch]
shr ebp, 8
and ebp, 1
je short loc_487190
mov edx, dword ptr [eax + 058Ch]
test edx, edx
je short loc_487190
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_48718b
add eax, 030h
jmp short loc_48719f
loc_48718b:
lea eax, [edx + 4]
jmp short loc_48719f
loc_487190:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_48719c
lea eax, [edx + 030h]
jmp short loc_48719f
loc_48719c:
add eax, 4
loc_48719f:
mov edx, dword ptr [eax]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [ecx + 046Ch]
test ah, 1
mov dword ptr [esp + 038h], edx
je short loc_4871d9
mov eax, dword ptr [ecx + 058Ch]
test eax, eax
je short loc_4871d9
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4871d4
lea eax, [ecx + 030h]
jmp short loc_4871e8
loc_4871d4:
add eax, 4
jmp short loc_4871e8
loc_4871d9:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_4871e5
add eax, 030h
jmp short loc_4871e8
loc_4871e5:
lea eax, [ecx + 4]
loc_4871e8:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov edi, dword ptr [eax + 8]
mov eax, dword ptr ds:[unk_a43c80]
mov dword ptr [esp + 018h], eax
mov al, byte ptr [esp + 013h]
test al, al
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], edi
mov dword ptr [esp + 014h], ecx
je short loc_487229
mov edx, dword ptr ds:[unk_a43c88]
mov esi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 024h], edx
jmp short loc_48722f
loc_487229:
mov esi, dword ptr ds:[unk_a43c88]
loc_48722f:
fld dword ptr [esp + 028h]
test al, al
fsub dword ptr [esp + 018h]
mov byte ptr [esp + 01Ch], 0
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 020h]
fnstsw ax
je short loc_4872c4
test ah, 1
db 0Fh,085h,0D6h,00h,00h,00h ; jne 0x48732d
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 0Fh,085h,0BFh,00h,00h,00h ; jne 0x48732d
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0A8h,00h,00h,00h ; jp 0x48732d
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 0Fh,085h,091h,00h,00h,00h ; jne 0x48732d
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
db 07Ah,07Eh ; jp 0x48732d
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 1
je short loc_487302
db 0EBh,069h ; jmp 0x48732d
loc_4872c4:
test ah, 1
db 075h,064h ; jne 0x48732d
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 075h,051h ; jne 0x48732d
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 07Ah,03Eh ; jp 0x48732d
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 075h,02Bh ; jne 0x48732d
loc_487302:
mov eax, dword ptr [esp + 044h]
add eax, 0FFFFFF0Eh
cmp eax, 014h
db 077h,01Dh ; ja 0x48732d
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x487408]
dd offset loc_487408
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4873f8]
dd offset loc_4873f8
loc_48731e:
test ebp, ebp
jne short loc_48732d
jmp short loc_487328
loc_487324:
test ebp, ebp
je short loc_48732d
loc_487328:
mov byte ptr [esp + 01Ch], 1
loc_48732d:
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov ecx, ebx
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test esi, esi
mov esi, dword ptr [esp + 020h]
pop ebp
je short loc_4873ac
fld dword ptr [esp + 028h]
mov al, byte ptr [esp + 0Fh]
test al, al
fadd dword ptr [esp + 010h]
je short loc_48737a
mov edx, dword ptr [ebx + 014h]
push edi
sub esp, 0Ch
fstp dword ptr [esp + 8]
add edx, ebx
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp]
push esi
push edx
jmp short loc_4873a4
loc_48737a:
mov eax, dword ptr [ebx + 014h]
push 0C2C80000h
sub esp, 0Ch
fstp dword ptr [esp + 8]
add eax, ebx
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp]
push esi
push eax
loc_4873a4:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_4873ac:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_4873ec
mov al, byte ptr [esp + 0Fh]
test al, al
jne short loc_4873ec
fld dword ptr [esp + 028h]
sub esp, 0Ch
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp]
push esi
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_4873ec:
pop edi
pop esi
pop ebx
add esp, 030h
ret 4
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4873f8:
dd offset loc_487328
dd offset loc_48731e
dd offset loc_487324
dd offset loc_48732d
loc_487408:
db 00h,01h,02h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,00h,01h,02h,090h,090h,090h
.text ends
end
