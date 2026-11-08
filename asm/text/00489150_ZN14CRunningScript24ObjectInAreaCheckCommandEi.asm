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
extern unk_858b8c:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public _ZN14CRunningScript24ObjectInAreaCheckCommandEi
public loc_489171
public loc_489198
public loc_4891ac
public loc_4891ae
public loc_489208
public loc_489210
public loc_489229
public loc_489248
public loc_489267
public loc_489273
public loc_489276
public loc_4892e8
public loc_489313
public loc_48931f
public loc_489365
public loc_489378
public loc_489380
public loc_4893a1
.text segment byte public use32 'CODE'
_ZN14CRunningScript24ObjectInAreaCheckCommandEi:
mov eax, dword ptr [esp + 4]
sub esp, 028h
cmp eax, 04EAh
push ebx
push ebp
push esi
push edi
mov esi, ecx
je short loc_489198
xor bl, bl
push 6
mov byte ptr [esp + 040h], bl
call near ptr _ZN14CRunningScript17CollectParametersEs
loc_489171:
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov edi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + edi*1], cl
jne short loc_4891ac
mov ecx, dword ptr [edx]
imul eax, eax, 019Ch
add eax, ecx
mov ecx, eax
jmp short loc_4891ae
loc_489198:
push 8
mov ecx, esi
mov byte ptr [esp + 040h], 1
call near ptr _ZN14CRunningScript17CollectParametersEs
mov bl, byte ptr [esp + 03Ch]
jmp short loc_489171
loc_4891ac:
xor ecx, ecx
loc_4891ae:
test bl, bl
mov eax, dword ptr ds:[unk_a43c7c]
mov edx, dword ptr ds:[unk_a43c80]
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], edx
je short loc_489210
mov edx, dword ptr ds:[unk_a43c88]
mov eax, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 024h], eax
fld dword ptr [esp + 024h]
mov eax, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 020h], edx
fcomp dword ptr [esp + 020h]
mov dword ptr [esp + 010h], eax
fnstsw ax
test ah, 041h
jne short loc_489208
fld dword ptr [esp + 024h]
mov eax, edx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], eax
loc_489208:
mov edi, dword ptr ds:[unk_a43c94]
jmp short loc_489229
loc_489210:
mov edx, dword ptr ds:[unk_a43c84]
mov eax, dword ptr ds:[unk_a43c88]
mov edi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 010h], eax
loc_489229:
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_489248
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 018h], edx
loc_489248:
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_489267
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], eax
loc_489267:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_489273
add eax, 030h
jmp short loc_489276
loc_489273:
lea eax, [ecx + 4]
loc_489276:
test bl, bl
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], ecx
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 018h]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 030h], edx
mov byte ptr [esp + 028h], 0
fnstsw ax
je short loc_4892e8
test ah, 1
jne short loc_48931f
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jp short loc_48931f
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
jne short loc_48931f
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_48931f
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 1
jne short loc_48931f
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 020h]
jmp short loc_489313
loc_4892e8:
test ah, 1
jne short loc_48931f
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jp short loc_48931f
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
jne short loc_48931f
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
loc_489313:
fnstsw ax
test ah, 041h
jp short loc_48931f
mov byte ptr [esp + 028h], 1
loc_48931f:
mov ecx, dword ptr [esp + 028h]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
mov ebp, dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 014h]
test edi, edi
mov edi, dword ptr [esp + 018h]
je short loc_489380
mov al, byte ptr [esp + 03Ch]
test al, al
je short loc_489365
fld dword ptr [esp + 020h]
mov edx, dword ptr [esp + 010h]
fadd dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
push ecx
add eax, esi
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push edx
push ebx
push ebp
push edi
push eax
jmp short loc_489378
loc_489365:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 014h]
push 0C2C80000h
push ecx
push ebx
push ebp
push edi
add edx, esi
push edx
loc_489378:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_489380:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_4893a1
mov al, byte ptr [esp + 03Ch]
test al, al
jne short loc_4893a1
mov eax, dword ptr [esp + 010h]
push eax
push ebx
push ebp
push edi
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_4893a1:
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
