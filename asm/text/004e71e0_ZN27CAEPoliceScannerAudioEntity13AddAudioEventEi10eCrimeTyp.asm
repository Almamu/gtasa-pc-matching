.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb:near
extern _Z13FindPlayerPedi:near
extern _Z16FindPlayerWantedi:near
extern _ZN15CAEAudioUtility22GetRandomNumberInRangeEii:near
extern _ZN27CAEPoliceScannerAudioEntity25PlayPoliceScannerDialogueEP12tScannerSlotS1_:near
extern _ZN8CVehicle13GetRemapIndexEv:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern aAldea:byte
extern unk_858b8c:byte
extern unk_858c84:byte
extern unk_8c8160:byte
extern unk_8c8168:byte
extern unk_8c819c:byte
extern unk_8c87a8:byte
extern unk_8c8930:byte
extern unk_8c89f8:byte
extern unk_8c8a54:byte
extern unk_8c8a88:byte
public _ZN27CAEPoliceScannerAudioEntity13AddAudioEventEi10eCrimeTypeRK7CVector
public loc_4e72d1
public loc_4e72ee
public loc_4e7301
public loc_4e738f
public loc_4e73aa
public loc_4e73b1
public loc_4e73cb
public loc_4e73e5
public loc_4e73f0
public loc_4e73f5
public loc_4e7410
public loc_4e7433
public loc_4e74c4
public loc_4e74cb
public loc_4e74e9
public loc_4e750c
public loc_4e7513
public loc_4e7529
public loc_4e7541
public loc_4e7557
public loc_4e756d
public loc_4e757e
public loc_4e7580
.text segment byte public use32 'CODE'
_ZN27CAEPoliceScannerAudioEntity13AddAudioEventEi10eCrimeTypeRK7CVector:
sub esp, 030h
mov eax, dword ptr [esp + 034h]
push ebx
push ebp
or ebp, 0FFFFFFFFh
xor bl, bl
cmp eax, 0A4h
mov dword ptr [esp + 0Ch], ecx
mov dword ptr [esp + 8], 0
mov word ptr [esp + 024h], bp
mov word ptr [esp + 026h], bp
mov word ptr [esp + 028h], bp
mov word ptr [esp + 02Ah], bp
mov word ptr [esp + 02Ch], bp
mov word ptr [esp + 02Eh], bp
mov word ptr [esp + 030h], bp
mov word ptr [esp + 032h], bp
mov word ptr [esp + 034h], bp
mov word ptr [esp + 036h], bp
mov word ptr [esp + 010h], bp
mov word ptr [esp + 012h], bp
mov word ptr [esp + 014h], bp
mov word ptr [esp + 016h], bp
mov word ptr [esp + 018h], bp
mov word ptr [esp + 01Ah], bp
mov word ptr [esp + 01Ch], bp
mov word ptr [esp + 01Eh], bp
mov word ptr [esp + 020h], bp
mov word ptr [esp + 022h], bp
jne near ptr loc_4e7580
push esi
mov esi, dword ptr [esp + 044h]
cmp esi, 1
push edi
jle near ptr loc_4e757e
cmp esi, 017h
jge near ptr loc_4e757e
push 3
push 0
mov word ptr [esp + 034h], 096h
call near ptr _ZN15CAEAudioUtility22GetRandomNumberInRangeEii
mov ax, word ptr [eax*2 + unk_8c8160]
mov cx, word ptr [esi*2 + unk_8c8168]
mov edi, dword ptr [esp + 054h]
push 1
push edi
mov word ptr [esp + 03Eh], ax
mov word ptr [esp + 040h], 097h
mov word ptr [esp + 042h], cx
call near ptr _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb
add esp, 010h
test eax, eax
je near ptr loc_4e757e
mov edx, dword ptr [eax + 8]
mov esi, dword ptr [eax + 0Ch]
xor ecx, ecx
loc_4e72d1:
cmp edx, dword ptr [ecx*8 + aAldea]
jne short loc_4e72ee
cmp esi, dword ptr [ecx*8 + unk_8c819c]
jne short loc_4e72ee
cmp word ptr [ecx*2 + unk_8c87a8], 0
jge short loc_4e7301
loc_4e72ee:
inc ecx
cmp ecx, 0C2h
jl short loc_4e72d1
pop edi
pop esi
pop ebp
pop ebx
add esp, 030h
ret 0Ch
loc_4e7301:
mov dl, byte ptr [ecx + unk_8c8930]
test dl, dl
je near ptr loc_4e73f5
movsx edx, word ptr [eax + 010h]
movsx esi, word ptr [eax + 016h]
mov dword ptr [esp + 048h], edx
sub esi, edx
movsx edx, word ptr [eax + 012h]
movsx eax, word ptr [eax + 018h]
sub eax, edx
mov dword ptr [esp + 044h], esi
mov dword ptr [esp + 04Ch], edx
mov edx, 095h
fild dword ptr [esp + 044h]
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
fld st(1)
fmul dword ptr ds:[unk_858b8c]
fiadd dword ptr [esp + 048h]
fstp dword ptr [esp + 048h]
fld dword ptr ds:[unk_858b8c]
fmul st(0), st(1)
fiadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 044h]
fxch st(1)
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 044h]
fadd st(0), st(1)
fld dword ptr [edi + 4]
fcompp
fnstsw ax
test ah, 041h
jne short loc_4e738f
fstp st(0)
mov word ptr [esp + 036h], 2
jmp short loc_4e73aa
loc_4e738f:
fld dword ptr [esp + 044h]
fsub st(0), st(1)
fld dword ptr [edi + 4]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_4e73b1
mov word ptr [esp + 036h], 3
loc_4e73aa:
mov word ptr [esp + 034h], dx
mov bl, 1
loc_4e73b1:
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 048h]
fcomp dword ptr [edi]
fnstsw ax
test ah, 5
jp short loc_4e73cb
mov word ptr [esp + 03Ah], 1
jmp short loc_4e73f0
loc_4e73cb:
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 04Ch]
fcomp dword ptr [edi]
fnstsw ax
test ah, 041h
jne short loc_4e73e5
mov word ptr [esp + 03Ah], 4
jmp short loc_4e73f0
loc_4e73e5:
test bl, bl
jne short loc_4e73f5
mov word ptr [esp + 03Ah], 0
loc_4e73f0:
mov word ptr [esp + 038h], dx
loc_4e73f5:
mov cx, word ptr [ecx*2 + unk_8c87a8]
mov word ptr [esp + 03Ch], 093h
mov word ptr [esp + 03Eh], cx
xor esi, esi
jmp short loc_4e7410
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4e7410:
push esi
call near ptr _Z16FindPlayerWantedi
mov ebx, dword ptr [esp + 018h]
add eax, 021Ch
add esp, 4
cmp eax, ebx
jne short loc_4e7433
push esi
call near ptr _Z13FindPlayerPedi
add esp, 4
mov dword ptr [esp + 010h], eax
loc_4e7433:
inc esi
cmp esi, 2
jl short loc_4e7410
mov esi, dword ptr [esp + 010h]
test esi, esi
je near ptr loc_4e756d
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je near ptr loc_4e7529
mov edi, dword ptr [esi + 058Ch]
test edi, edi
je near ptr loc_4e756d
movsx esi, byte ptr [edi + 01D4h]
test esi, esi
jl near ptr loc_4e756d
cmp esi, 02Eh
jge near ptr loc_4e756d
cmp word ptr [esi*2 + unk_8c89f8], 0
jl near ptr loc_4e756d
cmp esi, 019h
mov eax, 096h
mov word ptr [esp + 018h], ax
mov word ptr [esp + 01Ah], 7
mov word ptr [esp + 01Ch], ax
je short loc_4e74c4
cmp esi, 01Dh
je short loc_4e74c4
cmp esi, 01Eh
je short loc_4e74c4
cmp esi, 025h
je short loc_4e74c4
cmp esi, 029h
je short loc_4e74c4
cmp esi, 022h
mov word ptr [esp + 01Eh], 1
jne short loc_4e74cb
loc_4e74c4:
mov word ptr [esp + 01Eh], 3
loc_4e74cb:
mov al, byte ptr [esi + unk_8c8a54]
test al, al
je short loc_4e7513
mov ecx, edi
call near ptr _ZN8CVehicle13GetRemapIndexEv
cmp eax, ebp
je short loc_4e74e9
mov word ptr [esp + 026h], 4
jmp short loc_4e750c
loc_4e74e9:
mov al, byte ptr [edi + 0434h]
test al, al
jbe short loc_4e7513
cmp al, 07Fh
jae short loc_4e7513
movzx edx, al
mov ax, word ptr [edx*2 + unk_8c8a88]
test ax, ax
jl short loc_4e7513
mov word ptr [esp + 026h], ax
loc_4e750c:
mov word ptr [esp + 024h], 094h
loc_4e7513:
mov ax, word ptr [esi*2 + unk_8c89f8]
mov word ptr [esp + 028h], 098h
mov word ptr [esp + 02Ah], ax
jmp short loc_4e756d
loc_4e7529:
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
je short loc_4e7541
mov word ptr [esp + 02Ah], 2
jmp short loc_4e7557
loc_4e7541:
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
jne short loc_4e756d
mov word ptr [esp + 02Ah], 4
loc_4e7557:
mov eax, 096h
mov word ptr [esp + 018h], ax
mov word ptr [esp + 01Ah], 7
mov word ptr [esp + 028h], ax
loc_4e756d:
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 030h]
push edx
mov ecx, ebx
call near ptr _ZN27CAEPoliceScannerAudioEntity25PlayPoliceScannerDialogueEP12tScannerSlotS1_
loc_4e757e:
pop edi
pop esi
loc_4e7580:
pop ebp
pop ebx
add esp, 030h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
