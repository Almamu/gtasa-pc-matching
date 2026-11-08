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
extern _ZN6CPools14ms_pObjectPoolE:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
public sub_487720
public loc_487743
public loc_48774a
public loc_487778
public loc_48777a
public loc_4877a0
public loc_4877a2
public loc_4877c6
public loc_4877cb
public loc_4877d7
public loc_4877da
public loc_4877fa
public loc_4877fd
public loc_48783e
public loc_487844
public loc_4878d9
public loc_487917
public loc_48792c
public loc_487932
public loc_487936
public loc_48793b
public loc_487988
public loc_4879b2
public loc_4879ba
public loc_4879fa
public loc_487a04
.text segment byte public use32 'CODE'
sub_487720:
mov eax, dword ptr [esp + 4]
sub esp, 030h
cmp eax, 0474h
push ebx
push ebp
push esi
mov ebx, ecx
jl short loc_487743
cmp eax, 0476h
jg short loc_487743
mov byte ptr [esp + 0Fh], 1
push 6
jmp short loc_48774a
loc_487743:
mov byte ptr [esp + 0Fh], 0
push 5
loc_48774a:
mov ecx, ebx
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov esi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + esi*1], cl
jne short loc_487778
mov ecx, dword ptr [edx]
imul eax, eax, 07C4h
add eax, ecx
mov ecx, eax
jmp short loc_48777a
loc_487778:
xor ecx, ecx
loc_48777a:
mov edx, dword ptr ds:[unk_a43c7c]
mov esi, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov eax, edx
push edi
mov edi, dword ptr [esi + 4]
sar eax, 8
cmp byte ptr [eax + edi*1], dl
jne short loc_4877a0
mov edx, dword ptr [esi]
imul eax, eax, 019Ch
add eax, edx
jmp short loc_4877a2
loc_4877a0:
xor eax, eax
loc_4877a2:
mov edi, dword ptr [ecx + 046Ch]
shr edi, 8
and edi, 1
je short loc_4877cb
mov edx, dword ptr [ecx + 058Ch]
test edx, edx
je short loc_4877cb
mov ecx, dword ptr [edx + 014h]
test ecx, ecx
je short loc_4877c6
add ecx, 030h
jmp short loc_4877da
loc_4877c6:
lea ecx, [edx + 4]
jmp short loc_4877da
loc_4877cb:
mov edx, dword ptr [ecx + 014h]
test edx, edx
je short loc_4877d7
lea ecx, [edx + 030h]
jmp short loc_4877da
loc_4877d7:
add ecx, 4
loc_4877da:
mov edx, dword ptr [ecx]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov dword ptr [esp + 038h], edx
je short loc_4877fa
lea eax, [ecx + 030h]
jmp short loc_4877fd
loc_4877fa:
add eax, 4
loc_4877fd:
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
je short loc_48783e
mov ecx, dword ptr ds:[unk_a43c88]
mov esi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 024h], ecx
jmp short loc_487844
loc_48783e:
mov esi, dword ptr ds:[unk_a43c88]
loc_487844:
fld dword ptr [esp + 028h]
test al, al
fsub dword ptr [esp + 018h]
mov byte ptr [esp + 01Ch], 0
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 020h]
fnstsw ax
je short loc_4878d9
test ah, 1
db 0Fh,085h,0CFh,00h,00h,00h ; jne 0x48793b
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 0Fh,085h,0B8h,00h,00h,00h ; jne 0x48793b
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0A1h,00h,00h,00h ; jp 0x48793b
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 0Fh,085h,08Ah,00h,00h,00h ; jne 0x48793b
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
db 07Ah,077h ; jp 0x48793b
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 1
je short loc_487917
db 0EBh,062h ; jmp 0x48793b
loc_4878d9:
test ah, 1
db 075h,05Dh ; jne 0x48793b
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 034h]
fnstsw ax
test ah, 1
db 075h,04Ah ; jne 0x48793b
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
db 07Ah,037h ; jp 0x48793b
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 1
db 075h,024h ; jne 0x48793b
loc_487917:
mov eax, dword ptr [esp + 044h]
add eax, 0FFFFFB8Fh
cmp eax, 5
db 077h,016h ; ja 0x48793b
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x487a04]
dd offset loc_487a04
loc_48792c:
test edi, edi
jne short loc_48793b
jmp short loc_487936
loc_487932:
test edi, edi
je short loc_48793b
loc_487936:
mov byte ptr [esp + 01Ch], 1
loc_48793b:
mov edx, dword ptr [esp + 01Ch]
push edx
mov ecx, ebx
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test esi, esi
mov esi, dword ptr [esp + 020h]
pop edi
je short loc_4879ba
fld dword ptr [esp + 028h]
mov al, byte ptr [esp + 0Fh]
test al, al
fadd dword ptr [esp + 010h]
je short loc_487988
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
jmp short loc_4879b2
loc_487988:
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
loc_4879b2:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_4879ba:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_4879fa
mov al, byte ptr [esp + 0Fh]
test al, al
jne short loc_4879fa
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
loc_4879fa:
pop esi
pop ebp
pop ebx
add esp, 030h
ret 4
nop
loc_487a04:
dd offset loc_487936
dd offset loc_48792c
dd offset loc_487932
dd offset loc_487936
dd offset loc_48792c
dd offset loc_487932
nop
nop
nop
nop
.text ends
end
