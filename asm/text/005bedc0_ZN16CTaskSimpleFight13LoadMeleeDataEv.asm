.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CFileLoader8LoadLineEi:near
extern _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId:near
extern _ZN8CFileMgr8OpenFileEPKcS1_:near
extern _ZN8CFileMgr9CloseFileEi:near
extern _animationStyleCount:byte
extern aDataMelee_dat:byte
extern aEnd_combo:byte
extern aEnd_melee_data:byte
extern aSF:byte
extern aSFF:byte
extern aSFFF:byte
extern aSFFFSDDDF:byte
extern aSS_1:byte
extern aSX:byte
extern aStart_combo:byte
extern aStart_levels:byte
extern fZero:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern _ZN16CTaskSimpleFight12m_aHitOffsetE:byte
extern mode:byte
extern sscanf:near
extern strncmp:near
extern sub_5bd360:near
extern sub_5bd3b0:near
extern unk_858f10:byte
extern unk_c170d4:byte
extern unk_c170d8:byte
extern unk_c170ec:byte
extern unk_c17100:byte
extern unk_c17114:byte
extern unk_c17118:byte
extern unk_c1711c:byte
extern unk_c17120:byte
extern unk_c17125:byte
extern unk_c1712c:byte
extern unk_c17140:byte
extern unk_c17154:byte
extern unk_c177bc:byte
extern unk_c177d4:byte
extern unk_c177d8:byte
extern unk_c177dc:byte
extern unk_c177e0:byte
extern unk_c177e4:byte
extern unk_c177e8:byte
extern unk_c177ec:byte
extern unk_c177f0:byte
extern unk_c177f4:byte
extern unk_c177f8:byte
extern unk_c177fc:byte
extern unk_c17800:byte
extern unk_c17804:byte
extern unk_c17808:byte
extern unk_c1780c:byte
extern unk_c17810:byte
extern unk_c17814:byte
extern unk_c17818:byte
extern unk_c1781c:byte
extern unk_c17820:byte
public _ZN16CTaskSimpleFight13LoadMeleeDataEv
public loc_5bede0
public loc_5bedf0
public loc_5bef80
public loc_5befd8
public loc_5beffa
public loc_5bf021
public loc_5bf030
public loc_5bf07e
public loc_5bf092
public loc_5bf0c0
public loc_5bf0d0
public loc_5bf0f0
public loc_5bf0f4
public loc_5bf0f9
public loc_5bf10c
public loc_5bf117
public loc_5bf13b
public loc_5bf190
public loc_5bf19a
public loc_5bf1a4
public loc_5bf1ae
public loc_5bf1b8
public loc_5bf1c0
public loc_5bf260
public loc_5bf29f
public loc_5bf2c0
public loc_5bf2c3
public loc_5bf2da
public loc_5bf2f0
public loc_5bf314
.text segment byte public use32 'CODE'
_ZN16CTaskSimpleFight13LoadMeleeDataEv:
sub esp, 080h
push ebx
push ebp
push esi
push edi
mov ecx, offset unk_c170d4
mov ebp, 021h
mov esi, 042C80000h
mov edi, 03F800000h
mov bl, 7
loc_5bede0:
mov dword ptr [ecx - 4], ebp
mov dword ptr [ecx], 03FC00000h
xor edx, edx
lea eax, [ecx + 018h]
mov edi, edi
loc_5bedf0:
mov dword ptr [eax - 014h], esi
mov dword ptr [eax], esi
mov dword ptr [eax + 014h], edi
mov byte ptr [ecx + edx*1 + 04Ch], bl
mov byte ptr [ecx + edx*1 + 051h], 0
mov dword ptr [eax + 040h], 0
mov dword ptr [eax + 054h], 0
inc edx
add eax, 4
cmp edx, 5
jl short loc_5bedf0
xor eax, eax
mov dword ptr [ecx + 040h], eax
mov dword ptr [ecx + 044h], esi
mov dword ptr [ecx + 048h], esi
mov word ptr [ecx + 080h], ax
add ecx, 088h
cmp ecx, offset unk_c177bc
jl short loc_5bede0
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr ds:[unk_c177d4], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr ds:[unk_c177e0], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr ds:[unk_c177ec], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr ds:[unk_c177f8], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov edx, eax
mov dword ptr ds:[unk_c17804], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], eax
mov dword ptr ds:[unk_c17810], ecx
mov dword ptr [esp + 048h], 03F400000h
mov ecx, dword ptr [esp + 048h]
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], eax
push offset mode
mov dword ptr [esp + 048h], eax
mov dword ptr [esp + 050h], eax
push offset aDataMelee_dat
mov dword ptr ds:[_ZN16CTaskSimpleFight12m_aHitOffsetE], eax
mov dword ptr ds:[unk_c177d8], edx
mov dword ptr ds:[unk_c177dc], eax
mov dword ptr ds:[unk_c177e4], edx
mov dword ptr ds:[unk_c177e8], eax
mov dword ptr ds:[unk_c177f0], edx
mov dword ptr ds:[unk_c177f4], eax
mov dword ptr ds:[unk_c177fc], edx
mov dword ptr ds:[unk_c17800], eax
mov dword ptr ds:[unk_c17808], edx
mov dword ptr ds:[unk_c1780c], eax
mov dword ptr ds:[unk_c17814], edx
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 054h], eax
mov dword ptr ds:[unk_c17818], eax
mov dword ptr ds:[unk_c1781c], ecx
mov dword ptr ds:[unk_c17820], edx
call near ptr _ZN8CFileMgr8OpenFileEPKcS1_
mov edi, eax
xor ebx, ebx
xor ebp, ebp
push edi
mov dword ptr [esp + 04Ch], edi
mov dword ptr [esp + 020h], ebp
mov byte ptr [esp + 01Eh], bl
mov byte ptr [esp + 01Fh], bl
call near ptr _ZN11CFileLoader8LoadLineEi
mov esi, eax
add esp, 0Ch
cmp esi, ebp
db 0Fh,084h,065h,03h,00h,00h ; je 0x5bf2da
mov dword ptr [esp + 018h], ebx
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5bef80:
mov al, byte ptr [esi]
cmp al, 023h
db 0Fh,084h,039h,03h,00h,00h ; je 0x5bf2c3
test al, al
db 0Fh,084h,031h,03h,00h,00h ; je 0x5bf2c3
push 0Eh
push offset aEnd_melee_data
push esi
call near ptr strncmp
add esp, 0Ch
test eax, eax
db 0Fh,084h,030h,03h,00h,00h ; je 0x5bf2da
mov al, byte ptr [esp + 012h]
test al, al
jne short loc_5beffa
mov al, byte ptr [esp + 013h]
test al, al
jne short loc_5beffa
push 0Bh
push offset aStart_combo
push esi
call near ptr strncmp
add esp, 0Ch
test eax, eax
jne short loc_5befd8
mov byte ptr [esp + 012h], 1
db 0E9h,0EBh,02h,00h,00h ; jmp 0x5bf2c3
loc_5befd8:
push 0Ch
push offset aStart_levels
push esi
call near ptr strncmp
add esp, 0Ch
test eax, eax
db 0Fh,085h,0D3h,02h,00h,00h ; jne 0x5bf2c3
mov byte ptr [esp + 013h], 1
db 0E9h,0C9h,02h,00h,00h ; jmp 0x5bf2c3
loc_5beffa:
push 9
push offset aEnd_combo
push esi
call near ptr strncmp
add esp, 0Ch
test eax, eax
jne short loc_5bf030
mov al, byte ptr [esp + 012h]
test al, al
je short loc_5bf021
add dword ptr [esp + 018h], 022h
add ebp, 088h
loc_5bf021:
xor ebx, ebx
mov byte ptr [esp + 012h], bl
mov byte ptr [esp + 013h], bl
db 0E9h,093h,02h,00h,00h ; jmp 0x5bf2c3
loc_5bf030:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_5bf07e
lea eax, [esp + 04Ch]
push eax
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 04Ch]
push edx
lea eax, [esp + 05Ch]
push eax
push offset aSFFF
push esi
call near ptr sscanf
mov eax, dword ptr [esp + 05Ch]
lea ecx, [ebx + ebx*2]
lea edx, [ecx*4 + _ZN16CTaskSimpleFight12m_aHitOffsetE]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 4], ecx
add esp, 018h
mov dword ptr [edx + 8], eax
inc ebx
db 0E9h,045h,02h,00h,00h ; jmp 0x5bf2c3
loc_5bf07e:
inc ebx
lea eax, [ebx - 1]
cmp eax, 8
db 0Fh,087h,038h,02h,00h,00h ; ja 0x5bf2c3
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x5bf2f0]
dd offset loc_5bf2f0
loc_5bf092:
lea ecx, [esp + 070h]
push ecx
lea edx, [esp + 054h]
push edx
push offset aSS_1
push esi
call near ptr sscanf
mov eax, dword ptr ds:[_animationStyleCount]
add esp, 010h
xor edi, edi
test eax, eax
db 0Fh,08Eh,0Ah,02h,00h,00h ; jle 0x5bf2c3
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5bf0c0:
push edi
call near ptr _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId
add esp, 4
mov esi, eax
lea ecx, [esp + 070h]
nop
loc_5bf0d0:
mov dl, byte ptr [ecx]
mov al, dl
cmp dl, byte ptr [esi]
jne short loc_5bf0f4
test al, al
je short loc_5bf0f0
mov dl, byte ptr [ecx + 1]
mov al, dl
cmp dl, byte ptr [esi + 1]
jne short loc_5bf0f4
add ecx, 2
add esi, 2
test al, al
jne short loc_5bf0d0
loc_5bf0f0:
xor eax, eax
jmp short loc_5bf0f9
loc_5bf0f4:
sbb eax, eax
sbb eax, -1
loc_5bf0f9:
test eax, eax
je short loc_5bf10c
mov eax, dword ptr ds:[_animationStyleCount]
inc edi
cmp edi, eax
jl short loc_5bf0c0
db 0E9h,0B7h,01h,00h,00h ; jmp 0x5bf2c3
loc_5bf10c:
mov dword ptr [ebp + _ZN16CTaskSimpleFight12m_aComboDataE], edi
db 0E9h,0ACh,01h,00h,00h ; jmp 0x5bf2c3
loc_5bf117:
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 054h]
push ecx
push offset aSF
push esi
call near ptr sscanf
mov edx, dword ptr [esp + 038h]
mov dword ptr [ebp + unk_c170d4], edx
db 0E9h,085h,01h,00h,00h ; jmp 0x5bf2c0
loc_5bf13b:
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 080h]
push ecx
lea edx, [esp + 040h]
push edx
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 070h]
push edx
push offset aSFFFSDDDF
push esi
mov dword ptr [esp + 048h], 0
call near ptr sscanf
lea eax, [ebx - 3]
add esp, 02Ch
cmp eax, 4
db 077h,037h ; ja 0x5bf1c0
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x5bf314]
dd offset loc_5bf314
loc_5bf190:
mov dword ptr [esp + 014h], 0
jmp short loc_5bf1c0
loc_5bf19a:
mov dword ptr [esp + 014h], 1
jmp short loc_5bf1c0
loc_5bf1a4:
mov dword ptr [esp + 014h], 2
jmp short loc_5bf1c0
loc_5bf1ae:
mov dword ptr [esp + 014h], 3
jmp short loc_5bf1c0
loc_5bf1b8:
mov dword ptr [esp + 014h], 4
loc_5bf1c0:
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858f10]
mov esi, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 02Ch]
lea ecx, [eax + esi*1]
shl ecx, 2
fstp dword ptr [ecx + unk_c170d8]
lea eax, [esp + 070h]
fld dword ptr [esp + 024h]
push eax
fmul dword ptr ds:[unk_858f10]
mov dword ptr [ecx + unk_c17100], edx
fstp dword ptr [ecx + unk_c170ec]
call near ptr sub_5bd360
mov dl, byte ptr [esp + 034h]
mov byte ptr [esi + ebp*1 + unk_c17120], al
mov eax, dword ptr [esp + 038h]
push eax
mov byte ptr [esi + ebp*1 + unk_c17125], dl
call near ptr sub_5bd3b0
movsx edx, ax
mov eax, dword ptr [esp + 040h]
push eax
mov dword ptr [ecx + unk_c1712c], edx
call near ptr sub_5bd3b0
movsx edx, ax
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
add esp, 0Ch
mov dword ptr [ecx + unk_c17140], edx
fnstsw ax
test ah, 041h
jne short loc_5bf2c3
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858f10]
fstp dword ptr [ebp + unk_c17114]
jmp short loc_5bf2c3
loc_5bf260:
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 058h]
push edx
push offset aSFF
push esi
call near ptr sscanf
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858f10]
add esp, 014h
fstp dword ptr [ebp + unk_c17118]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858f10]
fstp dword ptr [ebp + unk_c1711c]
jmp short loc_5bf2c3
loc_5bf29f:
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 054h]
push ecx
push offset aSX
push esi
call near ptr sscanf
mov dx, word ptr [esp + 04Ch]
mov word ptr [ebp + unk_c17154], dx
loc_5bf2c0:
add esp, 010h
loc_5bf2c3:
mov edi, dword ptr [esp + 040h]
push edi
call near ptr _ZN11CFileLoader8LoadLineEi
mov esi, eax
add esp, 4
test esi, esi
db 0Fh,085h,0A6h,0FCh,0FFh,0FFh ; jne 0x5bef80
loc_5bf2da:
push edi
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
pop edi
pop esi
pop ebp
pop ebx
add esp, 080h
ret
mov edi, edi
loc_5bf2f0:
dd offset loc_5bf092
dd offset loc_5bf117
dd offset loc_5bf13b
dd offset loc_5bf13b
dd offset loc_5bf13b
dd offset loc_5bf13b
dd offset loc_5bf13b
dd offset loc_5bf260
dd offset loc_5bf29f
loc_5bf314:
dd offset loc_5bf190
dd offset loc_5bf19a
dd offset loc_5bf1a4
dd offset loc_5bf1ae
dd offset loc_5bf1b8
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
