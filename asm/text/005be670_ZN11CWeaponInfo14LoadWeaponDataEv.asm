.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CFileLoader8LoadLineEi:near
extern _ZN11CWeaponInfo14FindWeaponTypeEPKc:near
extern _ZN11CWeaponInfo18FindWeaponFireTypeEPKc:near
extern _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId:near
extern _ZN8CFileMgr8OpenFileEPKcS1_:near
extern _ZN8CFileMgr9CloseFileEi:near
extern _animationStyleCount:byte
extern _floor:near
extern aDataWeapon_dat:byte
extern aEndweapondata:byte
extern aNull:byte
extern aS:byte
extern aSSFFFFDDDD:byte
extern aSSSFFDDDSDDFFF:byte
extern aSSSFFDDDSDXS:byte
extern aWeaponInfo:byte
extern _ZN11CWeaponInfo20ms_aWeaponAimOffsetsE:byte
extern mode:byte
extern sscanf:near
extern strncmp:near
extern sub_61db30:near
extern unk_858b1c:byte
extern unk_858b38:byte
extern unk_858b40:byte
extern unk_858f10:byte
extern unk_859cdc:byte
extern unk_c8a8ac:byte
extern unk_c8a8b0:byte
extern unk_c8a8b4:byte
extern unk_c8a8b8:byte
extern unk_c8a8ba:byte
extern unk_c8a8bc:byte
extern unk_c8a8be:byte
extern unk_c8aabc:byte
extern unk_c8aac0:byte
extern unk_c8aac4:byte
extern unk_c8aac8:byte
extern unk_c8aacc:byte
extern unk_c8aad0:byte
extern unk_c8aad4:byte
extern unk_c8aad8:byte
extern unk_c8aada:byte
extern unk_c8aadc:byte
extern unk_c8aae8:byte
extern unk_c8aaec:byte
extern unk_c8aaf0:byte
extern unk_c8aaf4:byte
extern unk_c8aaf8:byte
extern unk_c8aafc:byte
extern unk_c8ab00:byte
extern unk_c8ab04:byte
extern unk_c8ab08:byte
extern unk_c8ab0c:byte
extern unk_c8ab10:byte
extern unk_c8ab14:byte
extern unk_c8ab18:byte
extern unk_c8ab1c:byte
extern unk_c8ab20:byte
extern unk_c8ab24:byte
extern unk_c8ab26:byte
extern unk_c8ab27:byte
public _ZN11CWeaponInfo14LoadWeaponDataEv
public loc_5be6b0
public loc_5be7f8
public loc_5be810
public loc_5be830
public loc_5be834
public loc_5be839
public loc_5be84c
public loc_5be857
public loc_5be994
public loc_5be9a7
public loc_5be9b5
public loc_5be9be
public loc_5be9c2
public loc_5beb42
public loc_5beb54
public loc_5beb74
public loc_5beb78
public loc_5beb7d
public loc_5beb8d
public loc_5beb93
public loc_5bebae
public loc_5bebbe
public loc_5bebc0
public loc_5bec3e
public loc_5bec50
public loc_5bec65
public loc_5bec76
public loc_5becd0
public loc_5bece2
public loc_5bed06
public loc_5bed0a
public loc_5bed0f
public loc_5bed1d
public loc_5bed83
.text segment byte public use32 'CODE'
_ZN11CWeaponInfo14LoadWeaponDataEv:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 0110h
push ebx
push ebp
push esi
push edi
push offset mode
push offset aDataWeapon_dat
call near ptr _ZN8CFileMgr8OpenFileEPKcS1_
mov esi, eax
push esi
mov dword ptr [esp + 084h], esi
call near ptr _ZN11CFileLoader8LoadLineEi
add esp, 0Ch
test eax, eax
je near ptr loc_5bec65
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5be6b0:
mov cl, byte ptr [eax]
test cl, cl
je near ptr loc_5bec50
cmp cl, 023h
je near ptr loc_5bec50
mov byte ptr [esp + 0C0h], 0
mov byte ptr [esp + 0E0h], 0
mov byte ptr [esp + 0100h], 0
mov byte ptr [esp + 0A0h], 0
mov cl, byte ptr [eax]
cmp cl, 0A3h
jne near ptr loc_5be857
lea ecx, [esp + 0A0h]
push ecx
lea edx, [esp + 024h]
push edx
lea ecx, [esp + 06Ch]
push ecx
lea edx, [esp + 010Ch]
push edx
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 038h]
push edx
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 030h]
push edx
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 0104h]
push edx
lea ecx, [esp + 0E8h]
push ecx
lea edx, [esp + 0C4h]
push edx
push offset aSSSFFDDDSDXS
push eax
call near ptr sscanf
lea eax, [esp + 0F8h]
push eax
call near ptr _ZN11CWeaponInfo14FindWeaponTypeEPKc
mov ebx, eax
lea ecx, [esp + 011Ch]
mov edi, ebx
push ecx
imul edi, edi, 070h
call near ptr _ZN11CWeaponInfo18FindWeaponFireTypeEPKc
mov edx, dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [edi + unk_c8aabc], edx
mov edx, dword ptr [esp + 064h]
mov dword ptr [edi + aWeaponInfo], eax
mov eax, dword ptr [esp + 054h]
mov dword ptr [edi + unk_c8aac8], edx
mov dword ptr [edi + unk_c8aac0], eax
mov eax, dword ptr [esp + 068h]
mov dword ptr [edi + unk_c8aac4], ecx
mov cl, byte ptr [esp + 0A4h]
lea edx, [esp + 0140h]
add esp, 040h
push edx
mov dword ptr [edi + unk_c8aacc], eax
mov byte ptr [edi + unk_c8ab27], cl
call near ptr sub_61db30
push 4
mov byte ptr [edi + unk_c8ab26], al
mov eax, dword ptr [esp + 028h]
lea ecx, [esp + 0A8h]
push offset aNull
push ecx
mov dword ptr [edi + unk_c8aad0], eax
call near ptr strncmp
add esp, 010h
test eax, eax
je near ptr loc_5bec3e
mov eax, dword ptr ds:[_animationStyleCount]
xor ebp, ebp
test eax, eax
jle near ptr loc_5bec3e
loc_5be7f8:
push ebp
call near ptr _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId
add esp, 4
mov esi, eax
lea ecx, [esp + 0A0h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5be810:
mov dl, byte ptr [ecx]
mov al, dl
cmp dl, byte ptr [esi]
jne short loc_5be834
test al, al
je short loc_5be830
mov dl, byte ptr [ecx + 1]
mov al, dl
cmp dl, byte ptr [esi + 1]
jne short loc_5be834
add ecx, 2
add esi, 2
test al, al
jne short loc_5be810
loc_5be830:
xor eax, eax
jmp short loc_5be839
loc_5be834:
sbb eax, eax
sbb eax, -1
loc_5be839:
test eax, eax
je short loc_5be84c
mov eax, dword ptr ds:[_animationStyleCount]
inc ebp
cmp ebp, eax
jl short loc_5be7f8
jmp near ptr loc_5bec3e
loc_5be84c:
mov dword ptr [edi + unk_c8aad4], ebp
jmp near ptr loc_5bec3e
loc_5be857:
cmp cl, 024h
jne near ptr loc_5bec76
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 048h]
push edx
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 048h]
push edx
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 090h]
push edx
lea ecx, [esp + 09Ch]
push ecx
lea edx, [esp + 090h]
push edx
lea ecx, [esp + 0A0h]
push ecx
lea edx, [esp + 090h]
push edx
lea ecx, [esp + 0B0h]
push ecx
lea edx, [esp + 078h]
push edx
lea ecx, [esp + 0C4h]
push ecx
lea edx, [esp + 090h]
push edx
lea ecx, [esp + 0C4h]
push ecx
lea edx, [esp + 068h]
push edx
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 078h]
push edx
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 0A0h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0F4h]
push edx
lea ecx, [esp + 080h]
push ecx
lea edx, [esp + 080h]
push edx
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 078h]
push edx
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 014Ch]
push edx
lea ecx, [esp + 0130h]
push ecx
lea edx, [esp + 010Ch]
push edx
push offset aSSSFFDDDSDDFFF
push eax
mov dword ptr [esp + 0C0h], 0
mov dword ptr [esp + 0C4h], 0
mov dword ptr [esp + 0C8h], 0
mov dword ptr [esp + 0BCh], 0
call near ptr sscanf
lea eax, [esp + 0140h]
push eax
call near ptr _ZN11CWeaponInfo14FindWeaponTypeEPKc
mov ebx, eax
add esp, 084h
cmp ebx, 016h
mov dword ptr [esp + 070h], ebx
jl short loc_5be9b5
cmp ebx, 020h
jg short loc_5be9b5
mov edi, dword ptr [esp + 02Ch]
test edi, edi
jne short loc_5be994
lea ecx, [ebx + 019h]
mov dword ptr [esp + 018h], ecx
jmp short loc_5be9c2
loc_5be994:
cmp edi, 1
je short loc_5be9be
cmp edi, 2
jne short loc_5be9a7
lea edx, [ebx + 024h]
mov dword ptr [esp + 018h], edx
jmp short loc_5be9c2
loc_5be9a7:
cmp edi, 3
jne short loc_5be9c2
lea eax, [ebx + 02Fh]
mov dword ptr [esp + 018h], eax
jmp short loc_5be9c2
loc_5be9b5:
mov edi, 1
mov dword ptr [esp + 02Ch], edi
loc_5be9be:
mov dword ptr [esp + 018h], ebx
loc_5be9c2:
movsx esi, word ptr [esp + 018h]
lea ecx, [esp + 0E0h]
imul esi, esi, 070h
push ecx
call near ptr _ZN11CWeaponInfo18FindWeaponFireTypeEPKc
mov edx, dword ptr [esp + 014h]
fild dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esi + aWeaponInfo], eax
mov eax, dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858f10]
mov dword ptr [esi + unk_c8aabc], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [esi + unk_c8aac0], eax
fstp dword ptr [esi + unk_c8aaf8]
mov eax, dword ptr [esp + 02Ch]
fild dword ptr [esp + 08Ch]
mov dword ptr [esi + unk_c8aac4], ecx
mov cx, word ptr [esp + 094h]
mov dword ptr [esi + unk_c8aac8], edx
fmul dword ptr ds:[unk_858f10]
mov dx, word ptr [esp + 058h]
mov dword ptr [esi + unk_c8aacc], eax
mov word ptr [esi + unk_c8aad8], cx
fstp dword ptr [esi + unk_c8aafc]
mov ecx, dword ptr [esp + 034h]
fild dword ptr [esp + 070h]
mov word ptr [esi + unk_c8aada], dx
mov edx, dword ptr [esp + 038h]
lea eax, [esi + unk_c8aadc]
fmul dword ptr ds:[unk_858f10]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 4], edx
fstp dword ptr [esi + unk_c8ab00]
mov edx, dword ptr [esp + 090h]
fild dword ptr [esp + 084h]
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esp + 098h]
mov eax, dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858f10]
mov dword ptr [esi + unk_c8aaf4], ecx
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [esi + unk_c8aaec], edx
mov edx, dword ptr [esp + 024h]
fstp dword ptr [esi + unk_c8ab04]
fild dword ptr [esp + 078h]
mov dword ptr [esi + unk_c8aaf0], eax
mov eax, dword ptr [esp + 040h]
push 4
fmul dword ptr ds:[unk_858f10]
mov dword ptr [esi + unk_c8ab18], ecx
mov dword ptr [esi + unk_c8aad0], edx
mov edx, dword ptr [esp + 04Ch]
fstp dword ptr [esi + unk_c8ab08]
mov dword ptr [esi + unk_c8ab14], eax
fild dword ptr [esp + 08Ch]
mov eax, dword ptr [esp + 048h]
lea ecx, [esp + 0A8h]
push offset aNull
fmul dword ptr ds:[unk_858f10]
push ecx
mov dword ptr [esi + unk_c8aae8], edi
mov dword ptr [esi + unk_c8ab1c], edx
fstp dword ptr [esi + unk_c8ab0c]
mov dword ptr [esi + unk_c8ab20], eax
fild dword ptr [esp + 08Ch]
fmul dword ptr ds:[unk_858f10]
fstp dword ptr [esi + unk_c8ab10]
call near ptr strncmp
add esp, 010h
test eax, eax
je short loc_5beb93
mov eax, dword ptr ds:[_animationStyleCount]
xor ebp, ebp
test eax, eax
jle short loc_5beb93
loc_5beb42:
push ebp
call near ptr _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId
add esp, 4
mov edi, eax
lea ecx, [esp + 0A0h]
loc_5beb54:
mov dl, byte ptr [ecx]
mov al, dl
cmp dl, byte ptr [edi]
jne short loc_5beb78
test al, al
je short loc_5beb74
mov dl, byte ptr [ecx + 1]
mov al, dl
cmp dl, byte ptr [edi + 1]
jne short loc_5beb78
add ecx, 2
add edi, 2
test al, al
jne short loc_5beb54
loc_5beb74:
xor eax, eax
jmp short loc_5beb7d
loc_5beb78:
sbb eax, eax
sbb eax, -1
loc_5beb7d:
test eax, eax
je short loc_5beb8d
mov eax, dword ptr ds:[_animationStyleCount]
inc ebp
cmp ebp, eax
jl short loc_5beb42
jmp short loc_5beb93
loc_5beb8d:
mov dword ptr [esi + unk_c8aad4], ebp
loc_5beb93:
mov eax, dword ptr [esi + unk_c8aad4]
cmp eax, 0Bh
jl short loc_5bebae
cmp eax, 01Fh
jg short loc_5bebae
db 066h,02Dh,0Bh,00h ; sub ax, 0xb
mov word ptr [esi + unk_c8ab24], ax
loc_5bebae:
cmp dword ptr [esp + 02Ch], 1
jne short loc_5bebbe
cmp ebx, 028h
je short loc_5bebbe
mov bl, 1
jmp short loc_5bebc0
loc_5bebbe:
xor bl, bl
loc_5bebc0:
fld dword ptr [esi + unk_c8aafc]
sub esp, 8
fsub dword ptr [esi + unk_c8aaf8]
fmul dword ptr ds:[unk_858b40]
fadd dword ptr ds:[unk_858b1c]
fstp qword ptr [esp]
call near ptr _floor
fmul dword ptr ds:[unk_858b38]
fsub dword ptr ds:[unk_859cdc]
fadd dword ptr [esi + unk_c8aaf8]
fstp dword ptr [esi + unk_c8aafc]
fld dword ptr [esi + unk_c8ab08]
fsub dword ptr [esi + unk_c8ab04]
fmul dword ptr ds:[unk_858b40]
fadd dword ptr ds:[unk_858b1c]
fstp qword ptr [esp]
call near ptr _floor
fmul dword ptr ds:[unk_858b38]
add esp, 8
test bl, bl
fsub dword ptr ds:[unk_859cdc]
fadd dword ptr [esi + unk_c8ab04]
fstp dword ptr [esi + unk_c8ab08]
je short loc_5bec50
mov ebx, dword ptr [esp + 070h]
loc_5bec3e:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
jle short loc_5bec50
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov dword ptr [eax + 024h], ebx
loc_5bec50:
mov esi, dword ptr [esp + 078h]
push esi
call near ptr _ZN11CFileLoader8LoadLineEi
add esp, 4
test eax, eax
jne near ptr loc_5be6b0
loc_5bec65:
push esi
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
pop edi
pop esi
pop ebp
pop ebx
mov esp, ebp
pop ebp
ret
loc_5bec76:
cmp cl, 025h
jne near ptr loc_5bed83
lea ecx, [esp + 068h]
push ecx
lea edx, [esp + 064h]
push edx
lea ecx, [esp + 060h]
push ecx
lea edx, [esp + 05Ch]
push edx
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 024h]
push edx
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 04Ch]
push edx
lea ecx, [esp + 0C0h]
push ecx
lea edx, [esp + 0BCh]
push edx
push offset aSSFFFFDDDD
push eax
call near ptr sscanf
mov eax, dword ptr ds:[_animationStyleCount]
add esp, 030h
xor edi, edi
test eax, eax
jle short loc_5bed1d
loc_5becd0:
push edi
call near ptr _ZN12CAnimManager16GetAnimGroupNameE12AssocGroupId
add esp, 4
mov esi, eax
lea ecx, [esp + 0A0h]
loc_5bece2:
mov dl, byte ptr [ecx]
mov bl, byte ptr [esi]
mov al, dl
db 03Ah,0D3h ; cmp dl, bl
jne short loc_5bed0a
test al, al
je short loc_5bed06
mov dl, byte ptr [ecx + 1]
mov bl, byte ptr [esi + 1]
mov al, dl
db 03Ah,0D3h ; cmp dl, bl
jne short loc_5bed0a
add ecx, 2
add esi, 2
test al, al
jne short loc_5bece2
loc_5bed06:
xor eax, eax
jmp short loc_5bed0f
loc_5bed0a:
sbb eax, eax
sbb eax, -1
loc_5bed0f:
test eax, eax
je short loc_5bed1d
mov eax, dword ptr ds:[_animationStyleCount]
inc edi
cmp edi, eax
jl short loc_5becd0
loc_5bed1d:
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 038h]
sub edi, 0Bh
lea eax, [edi + edi*2]
shl eax, 3
mov dword ptr [eax + _ZN11CWeaponInfo20ms_aWeaponAimOffsetsE], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + unk_c8a8ac], edx
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + unk_c8a8b0], ecx
mov cx, word ptr [esp + 050h]
mov dword ptr [eax + unk_c8a8b4], edx
mov dx, word ptr [esp + 058h]
mov word ptr [eax + unk_c8a8b8], cx
mov cx, word ptr [esp + 060h]
mov word ptr [eax + unk_c8a8ba], dx
mov dx, word ptr [esp + 068h]
mov word ptr [eax + unk_c8a8bc], cx
mov word ptr [eax + unk_c8a8be], dx
jmp near ptr loc_5bec50
loc_5bed83:
lea ecx, [esp + 0C0h]
push ecx
push offset aS
push eax
call near ptr sscanf
push 0Dh
lea edx, [esp + 0D0h]
push offset aEndweapondata
push edx
call near ptr strncmp
add esp, 018h
test eax, eax
je near ptr loc_5bec65
jmp near ptr loc_5bec50
db 090h,090h,090h,090h,090h,090h
.text ends
end
