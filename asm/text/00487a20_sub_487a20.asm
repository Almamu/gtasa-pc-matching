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
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer15ms_fOldTimeStepE:byte
extern unk_858c58:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public sub_487a20
public loc_487a47
public loc_487a4e
public loc_487a7e
public loc_487a80
public loc_487a8e
public loc_487aaf
public loc_487ab5
public loc_487ad3
public loc_487b1a
public loc_487b2d
public loc_487b41
public loc_487b44
public loc_487bd6
public loc_487c0d
public loc_487c19
public loc_487c74
public loc_487ca9
public loc_487cb1
public loc_487cff
.text segment byte public use32 'CODE'
sub_487a20:
sub esp, 028h
push ebx
push esi
mov esi, dword ptr [esp + 034h]
xor bl, bl
cmp esi, 01AFh
push edi
mov edi, ecx
jl short loc_487a47
cmp esi, 01B0h
jg short loc_487a47
mov byte ptr [esp + 038h], 1
push 8
jmp short loc_487a4e
loc_487a47:
mov byte ptr [esp + 038h], 0
push 6
loc_487a4e:
mov ecx, edi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push ebp
mov ebp, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [eax + ebp*1], cl
pop ebp
jne short loc_487a7e
mov ecx, dword ptr [edx]
imul eax, eax, 0A18h
add eax, ecx
mov ecx, eax
jmp short loc_487a80
loc_487a7e:
xor ecx, ecx
loc_487a80:
mov eax, esi
sub eax, 01AEh
je short loc_487a8e
sub eax, 2
jne short loc_487ad3
loc_487a8e:
fld dword ptr [ecx + 0D4h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fcomp dword ptr ds:[_ZN6CTimer15ms_fOldTimeStepE]
fnstsw ax
test ah, 5
jp short loc_487aaf
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
jmp short loc_487ab5
loc_487aaf:
fld dword ptr ds:[_ZN6CTimer15ms_fOldTimeStepE]
loc_487ab5:
fld dword ptr ds:[unk_858c58]
fmul st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jnp short loc_487ad3
mov byte ptr [esp + 01Ch], 0
mov bl, 1
loc_487ad3:
mov edx, dword ptr ds:[unk_a43c80]
mov eax, dword ptr ds:[unk_a43c7c]
mov dword ptr [esp + 014h], edx
mov dl, byte ptr [esp + 038h]
test dl, dl
mov dword ptr [esp + 018h], eax
mov eax, dword ptr ds:[unk_a43c84]
je short loc_487b1a
mov esi, dword ptr ds:[unk_a43c94]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr ds:[unk_a43c88]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 0Ch], eax
mov eax, dword ptr ds:[unk_a43c90]
mov dword ptr [esp + 024h], eax
jmp short loc_487b2d
loc_487b1a:
mov esi, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[unk_a43c88]
mov dword ptr [esp + 0Ch], eax
loc_487b2d:
test bl, bl
jne near ptr loc_487c19
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_487b41
add eax, 030h
jmp short loc_487b44
loc_487b41:
lea eax, [ecx + 4]
loc_487b44:
test dl, dl
fld dword ptr [esp + 018h]
mov ecx, dword ptr [eax]
fsub dword ptr [esp + 010h]
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [eax + 4]
fcomp dword ptr [esp + 028h]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 02Ch], ecx
mov byte ptr [esp + 01Ch], 0
fnstsw ax
je short loc_487bd6
test ah, 041h
jp near ptr loc_487c19
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 1
jne near ptr loc_487c19
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 041h
jp short loc_487c19
fld dword ptr [esp + 0Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 1
jne short loc_487c19
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 024h]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 041h
jp short loc_487c19
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 020h]
fcomp dword ptr [esp + 030h]
jmp short loc_487c0d
loc_487bd6:
test ah, 041h
jp short loc_487c19
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 018h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 1
jne short loc_487c19
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 041h
jp short loc_487c19
fld dword ptr [esp + 0Ch]
fadd dword ptr [esp + 014h]
fcomp dword ptr [esp + 02Ch]
loc_487c0d:
fnstsw ax
test ah, 1
jne short loc_487c19
mov byte ptr [esp + 01Ch], 1
loc_487c19:
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov ecx, edi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
test esi, esi
je near ptr loc_487cb1
fld dword ptr [esp + 0Ch]
mov al, byte ptr [esp + 038h]
test al, al
fadd dword ptr [esp + 014h]
je short loc_487c74
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [edi + 014h]
push edx
sub esp, 010h
fstp dword ptr [esp + 0Ch]
add eax, edi
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp]
push eax
jmp short loc_487ca9
loc_487c74:
mov ecx, dword ptr [edi + 014h]
push 0C2C80000h
sub esp, 010h
fstp dword ptr [esp + 0Ch]
add ecx, edi
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp]
push ecx
loc_487ca9:
call near ptr _ZN11CTheScripts22HighlightImportantAreaEjfffff
add esp, 018h
loc_487cb1:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
pop edi
pop esi
pop ebx
je short loc_487cff
mov al, byte ptr [esp + 02Ch]
test al, al
jne short loc_487cff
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
loc_487cff:
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
