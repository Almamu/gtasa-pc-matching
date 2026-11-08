.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ScriptParams:byte
extern _ZN11CTheScripts12IsPedStoppedEP4CPed:near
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
extern unk_a43c90:byte
extern unk_a43c94:byte
public _ZN14CRunningScript17LocateCharCommandEi
public loc_486daa
public loc_486db1
public loc_486ddd
public loc_486ddf
public loc_486e00
public loc_486e05
public loc_486e11
public loc_486e14
public loc_486e41
public loc_486e54
public loc_486e9f
public loc_486ead
public loc_486f45
public loc_486f83
public loc_486f9c
public loc_486fa9
public loc_486fb4
public loc_486fb9
public loc_48701a
public loc_48704f
public loc_487057
public loc_4870a2
public loc_4870a8
public loc_4870b0
public loc_4870c8
public loc_4870d8
.text segment byte public use32 'CODE'
_ZN14CRunningScript17LocateCharCommandEi:
sub esp, 02Ch
push ebx
push ebp
mov ebp, dword ptr [esp + 038h]
push esi
xor bl, bl
cmp ebp, 0FEh
push edi
mov dword ptr [esp + 02Ch], ecx
jl short loc_486daa
cmp ebp, 0103h
jg short loc_486daa
mov byte ptr [esp + 040h], 1
push 8
jmp short loc_486db1
loc_486daa:
mov byte ptr [esp + 040h], 0
push 6
loc_486db1:
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov esi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + esi*1], cl
jne short loc_486ddd
mov ecx, dword ptr [edx]
imul eax, eax, 07C4h
add eax, ecx
mov esi, eax
jmp short loc_486ddf
loc_486ddd:
xor esi, esi
loc_486ddf:
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_486e05
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_486e05
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_486e00
lea eax, [ecx + 030h]
jmp short loc_486e14
loc_486e00:
add eax, 4
jmp short loc_486e14
loc_486e05:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_486e11
add eax, 030h
jmp short loc_486e14
loc_486e11:
lea eax, [esi + 4]
loc_486e14:
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
lea eax, [ebp - 0EFh]
cmp eax, 014h
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
db 077h,021h ; ja 0x486e54
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x4870b0]
dd offset loc_4870b0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4870a8]
dd offset loc_4870a8
loc_486e41:
push esi
call near ptr _ZN11CTheScripts12IsPedStoppedEP4CPed
add esp, 4
test al, al
jne short loc_486e54
mov byte ptr [esp + 020h], al
mov bl, 1
loc_486e54:
mov eax, dword ptr ds:[unk_a43c80]
mov edx, dword ptr ds:[unk_a43c7c]
mov ecx, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 018h], eax
mov al, byte ptr [esp + 040h]
test al, al
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr ds:[unk_a43c88]
je short loc_486e9f
mov edi, dword ptr ds:[unk_a43c94]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 028h], edx
jmp short loc_486ead
loc_486e9f:
mov edi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 010h], edx
loc_486ead:
test bl, bl
db 0Fh,085h,04h,01h,00h,00h ; jne 0x486fb9
fld dword ptr [esp + 01Ch]
test al, al
fsub dword ptr [esp + 014h]
mov byte ptr [esp + 020h], bl
fcomp dword ptr [esp + 030h]
fnstsw ax
je short loc_486f45
test ah, 041h
db 0Fh,08Ah,0E5h,00h,00h,00h ; jp 0x486fb9
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 1
db 0Fh,085h,0CEh,00h,00h,00h ; jne 0x486fb9
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 010h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0B7h,00h,00h,00h ; jp 0x486fb9
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 0Fh,085h,0A0h,00h,00h,00h ; jne 0x486fb9
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 028h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,089h,00h,00h,00h ; jp 0x486fb9
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 024h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
je short loc_486f83
db 0EBh,074h ; jmp 0x486fb9
loc_486f45:
test ah, 041h
db 07Ah,06Fh ; jp 0x486fb9
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 1
db 075h,05Ch ; jne 0x486fb9
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 010h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 041h
db 07Ah,049h ; jp 0x486fb9
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 075h,036h ; jne 0x486fb9
loc_486f83:
lea eax, [ebp - 0ECh]
cmp eax, 017h
db 077h,02Bh ; ja 0x486fb9
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x4870d8]
dd offset loc_4870d8
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4870c8]
dd offset loc_4870c8
loc_486f9c:
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_486fb9
jmp short loc_486fb4
loc_486fa9:
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_486fb9
loc_486fb4:
mov byte ptr [esp + 020h], 1
loc_486fb9:
mov ecx, dword ptr [esp + 020h]
push ecx
mov ecx, dword ptr [esp + 030h]
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test edi, edi
pop edi
pop esi
pop ebp
pop ebx
je near ptr loc_487057
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
mov al, byte ptr [esp + 030h]
test al, al
fadd dword ptr [esp + 8]
je short loc_48701a
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [ecx + 014h]
push edx
sub esp, 010h
fstp dword ptr [esp + 0Ch]
add eax, ecx
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp]
push eax
jmp short loc_48704f
loc_48701a:
mov edx, dword ptr [ecx + 014h]
push 0C2C80000h
sub esp, 010h
fstp dword ptr [esp + 0Ch]
add edx, ecx
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp]
push edx
loc_48704f:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_487057:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_4870a2
mov al, byte ptr [esp + 030h]
test al, al
jne short loc_4870a2
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
sub esp, 010h
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp]
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_4870a2:
add esp, 02Ch
ret 4
loc_4870a8:
dd offset loc_486e41
dd offset loc_486e54
loc_4870b0:
db 00h,00h,00h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,00h,00h,00h,08Dh,049h,00h
loc_4870c8:
dd offset loc_486fb4
dd offset loc_486f9c
dd offset loc_486fa9
dd offset loc_486fb9
loc_4870d8:
db 00h,01h,02h,00h,01h,02h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,00h,01h,02h,00h,01h,02h
.text ends
end
