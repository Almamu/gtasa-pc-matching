.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTheScripts__IsVehicleStopped:near
extern ScriptParams:byte
extern _ZN11CTheScripts15DrawDebugSquareEffff:near
extern _ZN11CTheScripts22HighlightImportantAreaEjfffff:near
extern _ZN11CTheScripts7DbgFlagE:byte
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript17UpdateCompareFlagEh:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern unk_858b8c:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public sub_488ec0
public loc_488ee5
public loc_488f13
public loc_488f1c
public loc_488f1e
public loc_488f41
public loc_488f9f
public loc_488fa7
public loc_488fba
public loc_488fd9
public loc_488ff8
public loc_48900c
public loc_48900f
public loc_489081
public loc_4890ac
public loc_4890b8
public loc_4890fe
public loc_489111
public loc_489119
public loc_48913a
.text segment byte public use32 'CODE'
sub_488ec0:
sub esp, 028h
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 03Ch]
xor bl, bl
cmp edi, 0B1h
mov esi, ecx
je short loc_488f13
cmp edi, 01ACh
je short loc_488f13
mov byte ptr [esp + 03Ch], bl
push 6
loc_488ee5:
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebp, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + ebp*1], cl
jne short loc_488f1c
mov ecx, dword ptr [edx]
imul eax, eax, 0A18h
add eax, ecx
mov ecx, eax
jmp short loc_488f1e
loc_488f13:
mov byte ptr [esp + 03Ch], 1
push 8
jmp short loc_488ee5
loc_488f1c:
xor ecx, ecx
loc_488f1e:
cmp edi, 01ABh
jl short loc_488f41
cmp edi, 01ACh
jg short loc_488f41
push ecx
call near ptr CTheScripts__IsVehicleStopped
add esp, 4
test al, al
jne short loc_488f41
mov byte ptr [esp + 028h], al
mov bl, 1
loc_488f41:
mov edx, dword ptr ds:[unk_a43c80]
mov eax, dword ptr ds:[unk_a43c7c]
mov dword ptr [esp + 01Ch], edx
mov dl, byte ptr [esp + 03Ch]
test dl, dl
mov dword ptr [esp + 018h], eax
mov eax, dword ptr ds:[unk_a43c84]
je short loc_488fa7
mov dword ptr [esp + 024h], eax
mov eax, dword ptr ds:[unk_a43c88]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 020h], eax
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_488f9f
fld dword ptr [esp + 024h]
mov eax, dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], eax
loc_488f9f:
mov edi, dword ptr ds:[unk_a43c94]
jmp short loc_488fba
loc_488fa7:
mov edi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr ds:[unk_a43c88]
mov dword ptr [esp + 010h], eax
loc_488fba:
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_488fd9
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 018h], eax
loc_488fd9:
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_488ff8
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], eax
loc_488ff8:
test bl, bl
jne near ptr loc_4890b8
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_48900c
add eax, 030h
jmp short loc_48900f
loc_48900c:
lea eax, [ecx + 4]
loc_48900f:
test dl, dl
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 4]
fcomp dword ptr [esp + 018h]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 030h], ecx
mov byte ptr [esp + 028h], 0
fnstsw ax
je short loc_489081
test ah, 1
jne short loc_4890b8
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jp short loc_4890b8
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
jne short loc_4890b8
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_4890b8
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 1
jne short loc_4890b8
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 020h]
jmp short loc_4890ac
loc_489081:
test ah, 1
jne short loc_4890b8
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jp short loc_4890b8
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 1
jne short loc_4890b8
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 010h]
loc_4890ac:
fnstsw ax
test ah, 041h
jp short loc_4890b8
mov byte ptr [esp + 028h], 1
loc_4890b8:
mov ecx, dword ptr [esp + 028h]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
mov ebp, dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 014h]
test edi, edi
mov edi, dword ptr [esp + 018h]
je short loc_489119
mov al, byte ptr [esp + 03Ch]
test al, al
je short loc_4890fe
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
jmp short loc_489111
loc_4890fe:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 014h]
push 0C2C80000h
push ecx
push ebx
push ebp
push edi
add edx, esi
push edx
loc_489111:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_489119:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_48913a
mov al, byte ptr [esp + 03Ch]
test al, al
jne short loc_48913a
mov eax, dword ptr [esp + 010h]
push eax
push ebx
push ebp
push edi
call near ptr _ZN11CTheScripts15DrawDebugSquareEffff
add esp, 010h
loc_48913a:
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
