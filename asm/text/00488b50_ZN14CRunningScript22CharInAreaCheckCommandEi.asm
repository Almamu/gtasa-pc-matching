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
extern unk_858b8c:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public _ZN14CRunningScript22CharInAreaCheckCommandEi
public loc_488b79
public loc_488b80
public loc_488bac
public loc_488bb5
public loc_488bb7
public loc_488bd8
public loc_488bdd
public loc_488be9
public loc_488bec
public loc_488c19
public loc_488c2c
public loc_488c8c
public loc_488c94
public loc_488cad
public loc_488ccc
public loc_488ceb
public loc_488d6e
public loc_488da8
public loc_488dd4
public loc_488de1
public loc_488def
public loc_488e01
public loc_488e0c
public loc_488e11
public loc_488e5b
public loc_488e6a
public loc_488e72
public loc_488e8f
public loc_488e9c
public loc_488ea4
public loc_488eac
.text segment byte public use32 'CODE'
_ZN14CRunningScript22CharInAreaCheckCommandEi:
sub esp, 02Ch
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 03Ch]
xor bl, bl
cmp esi, 0A4h
push edi
mov dword ptr [esp + 02Ch], ecx
je short loc_488bac
cmp esi, 01A5h
jle short loc_488b79
cmp esi, 01AAh
jle short loc_488bac
loc_488b79:
mov byte ptr [esp + 040h], 0
push 6
loc_488b80:
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + edi*1], cl
jne short loc_488bb5
mov ecx, dword ptr [edx]
imul eax, eax, 07C4h
add eax, ecx
mov edi, eax
jmp short loc_488bb7
loc_488bac:
mov byte ptr [esp + 040h], 1
push 8
jmp short loc_488b80
loc_488bb5:
xor edi, edi
loc_488bb7:
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_488bdd
mov eax, dword ptr [edi + 058Ch]
test eax, eax
je short loc_488bdd
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_488bd8
lea eax, [ecx + 030h]
jmp short loc_488bec
loc_488bd8:
add eax, 4
jmp short loc_488bec
loc_488bdd:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_488be9
add eax, 030h
jmp short loc_488bec
loc_488be9:
lea eax, [edi + 4]
loc_488bec:
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
lea eax, [esi - 01A3h]
cmp eax, 7
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
db 077h,021h ; ja 0x488c2c
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x488ea4]
dd offset loc_488ea4
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x488e9c]
dd offset loc_488e9c
loc_488c19:
push edi
call near ptr _ZN11CTheScripts12IsPedStoppedEP4CPed
add esp, 4
test al, al
jne short loc_488c2c
mov byte ptr [esp + 020h], al
mov bl, 1
loc_488c2c:
mov cl, byte ptr [esp + 040h]
test cl, cl
mov edx, dword ptr ds:[unk_a43c7c]
mov eax, dword ptr ds:[unk_a43c80]
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], eax
je short loc_488c94
mov eax, dword ptr ds:[unk_a43c88]
mov edx, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 028h]
mov edx, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 024h], eax
fcomp dword ptr [esp + 024h]
mov dword ptr [esp + 014h], edx
fnstsw ax
test ah, 041h
jne short loc_488c8c
fld dword ptr [esp + 028h]
mov edx, dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 028h], edx
loc_488c8c:
mov ebp, dword ptr ds:[unk_a43c94]
jmp short loc_488cad
loc_488c94:
mov eax, dword ptr ds:[unk_a43c84]
mov edx, dword ptr ds:[unk_a43c88]
mov ebp, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], edx
loc_488cad:
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_488ccc
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 018h], eax
loc_488ccc:
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_488ceb
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 01Ch], edx
loc_488ceb:
test bl, bl
db 0Fh,085h,01Eh,01h,00h,00h ; jne 0x488e11
test cl, cl
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 018h]
mov byte ptr [esp + 020h], bl
fnstsw ax
je short loc_488d6e
test ah, 1
db 0Fh,085h,03h,01h,00h,00h ; jne 0x488e11
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0F0h,00h,00h,00h ; jp 0x488e11
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
db 0Fh,085h,0DDh,00h,00h,00h ; jne 0x488e11
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0CAh,00h,00h,00h ; jp 0x488e11
fld dword ptr [esp + 038h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 1
db 0Fh,085h,0B7h,00h,00h,00h ; jne 0x488e11
fld dword ptr [esp + 038h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jnp short loc_488da8
db 0E9h,0A3h,00h,00h,00h ; jmp 0x488e11
loc_488d6e:
test ah, 1
db 0Fh,085h,09Ah,00h,00h,00h ; jne 0x488e11
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,087h,00h,00h,00h ; jp 0x488e11
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
db 075h,078h ; jne 0x488e11
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
db 07Ah,069h ; jp 0x488e11
loc_488da8:
cmp esi, 01A5h
jg short loc_488def
db 074h,04Fh ; je 0x488e01
cmp esi, 01A2h
jg short loc_488de1
db 074h,045h ; je 0x488e01
cmp esi, 0A3h
db 07Ch,04Dh ; jl 0x488e11
cmp esi, 0A4h
db 07Eh,040h ; jle 0x488e0c
cmp esi, 01A1h
db 075h,03Dh ; jne 0x488e11
loc_488dd4:
mov eax, dword ptr [edi + 046Ch]
test ah, 1
db 075h,032h ; jne 0x488e11
db 0EBh,02Bh ; jmp 0x488e0c
loc_488de1:
mov eax, esi
sub eax, 01A3h
db 074h,022h ; je 0x488e0c
dec eax
je short loc_488dd4
db 0EBh,022h ; jmp 0x488e11
loc_488def:
lea eax, [esi - 01A6h]
cmp eax, 4
db 077h,017h ; ja 0x488e11
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x488eac]
dd offset loc_488eac
loc_488e01:
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_488e11
loc_488e0c:
mov byte ptr [esp + 020h], 1
loc_488e11:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 02Ch]
push eax
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
mov esi, dword ptr [esp + 018h]
mov edi, dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 014h]
test ebp, ebp
mov ebp, dword ptr [esp + 010h]
je short loc_488e72
mov al, byte ptr [esp + 040h]
test al, al
mov eax, ecx
je short loc_488e5b
fld dword ptr [esp + 024h]
push ecx
fadd dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 014h]
add ecx, eax
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push ebx
push ebp
push edi
push esi
push ecx
jmp short loc_488e6a
loc_488e5b:
mov edx, dword ptr [eax + 014h]
push 0C2C80000h
push ebx
push ebp
push edi
push esi
add edx, eax
push edx
loc_488e6a:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_488e72:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_488e8f
mov al, byte ptr [esp + 040h]
test al, al
jne short loc_488e8f
push ebx
push ebp
push edi
push esi
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_488e8f:
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_488e9c:
dd offset loc_488c19
dd offset loc_488c2c
loc_488ea4:
db 00h,00h,00h,01h,01h,00h,00h,00h
loc_488eac:
dd offset loc_488dd4
dd offset loc_488e01
dd offset loc_488e0c
dd offset loc_488dd4
dd offset loc_488e01
.text ends
end
