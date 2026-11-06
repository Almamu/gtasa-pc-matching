.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CTimeCycle16m_bExtraColourOnE:byte
extern _ZN10CTimeCycle19m_vecDirnLightToSunE:byte
extern _ZN11CFileLoader8LoadLineEi:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CFileMgr6SetDirEPKc:near
extern _ZN8CFileMgr8OpenFileEPKcS1_:near
extern _ZN8CFileMgr9CloseFileEi:near
extern __ftol2:near
extern aDDDDDDDDDDDDDD:byte
extern aData:byte
extern aTimecyc_dat:byte
extern gta_empty_string:byte
extern mode:byte
extern sscanf:near
extern timeCyc:byte
extern unk_858628:byte
extern unk_85862c:byte
extern unk_858b8c:byte
extern unk_86a6c8:byte
extern unk_86a6d0:byte
extern unk_b79e48:byte
extern unk_b7a090:byte
extern unk_b7a148:byte
extern unk_b7a200:byte
extern unk_b7a2b8:byte
extern unk_b7a370:byte
extern unk_b7a428:byte
extern unk_b7a4e0:byte
extern unk_b7a598:byte
extern unk_b7a650:byte
extern unk_b7a708:byte
extern unk_b7a7c0:byte
extern unk_b7a878:byte
extern unk_b7a930:byte
extern unk_b7a9e8:byte
extern unk_b7aaa0:byte
extern unk_b7ab58:byte
extern unk_b7ac10:byte
extern unk_b7acc8:byte
extern unk_b7ad80:byte
extern unk_b7ae38:byte
extern unk_b7aef0:byte
extern unk_b7afa8:byte
extern unk_b7b060:byte
extern unk_b7b1d0:byte
extern unk_b7b340:byte
extern unk_b7b3f8:byte
extern unk_b7b4b0:byte
extern unk_b7b568:byte
extern unk_b7b620:byte
extern unk_b7b6d8:byte
extern unk_b7b790:byte
extern unk_b7b848:byte
extern unk_b7b900:byte
extern unk_b7b9b8:byte
extern unk_b7ba70:byte
extern unk_b7bb28:byte
extern unk_b7bbe0:byte
extern unk_b7bc98:byte
extern unk_b7bd50:byte
extern unk_b7be08:byte
extern unk_b7bec0:byte
extern unk_b7bf78:byte
extern unk_b7c030:byte
extern unk_b7c0e8:byte
extern unk_b7c1a0:byte
extern unk_b7c258:byte
extern unk_b7c310:byte
extern unk_b7c3c8:byte
extern unk_b7cb18:byte
extern unk_b7cb1c:byte
public _ZN10CTimeCycle10InitialiseEb
public loc_5bbb10
public loc_5bbb20
public loc_5bbb30
public loc_5bbb3b
public loc_5bbb48
.text segment byte public use32 'CODE'
_ZN10CTimeCycle10InitialiseEb:
sub esp, 0E0h
push ebx
push ebp
push esi
push edi
push offset aData
call near ptr _ZN8CFileMgr6SetDirEPKc
push offset mode
push offset aTimecyc_dat
call near ptr _ZN8CFileMgr8OpenFileEPKcS1_
push offset gta_empty_string
mov ebx, eax
call near ptr _ZN8CFileMgr6SetDirEPKc
add esp, 010h
xor eax, eax
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 018h], 017h
jmp short loc_5bbb10
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5bbb10:
mov edi, dword ptr [esp + 010h]
mov esi, dword ptr [esp + 014h]
mov ebp, 8
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5bbb20:
push ebx
call near ptr _ZN11CFileLoader8LoadLineEi
add esp, 4
test eax, eax
je short loc_5bbb48
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5bbb30:
mov cl, byte ptr [eax]
cmp cl, 02Fh
je short loc_5bbb3b
test cl, cl
jne short loc_5bbb48
loc_5bbb3b:
push ebx
call near ptr _ZN11CFileLoader8LoadLineEi
add esp, 4
test eax, eax
jne short loc_5bbb30
loc_5bbb48:
lea ecx, [esp + 0CCh]
push ecx
lea edx, [esp + 0C8h]
push edx
lea ecx, [esp + 0C4h]
push ecx
lea edx, [esp + 0C0h]
push edx
lea ecx, [esp + 0ACh]
push ecx
lea edx, [esp + 0A8h]
push edx
lea ecx, [esp + 0A4h]
push ecx
lea edx, [esp + 0C8h]
push edx
lea ecx, [esp + 0A4h]
push ecx
lea edx, [esp + 0A0h]
push edx
lea ecx, [esp + 09Ch]
push ecx
lea edx, [esp + 0D0h]
push edx
lea ecx, [esp + 09Ch]
push ecx
lea edx, [esp + 098h]
push edx
lea ecx, [esp + 094h]
push ecx
lea edx, [esp + 090h]
push edx
lea ecx, [esp + 08Ch]
push ecx
lea edx, [esp + 088h]
push edx
lea ecx, [esp + 084h]
push ecx
lea edx, [esp + 080h]
push edx
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 078h]
push edx
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 0114h]
push edx
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 0134h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 011Ch]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0154h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0124h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 014Ch]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 012Ch]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 016Ch]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0134h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0164h]
push edx
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 0190h]
push edx
lea ecx, [esp + 0198h]
push ecx
lea edx, [esp + 01A0h]
push edx
lea ecx, [esp + 0148h]
push ecx
lea edx, [esp + 0ECh]
push edx
lea ecx, [esp + 019Ch]
push ecx
lea edx, [esp + 0ECh]
push edx
lea ecx, [esp + 0150h]
push ecx
lea edx, [esp + 014Ch]
push edx
push offset aDDDDDDDDDDDDDD
push eax
call near ptr sscanf
fld dword ptr [esp + 0140h]
mov cl, byte ptr [esp + 0160h]
fmul dword ptr ds:[unk_85862c]
mov dl, byte ptr [esp + 0100h]
mov al, byte ptr [esp + 0158h]
fadd dword ptr ds:[unk_858b8c]
mov byte ptr [esi + unk_b7c3c8], al
mov al, byte ptr [esp + 01B4h]
mov byte ptr [esi + unk_b7c310], cl
mov cl, byte ptr [esp + 0108h]
mov byte ptr [esi + unk_b7c258], dl
mov dl, byte ptr [esp + 0168h]
mov byte ptr [esi + unk_b7c1a0], al
mov al, byte ptr [esp + 0110h]
mov byte ptr [esi + unk_b7c0e8], cl
mov cl, byte ptr [esp + 0198h]
mov byte ptr [esi + unk_b7c030], dl
mov dl, byte ptr [esp + 0118h]
mov byte ptr [esi + unk_b7bf78], al
mov al, byte ptr [esp + 0170h]
mov byte ptr [esi + unk_b7bec0], cl
mov cl, byte ptr [esp + 0120h]
mov byte ptr [esi + unk_b7be08], dl
mov dl, byte ptr [esp + 01B0h]
mov byte ptr [esi + unk_b7bd50], al
mov al, byte ptr [esp + 0128h]
mov byte ptr [esi + unk_b7bc98], cl
mov cl, byte ptr [esp + 0178h]
mov byte ptr [esi + unk_b7bbe0], dl
mov dl, byte ptr [esp + 0130h]
mov byte ptr [esi + unk_b7bb28], al
mov al, byte ptr [esp + 01A0h]
mov byte ptr [esi + unk_b7ba70], cl
mov cl, byte ptr [esp + 0138h]
mov byte ptr [esi + unk_b7b9b8], dl
mov dl, byte ptr [esp + 0180h]
add esp, 0D8h
mov byte ptr [esi + unk_b7b900], al
mov byte ptr [esi + unk_b7b848], cl
mov byte ptr [esi + unk_b7b790], dl
call near ptr __ftol2
fld dword ptr [esp + 0E0h]
fmul dword ptr ds:[unk_85862c]
mov byte ptr [esi + unk_b7b6d8], al
fadd dword ptr ds:[unk_858b8c]
call near ptr __ftol2
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_85862c]
mov byte ptr [esi + unk_b7b620], al
fadd dword ptr ds:[unk_858b8c]
call near ptr __ftol2
mov cl, byte ptr [esp + 078h]
mov byte ptr [esi + unk_b7b568], al
mov al, byte ptr [esp + 0B0h]
mov byte ptr [esi + unk_b7b4b0], al
mov dl, byte ptr [esp + 0D0h]
fld dword ptr [esp + 01Ch]
mov byte ptr [esi + unk_b7b3f8], cl
mov byte ptr [esi + unk_b7b340], dl
call near ptr __ftol2
fld dword ptr [esp + 0B8h]
mov word ptr [edi + unk_b7b1d0], ax
call near ptr __ftol2
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_85862c]
mov word ptr [edi + unk_b7b060], ax
fadd dword ptr ds:[unk_858b8c]
call near ptr __ftol2
fld dword ptr [esp + 054h]
mov cl, byte ptr [esp + 02Ch]
mov dl, byte ptr [esp + 034h]
mov byte ptr [esi + unk_b7afa8], al
mov al, byte ptr [esp + 024h]
mov byte ptr [esi + unk_b7aef0], al
mov al, byte ptr [esp + 03Ch]
mov byte ptr [esi + unk_b7ae38], cl
mov cl, byte ptr [esp + 044h]
mov byte ptr [esi + unk_b7ad80], dl
mov dl, byte ptr [esp + 04Ch]
mov byte ptr [esi + unk_b7acc8], al
mov byte ptr [esi + unk_b7ac10], cl
mov byte ptr [esi + unk_b7ab58], dl
call near ptr __ftol2
fld dword ptr [esp + 05Ch]
mov byte ptr [esi + unk_b7aaa0], al
call near ptr __ftol2
fld dword ptr [esp + 064h]
mov byte ptr [esi + unk_b7a9e8], al
call near ptr __ftol2
fld dword ptr [esp + 06Ch]
mov byte ptr [esi + unk_b7a930], al
call near ptr __ftol2
fld dword ptr [esp + 074h]
mov byte ptr [esi + unk_b7a878], al
call near ptr __ftol2
fld dword ptr [esp + 07Ch]
mov byte ptr [esi + unk_b7a7c0], al
call near ptr __ftol2
fld dword ptr [esp + 084h]
mov byte ptr [esi + unk_b7a708], al
call near ptr __ftol2
fld dword ptr [esp + 08Ch]
mov byte ptr [esi + unk_b7a650], al
call near ptr __ftol2
fld dword ptr [esp + 094h]
mov byte ptr [esi + unk_b7a4e0], al
call near ptr __ftol2
fld dword ptr [esp + 09Ch]
mov byte ptr [esi + unk_b7a428], al
call near ptr __ftol2
fld dword ptr [esp + 0A4h]
db 0DCh,0C0h ; fadd st(0), st(0)
mov byte ptr [esi + unk_b7a370], al
call near ptr __ftol2
fld dword ptr [esp + 0ACh]
db 0DCh,0C0h ; fadd st(0), st(0)
mov byte ptr [esi + unk_b7a598], al
call near ptr __ftol2
fld dword ptr [esp + 0B4h]
mov byte ptr [esi + unk_b7a2b8], al
call near ptr __ftol2
fld dword ptr [esp + 0CCh]
mov cl, byte ptr [esp + 0C4h]
mov byte ptr [esi + unk_b7a200], al
mov al, byte ptr [esp + 0BCh]
mov byte ptr [esi + unk_b7a148], al
mov byte ptr [esi + unk_b7a090], cl
call near ptr __ftol2
movzx edx, al
mov dword ptr [esp + 0D4h], edx
fild dword ptr [esp + 0D4h]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
mov byte ptr [esi + timeCyc], al
add edi, 02Eh
add esi, 017h
dec ebp
jne near ptr loc_5bbb20
mov edx, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 018h]
inc edx
add ecx, 2
dec eax
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 018h], eax
jne near ptr loc_5bbb10
push ebx
call near ptr _ZN8CFileMgr9CloseFileEi
fld qword ptr ds:[unk_86a6d0]
fcos
add esp, 4
mov ecx, offset _ZN10CTimeCycle19m_vecDirnLightToSunE
fld qword ptr ds:[unk_86a6c8]
fcos
fmul st(0), st(1)
fstp dword ptr ds:[_ZN10CTimeCycle19m_vecDirnLightToSunE]
fld qword ptr ds:[unk_86a6c8]
fsin
fmul st(0), st(1)
fstp dword ptr ds:[unk_b7cb18]
fstp st(0)
fld qword ptr ds:[unk_86a6d0]
fsin
fstp dword ptr ds:[unk_b7cb1c]
call near ptr _ZN7CVector9NormaliseEv
pop edi
pop esi
xor eax, eax
pop ebp
mov dword ptr ds:[unk_b79e48], eax
mov dword ptr ds:[_ZN10CTimeCycle16m_bExtraColourOnE], eax
pop ebx
add esp, 0E0h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
