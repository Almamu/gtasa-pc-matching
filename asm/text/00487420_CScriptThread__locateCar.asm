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
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
public _ZN14CRunningScript20LocateCharCarCommandEi
public loc_487443
public loc_48744a
public loc_487478
public loc_48747a
public loc_4874a0
public loc_4874a2
public loc_4874c6
public loc_4874cb
public loc_4874d7
public loc_4874da
public loc_4874fa
public loc_4874fd
public loc_48753e
public loc_487544
public loc_4875d9
public loc_487617
public loc_48762c
public loc_487632
public loc_487636
public loc_48763b
public loc_487688
public loc_4876b2
public loc_4876ba
public loc_4876fa
public loc_487704
.text segment byte public use32 'CODE'
_ZN14CRunningScript20LocateCharCarCommandEi:
mov eax, dword ptr [esp + 4]
sub esp, 030h
cmp eax, 0205h
push ebx
push ebp
push esi
mov ebx, ecx
jl short loc_487443
cmp eax, 0207h
jg short loc_487443
mov byte ptr [esp + 0Fh], 1
push 6
jmp short loc_48744a
loc_487443:
mov byte ptr [esp + 0Fh], 0
push 5
loc_48744a:
mov ecx, ebx
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov esi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + esi*1], cl
jne short loc_487478
mov ecx, dword ptr [edx]
imul eax, eax, 07C4h
add eax, ecx
mov ecx, eax
jmp short loc_48747a
loc_487478:
xor ecx, ecx
loc_48747a:
mov edx, dword ptr ds:[unk_a43c7c]
mov esi, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov eax, edx
push edi
mov edi, dword ptr [esi + 4]
sar eax, 8
cmp byte ptr [eax + edi*1], dl
jne short loc_4874a0
mov edx, dword ptr [esi]
imul eax, eax, 0A18h
add eax, edx
jmp short loc_4874a2
loc_4874a0:
xor eax, eax
loc_4874a2:
mov edi, dword ptr [ecx + 046Ch]
shr edi, 8
and edi, 1
je short loc_4874cb
mov edx, dword ptr [ecx + 058Ch]
test edx, edx
je short loc_4874cb
mov ecx, dword ptr [edx + 014h]
test ecx, ecx
je short loc_4874c6
add ecx, 030h
jmp short loc_4874da
loc_4874c6:
lea ecx, [edx + 4]
jmp short loc_4874da
loc_4874cb:
mov edx, dword ptr [ecx + 014h]
test edx, edx
je short loc_4874d7
lea ecx, [edx + 030h]
jmp short loc_4874da
loc_4874d7:
add ecx, 4
loc_4874da:
mov edx, dword ptr [ecx]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov dword ptr [esp + 038h], edx
je short loc_4874fa
lea eax, [ecx + 030h]
jmp short loc_4874fd
loc_4874fa:
add eax, 4
loc_4874fd:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov ebp, dword ptr [eax + 8]
mov eax, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 014h], eax
mov al, byte ptr [esp + 013h]
test al, al
mov dword ptr [esp + 028h], edx
mov edx, dword ptr ds:[unk_a43c80]
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], ebp
mov dword ptr [esp + 018h], edx
je short loc_48753e
mov ecx, dword ptr ds:[unk_a43c88]
mov esi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 024h], ecx
jmp short loc_487544
loc_48753e:
mov esi, dword ptr ds:[unk_a43c88]
loc_487544:
fld dword ptr [esp + 028h]
test al, al
fsub dword ptr [esp + 018h]
mov byte ptr [esp + 01Ch], 0
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 020h]
fnstsw ax
je short loc_4875d9
test ah, 1
db 0Fh,085h,0CFh,00h,00h,00h ; jne 0x48763b
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 0Fh,085h,0B8h,00h,00h,00h ; jne 0x48763b
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0A1h,00h,00h,00h ; jp 0x48763b
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 0Fh,085h,08Ah,00h,00h,00h ; jne 0x48763b
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
db 07Ah,077h ; jp 0x48763b
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 1
je short loc_487617
db 0EBh,062h ; jmp 0x48763b
loc_4875d9:
test ah, 1
db 075h,05Dh ; jne 0x48763b
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 075h,04Ah ; jne 0x48763b
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 07Ah,037h ; jp 0x48763b
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 075h,024h ; jne 0x48763b
loc_487617:
mov eax, dword ptr [esp + 044h]
add eax, 0FFFFFDFEh
cmp eax, 5
db 077h,016h ; ja 0x48763b
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x487704]
dd offset loc_487704
loc_48762c:
test edi, edi
jne short loc_48763b
jmp short loc_487636
loc_487632:
test edi, edi
je short loc_48763b
loc_487636:
mov byte ptr [esp + 01Ch], 1
loc_48763b:
mov edx, dword ptr [esp + 01Ch]
push edx
mov ecx, ebx
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test esi, esi
mov esi, dword ptr [esp + 020h]
pop edi
je short loc_4876ba
fld dword ptr [esp + 028h]
mov al, byte ptr [esp + 0Fh]
test al, al
fadd dword ptr [esp + 010h]
je short loc_487688
mov eax, dword ptr [ebx + 014h]
push ebp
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
jmp short loc_4876b2
loc_487688:
mov ecx, dword ptr [ebx + 014h]
push 0C2C80000h
sub esp, 0Ch
fstp dword ptr [esp + 8]
add ecx, ebx
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp]
push esi
push ecx
loc_4876b2:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_4876ba:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_4876fa
mov al, byte ptr [esp + 0Fh]
test al, al
jne short loc_4876fa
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
loc_4876fa:
pop esi
pop ebp
pop ebx
add esp, 030h
ret 4
nop
loc_487704:
dd offset loc_487636
dd offset loc_48762c
dd offset loc_487632
dd offset loc_487636
dd offset loc_48762c
dd offset loc_487632
nop
nop
nop
nop
.text ends
end
