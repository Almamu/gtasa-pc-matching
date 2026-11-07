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
extern _ZN6CPools14ms_pObjectPoolE:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public sub_487d10
public loc_487d27
public loc_487d53
public loc_487d59
public loc_487d5b
public loc_487da3
public loc_487db1
public loc_487dbd
public loc_487dc0
public loc_487e5a
public loc_487e91
public loc_487e9d
public loc_487ee9
public loc_487f13
public loc_487f1b
public loc_487f57
.text segment byte public use32 'CODE'
sub_487d10:
mov eax, dword ptr [esp + 4]
sub esp, 028h
cmp eax, 04E6h
push ebx
push esi
push edi
mov esi, ecx
je short loc_487d53
xor bl, bl
push 6
loc_487d27:
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov edi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + edi*1], cl
jne short loc_487d59
mov ecx, dword ptr [edx]
imul eax, eax, 019Ch
add eax, ecx
jmp short loc_487d5b
loc_487d53:
mov bl, 1
push 8
jmp short loc_487d27
loc_487d59:
xor eax, eax
loc_487d5b:
test bl, bl
mov ecx, dword ptr ds:[unk_a43c7c]
mov edx, dword ptr ds:[unk_a43c80]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 0Ch], edx
mov edx, dword ptr ds:[unk_a43c88]
je short loc_487da3
mov edi, dword ptr ds:[unk_a43c94]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 024h], edx
jmp short loc_487db1
loc_487da3:
mov edi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 038h], edx
loc_487db1:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_487dbd
lea eax, [ecx + 030h]
jmp short loc_487dc0
loc_487dbd:
add eax, 4
loc_487dc0:
test bl, bl
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 010h]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 018h]
mov dword ptr [esp + 028h], ecx
fld dword ptr [esp + 028h]
mov dword ptr [esp + 030h], eax
fcomp dword ptr [esp + 018h]
mov dword ptr [esp + 02Ch], edx
mov byte ptr [esp + 01Ch], 0
fnstsw ax
je short loc_487e5a
test ah, 1
jne near ptr loc_487e9d
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 1
jne near ptr loc_487e9d
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 038h]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 041h
jp short loc_487e9d
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 1
jne short loc_487e9d
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 024h]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 041h
jp short loc_487e9d
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 020h]
fcomp dword ptr [esp + 030h]
jmp short loc_487e91
loc_487e5a:
test ah, 1
jne short loc_487e9d
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 1
jne short loc_487e9d
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 038h]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 041h
jp short loc_487e9d
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 02Ch]
loc_487e91:
fnstsw ax
test ah, 1
jne short loc_487e9d
mov byte ptr [esp + 01Ch], 1
loc_487e9d:
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test edi, edi
mov edi, dword ptr [esp + 018h]
je short loc_487f1b
test bl, bl
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 0Ch]
je short loc_487ee9
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esi + 014h]
push edx
sub esp, 0Ch
fstp dword ptr [esp + 8]
add eax, esi
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp]
push edi
push eax
jmp short loc_487f13
loc_487ee9:
mov ecx, dword ptr [esi + 014h]
push 0C2C80000h
sub esp, 0Ch
fstp dword ptr [esp + 8]
add ecx, esi
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp]
push edi
push ecx
loc_487f13:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_487f1b:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_487f57
test bl, bl
jne short loc_487f57
fld dword ptr [esp + 038h]
sub esp, 0Ch
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 044h]
fstp dword ptr [esp]
push edi
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_487f57:
pop edi
pop esi
pop ebx
add esp, 028h
ret 4
.text ends
end
