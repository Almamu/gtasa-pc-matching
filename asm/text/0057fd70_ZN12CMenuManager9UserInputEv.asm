.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CPad__DPadRightJustDown:near
extern _ZN4CPad29GetMouseWheelBackwardJustDownEv:near
extern _ZN4CPad28GetMouseWheelForwardJustDownEv:near
extern TheText:byte
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN12CMenuManager16ProcessUserInputEhhhha:near
extern _ZN12CMenuManager19CheckSliderMovementEa:near
extern _ZN12CMenuManager20CheckFrontEndUpInputEv:near
extern _ZN12CMenuManager21AdditionalOptionInputEPhS0_:near
extern _ZN12CMenuManager22CheckFrontEndDownInputEv:near
extern _ZN12CMenuManager22CheckFrontEndLeftInputEv:near
extern _ZN12CMenuManager22GetNumberOfMenuOptionsEv:near
extern _ZN12CMenuManager23CheckFrontEndRightInputEv:near
extern _ZN12CMenuManager23RedefineScreenUserInputEPhS0_:near
extern _ZN12CMenuManager8StretchYEf:near
extern _ZN4CPad18GetAnaloguePadLeftEv:near
extern _ZN4CPad19GetAnaloguePadRightEv:near
extern _ZN4CPad19GetPedWalkLeftRightEv:near
extern _ZN4CPad23NewMouseControllerStateE:byte
extern _ZN4CPad23OldMouseControllerStateE:byte
extern _ZN4CPad6GetPadEi:near
extern _ZN5CFont14GetStringWidthEPthh:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CTimer31m_snTimeInMillisecondsPauseModeE:byte
extern unk_8ce004:byte
extern unk_8ce005:byte
extern unk_8ce012:byte
extern unk_8ce013:byte
extern unk_8ce020:byte
extern unk_b73138:byte
extern unk_b7314a:byte
extern unk_b7314c:byte
extern unk_b7315c:byte
extern unk_b7317a:byte
extern unk_b733a8:byte
extern unk_b733ba:byte
extern unk_b733bc:byte
extern unk_b733cc:byte
extern unk_b733ea:byte
extern unk_b7341b:byte
extern unk_b7341c:byte
extern unk_b7342f:byte
extern unk_b73430:byte
extern unk_ba82b0:byte
extern unk_ba82b4:byte
extern unk_ba82b8:byte
extern unk_ba82bc:byte
extern unk_c17044:byte
extern unk_c17048:byte
public _ZN12CMenuManager9UserInputEv
public loc_57fdd4
public loc_57fddb
public loc_57fdf0
public loc_57febb
public loc_57fed5
public loc_57fee5
public loc_57ff08
public loc_57ff41
public loc_57ff4b
public loc_57ff79
public loc_57ff83
public loc_57ffbf
public loc_57ffd2
public loc_580010
public loc_580023
public loc_580031
public loc_580044
public loc_580076
public loc_5800a4
public loc_5800b4
public loc_5800bb
public loc_5800e9
public loc_5800fd
public loc_580104
public loc_58011e
public loc_58013c
public loc_580150
public loc_580157
public loc_58016f
public loc_58017b
public loc_5801ce
public loc_5801d8
public loc_5801dd
public loc_58020d
public loc_580211
public loc_580213
public loc_58021a
public loc_58023a
public loc_58025c
public loc_58027e
public loc_580296
public loc_5802ff
public loc_580330
public loc_58033b
public loc_580344
public loc_58034e
public loc_580366
public loc_580384
public loc_5803b2
public loc_5803ca
public loc_5803cf
public loc_580463
public loc_5804b0
public loc_5804b5
public loc_5804bd
public loc_580505
public loc_58050a
public loc_580510
public loc_58053e
public loc_580568
public loc_580581
public loc_58059a
public loc_5805a2
public loc_5805c0
public loc_5805ed
public loc_580600
public loc_580620
public loc_580628
public loc_580630
public loc_580654
public loc_58065c
public loc_580668
public loc_580674
public loc_580698
public loc_5806a0
public loc_5806cc
public loc_5806d4
public loc_580700
public loc_580708
.text segment byte public use32 'CODE'
_ZN12CMenuManager9UserInputEv:
sub esp, 018h
push esi
mov esi, ecx
mov al, byte ptr [esi + 01AEBh]
test al, al
db 0Fh,085h,09Ch,08h,00h,00h ; jne 0x580620
mov al, byte ptr [esi + 01AEAh]
test al, al
db 0Fh,085h,08Eh,08h,00h,00h ; jne 0x580620
mov al, byte ptr [esi + 0B8h]
test al, al
mov byte ptr [esp + 0Ch], 0
mov byte ptr [esp + 8], 0
mov byte ptr [esp + 010h], 0
mov byte ptr [esp + 014h], 0
jne short loc_57fddb
mov ecx, dword ptr [esi + 01AF8h]
test ecx, ecx
je short loc_57fddb
mov eax, dword ptr [esi + 01AFCh]
test eax, eax
je short loc_57fddb
cmp ecx, dword ptr [esi + 0BCh]
jne short loc_57fdd4
cmp eax, dword ptr [esi + 0C0h]
je short loc_57fddb
loc_57fdd4:
mov byte ptr [esi + 0B8h], 1
loc_57fddb:
mov al, byte ptr [esi + 054h]
push ebx
push edi
mov byte ptr ds:[unk_8ce005], al
xor bl, bl
jmp short loc_57fdf0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_57fdf0:
movsx ecx, byte ptr [esi + 015Dh]
imul ecx, ecx, 0E2h
movsx eax, bl
lea edi, [eax + eax*8]
shl edi, 1
lea eax, [ecx + edi*1]
mov cl, byte ptr [eax + unk_8ce012]
test cl, cl
je near ptr loc_57fed5
cmp cl, 1
je near ptr loc_57fed5
push 0
push 1
lea edx, [eax + unk_8ce013]
push edx
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN5CFont14GetStringWidthEPthh
fstp st(0)
movsx eax, byte ptr [esi + 015Dh]
fild dword ptr [esi + 0C0h]
imul eax, eax, 0E2h
fstp dword ptr [esp + 02Ch]
movsx ecx, word ptr [eax + edi*1 + unk_8ce020]
mov dword ptr [esp + 018h], ecx
add esp, 8
mov ecx, esi
fild dword ptr [esp + 010h]
fstp dword ptr [esp]
call near ptr _ZN12CMenuManager8StretchYEf
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_57febb
movsx edx, byte ptr [esi + 015Dh]
fild dword ptr [esi + 0C0h]
imul edx, edx, 0E2h
fstp dword ptr [esp + 0Ch]
movsx eax, word ptr [edx + edi*1 + unk_8ce020]
add eax, 01Ah
mov dword ptr [esp + 020h], eax
push ecx
mov ecx, esi
fild dword ptr [esp + 024h]
fstp dword ptr [esp]
call near ptr _ZN12CMenuManager8StretchYEf
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
je short loc_57fee5
loc_57febb:
mov al, byte ptr [esi + 0B8h]
test al, al
je short loc_57fed5
movsx eax, byte ptr ds:[unk_8ce005]
mov dword ptr [esi + 01B04h], eax
mov dword ptr [esi + 054h], eax
loc_57fed5:
inc bl
cmp bl, 0Ch
jl near ptr loc_57fdf0
db 0E9h,09Eh,00h,00h,00h ; jmp 0x57ff83
loc_57fee5:
test byte ptr ds:[unk_ba82bc], 1
jne short loc_57ff08
mov eax, dword ptr ds:[unk_ba82bc]
movsx ecx, byte ptr [esi + 015Dh]
or eax, 1
mov dword ptr ds:[unk_ba82bc], eax
mov dword ptr ds:[unk_ba82b8], ecx
loc_57ff08:
mov dl, byte ptr [esi + 01B04h]
mov ecx, dword ptr [esi + 01AF8h]
test ecx, ecx
movsx eax, bl
mov byte ptr ds:[unk_8ce004], dl
mov dword ptr [esi + 01B04h], eax
je short loc_57ff4b
mov edx, dword ptr [esi + 01AFCh]
test edx, edx
je short loc_57ff4b
cmp ecx, dword ptr [esi + 0BCh]
jne short loc_57ff41
cmp edx, dword ptr [esi + 0C0h]
je short loc_57ff4b
loc_57ff41:
mov dword ptr [esi + 054h], eax
mov byte ptr [esi + 0B8h], 1
loc_57ff4b:
movsx ecx, byte ptr [esi + 015Dh]
imul ecx, ecx, 0E2h
lea edx, [eax + eax*8]
movzx eax, byte ptr [ecx + edx*2 + unk_8ce012]
add eax, -01Bh
cmp eax, 023h
db 077h,0Eh ; ja 0x57ff79
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x580630]
dd offset loc_580630
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x580628]
dd offset loc_580628
loc_57ff79:
mov dword ptr [esi + 01B00h], 2
loc_57ff83:
mov al, byte ptr [esi + 0B8h]
test al, al
je short loc_57ffd2
movsx ecx, byte ptr ds:[unk_8ce005]
mov eax, dword ptr [esi + 054h]
cmp ecx, eax
je short loc_57ffd2
movsx edx, byte ptr [esi + 015Dh]
imul edx, edx, 0E2h
lea ecx, [eax + eax*8]
cmp byte ptr [edx + ecx*2 + unk_8ce012], 1
jne short loc_57ffbf
inc eax
mov dword ptr [esi + 054h], eax
inc dword ptr [esi + 01B04h]
loc_57ffbf:
push 03F800000h
push 0
push 3
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_57ffd2:
mov eax, dword ptr [esi + 0C0h]
mov edx, dword ptr [esi + 0BCh]
mov ecx, dword ptr [esi + 0E4h]
mov dword ptr [esi + 01AFCh], eax
mov eax, dword ptr [esi + 0E0h]
test eax, eax
mov dword ptr [esi + 01AF8h], edx
mov dword ptr [esi + 0BCh], eax
mov dword ptr [esi + 0C0h], ecx
jge short loc_580010
mov dword ptr [esi + 0BCh], 0
loc_580010:
mov eax, dword ptr ds:[unk_c17044]
cmp dword ptr [esi + 0BCh], eax
jle short loc_580023
mov dword ptr [esi + 0BCh], eax
loc_580023:
test ecx, ecx
jge short loc_580031
mov dword ptr [esi + 0C0h], 0
loc_580031:
mov eax, dword ptr ds:[unk_c17048]
cmp dword ptr [esi + 0C0h], eax
jle short loc_580044
mov dword ptr [esi + 0C0h], eax
loc_580044:
cmp byte ptr [esi + 015Dh], 026h
mov byte ptr [esp + 0Ch], 0
jne short loc_580076
mov al, byte ptr [esi + 01AEAh]
test al, al
db 0Fh,085h,06Fh,03h,00h,00h ; jne 0x5803cf
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 014h]
push edx
mov ecx, esi
call near ptr _ZN12CMenuManager23RedefineScreenUserInputEPhS0_
db 0E9h,059h,03h,00h,00h ; jmp 0x5803cf
loc_580076:
mov ecx, esi
call near ptr _ZN12CMenuManager22GetNumberOfMenuOptionsEv
cmp al, 1
jbe short loc_5800bb
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 01Ch]
push ecx
mov ecx, esi
call near ptr _ZN12CMenuManager21AdditionalOptionInputEPhS0_
mov ecx, esi
call near ptr _ZN12CMenuManager22CheckFrontEndDownInputEv
test al, al
je short loc_5800a4
mov byte ptr [esp + 01Ch], 1
jmp short loc_5800b4
loc_5800a4:
mov ecx, esi
call near ptr _ZN12CMenuManager20CheckFrontEndUpInputEv
test al, al
je short loc_5800bb
mov byte ptr [esp + 018h], 1
loc_5800b4:
mov byte ptr [esi + 0B8h], 0
loc_5800bb:
mov eax, dword ptr [esi + 054h]
test eax, eax
jne short loc_58011e
cmp byte ptr [esi + 015Dh], 029h
jne short loc_58011e
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733cc], 0
jne short loc_5800e9
cmp word ptr ds:[unk_b7315c], 0
jne short loc_5800fd
loc_5800e9:
cmp word ptr ds:[unk_b733ea], 0
jne short loc_580104
cmp word ptr ds:[unk_b7317a], 0
je short loc_580104
loc_5800fd:
mov al, byte ptr [esi + 030h]
test al, al
jl short loc_58016f
loc_580104:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 020h], 0
jne short loc_58017b
cmp word ptr [eax + 050h], 0
je short loc_58017b
jmp short loc_58016f
loc_58011e:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733cc], 0
je short loc_58013c
cmp word ptr ds:[unk_b7315c], 0
je short loc_580150
loc_58013c:
cmp word ptr ds:[unk_b733ea], 0
je short loc_580157
cmp word ptr ds:[unk_b7317a], 0
jne short loc_580157
loc_580150:
mov al, byte ptr [esi + 030h]
test al, al
jl short loc_58016f
loc_580157:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 020h], 0
je short loc_58017b
cmp word ptr [eax + 050h], 0
jne short loc_58017b
loc_58016f:
mov byte ptr [esi + 0B8h], 0
mov byte ptr [esp + 010h], 1
loc_58017b:
push 0
call near ptr _ZN4CPad6GetPadEi
mov al, byte ptr ds:[_ZN4CPad23NewMouseControllerStateE]
add esp, 4
test al, al
jne short loc_5801dd
mov al, byte ptr ds:[_ZN4CPad23OldMouseControllerStateE]
test al, al
je short loc_5801dd
mov eax, dword ptr [esi + 01B00h]
sub eax, 2
jne short loc_5801dd
cmp byte ptr [esi + 015Dh], 5
jne short loc_5801ce
fild dword ptr [esi + 0C0h]
push 043C20000h
mov ecx, esi
fstp dword ptr [esp + 024h]
call near ptr _ZN12CMenuManager8StretchYEf
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_5801dd
jmp short loc_5801d8
loc_5801ce:
mov al, byte ptr [esi + 0B8h]
test al, al
je short loc_5801dd
loc_5801d8:
mov byte ptr [esp + 010h], 1
loc_5801dd:
mov bl, byte ptr ds:[_ZN4CPad23NewMouseControllerStateE]
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
test bl, bl
db 074h,029h ; je 0x58021a
mov eax, dword ptr [esi + 01B00h]
add eax, -6
cmp eax, 9
db 077h,01Bh ; ja 0x58021a
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x58065c]
dd offset loc_58065c
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x580654]
dd offset loc_580654
loc_58020d:
push 1
jmp short loc_580213
loc_580211:
push -1
loc_580213:
mov ecx, esi
call near ptr _ZN12CMenuManager19CheckSliderMovementEa
loc_58021a:
push 0
call near ptr _ZN4CPad6GetPadEi
mov al, byte ptr ds:[_ZN4CPad23NewMouseControllerStateE]
add esp, 4
test al, al
je short loc_58023a
mov al, byte ptr ds:[_ZN4CPad23OldMouseControllerStateE]
test al, al
je near ptr loc_5802ff
loc_58023a:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733ba], 0
je short loc_58025c
cmp word ptr ds:[unk_b7314a], 0
je near ptr loc_5802ff
loc_58025c:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733bc], 0
je short loc_58027e
cmp word ptr ds:[unk_b7314c], 0
je near ptr loc_5802ff
loc_58027e:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 014h], 0
je short loc_580296
cmp word ptr [eax + 044h], 0
je short loc_5802ff
loc_580296:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr CPad__DPadRightJustDown
test al, al
jne short loc_5802ff
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad18GetAnaloguePadLeftEv
test al, al
jne short loc_5802ff
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19GetAnaloguePadRightEv
test al, al
jne short loc_5802ff
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad28GetMouseWheelForwardJustDownEv
test al, al
jne short loc_5802ff
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad29GetMouseWheelBackwardJustDownEv
test al, al
db 074h,04Fh ; je 0x58034e
loc_5802ff:
movsx ecx, byte ptr [esi + 015Dh]
mov eax, dword ptr [esi + 054h]
imul ecx, ecx, 0E2h
lea edx, [eax + eax*8]
movzx eax, byte ptr [ecx + edx*2 + unk_8ce012]
add eax, -01Bh
cmp eax, 023h
db 077h,02Ch ; ja 0x58034e
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x580674]
dd offset loc_580674
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x580668]
dd offset loc_580668
loc_580330:
push 03F800000h
push 0
push 5
jmp short loc_580344
loc_58033b:
push 03F800000h
push 0
push 1
loc_580344:
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_58034e:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 01Eh], 0
je short loc_580366
cmp word ptr [eax + 04Eh], 0
je short loc_580384
loc_580366:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733a8], 0
je short loc_5803b2
cmp word ptr ds:[unk_b73138], 0
jne short loc_5803b2
loc_580384:
mov al, byte ptr [esi + 015Dh]
cmp al, 022h
je short loc_5803b2
cmp al, 029h
je short loc_5803b2
cmp al, 010h
je short loc_5803b2
cmp al, 016h
je short loc_5803b2
cmp al, 012h
je short loc_5803b2
cmp al, 0Eh
je short loc_5803b2
cmp al, 02Bh
je short loc_5803b2
mov byte ptr [esi + 0B8h], 0
mov byte ptr [esp + 014h], 1
loc_5803b2:
mov al, byte ptr [esp + 01Ch]
test al, al
jne short loc_5803ca
mov al, byte ptr [esp + 018h]
test al, al
jne short loc_5803ca
mov al, byte ptr [esp + 010h]
test al, al
je short loc_5803cf
loc_5803ca:
mov byte ptr [esp + 014h], 0
loc_5803cf:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733ba], 0
db 0Fh,085h,0D6h,00h,00h,00h ; jne 0x5804bd
push 0
call near ptr _ZN4CPad6GetPadEi
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 8
mov ecx, eax
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
test ax, ax
db 0Fh,08Ch,0B5h,00h,00h,00h ; jl 0x5804bd
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 014h], 0
db 0Fh,085h,0A0h,00h,00h,00h ; jne 0x5804bd
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733bc], 0
jne short loc_580463
push 0
call near ptr _ZN4CPad6GetPadEi
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 8
mov ecx, eax
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
test ax, ax
jg short loc_580463
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 016h], 0
db 0Fh,084h,0ADh,00h,00h,00h ; je 0x580510
loc_580463:
mov ecx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
mov edi, dword ptr ds:[unk_ba82b4]
mov edx, ecx
sub edx, edi
cmp edx, 0C8h
db 0Fh,086h,091h,00h,00h,00h ; jbe 0x580510
movsx edx, byte ptr [esi + 015Dh]
mov eax, dword ptr [esi + 054h]
imul edx, edx, 0E2h
lea eax, [eax + eax*8]
movzx eax, byte ptr [edx + eax*2 + unk_8ce012]
add eax, -015h
cmp eax, 029h
db 077h,013h ; ja 0x5804b5
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x5806a0]
dd offset loc_5806a0
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x580698]
dd offset loc_580698
loc_5804b0:
mov byte ptr [esp + 0Ch], 1
loc_5804b5:
mov dword ptr ds:[unk_ba82b4], ecx
db 0EBh,053h ; jmp 0x580510
loc_5804bd:
mov ecx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
mov edi, dword ptr ds:[unk_ba82b0]
mov eax, ecx
sub eax, edi
cmp eax, 0C8h
db 076h,03Ch ; jbe 0x580510
movsx edx, byte ptr [esi + 015Dh]
mov eax, dword ptr [esi + 054h]
imul edx, edx, 0E2h
lea eax, [eax + eax*8]
movzx eax, byte ptr [edx + eax*2 + unk_8ce012]
add eax, -015h
cmp eax, 029h
db 077h,013h ; ja 0x58050a
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x5806d4]
dd offset loc_5806d4
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x5806cc]
dd offset loc_5806cc
loc_580505:
mov byte ptr [esp + 0Ch], 0FFh
loc_58050a:
mov dword ptr ds:[unk_ba82b0], ecx
loc_580510:
push 0
call near ptr _ZN4CPad6GetPadEi
mov al, byte ptr ds:[unk_b7341b]
add esp, 4
test al, al
pop edi
pop ebx
je short loc_58053e
mov al, byte ptr ds:[unk_b7342f]
test al, al
jne short loc_58053e
cmp byte ptr [esi + 015Dh], 5
je short loc_580568
mov byte ptr [esp + 4], 1
jmp short loc_580568
loc_58053e:
push 0
call near ptr _ZN4CPad6GetPadEi
mov al, byte ptr ds:[unk_b7341c]
add esp, 4
test al, al
je short loc_580568
mov al, byte ptr ds:[unk_b73430]
test al, al
jne short loc_580568
cmp byte ptr [esi + 015Dh], 5
je short loc_580568
mov byte ptr [esp + 4], 0FFh
loc_580568:
mov ecx, esi
call near ptr _ZN12CMenuManager23CheckFrontEndRightInputEv
test al, al
je short loc_580581
mov byte ptr [esi + 0B8h], 0
mov byte ptr [esp + 4], 1
jmp short loc_5805a2
loc_580581:
mov ecx, esi
call near ptr _ZN12CMenuManager22CheckFrontEndLeftInputEv
test al, al
je short loc_58059a
mov byte ptr [esi + 0B8h], 0
mov byte ptr [esp + 4], 0FFh
jmp short loc_5805a2
loc_58059a:
mov al, byte ptr [esp + 4]
test al, al
db 074h,05Eh ; je 0x580600
loc_5805a2:
mov al, byte ptr [esi + 015Dh]
cmp al, 3
je short loc_5805c0
cmp al, 01Ah
je short loc_5805c0
cmp al, 4
je short loc_5805c0
cmp al, 01Bh
je short loc_5805c0
cmp al, 024h
je short loc_5805c0
cmp al, 027h
db 075h,040h ; jne 0x580600
loc_5805c0:
movsx ecx, al
mov eax, dword ptr [esi + 054h]
imul ecx, ecx, 0E2h
lea edx, [eax + eax*8]
movzx eax, byte ptr [ecx + edx*2 + unk_8ce012]
add eax, -2
cmp eax, 03Ch
db 077h,0Eh ; ja 0x5805ed
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x580708]
dd offset loc_580708
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x580700]
dd offset loc_580700
loc_5805ed:
push 03F800000h
push 0
push 1
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_580600:
mov ecx, dword ptr [esp + 4]
mov edx, dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 8]
push ecx
mov ecx, dword ptr [esp + 014h]
push edx
mov edx, dword ptr [esp + 01Ch]
push eax
push ecx
push edx
mov ecx, esi
call near ptr _ZN12CMenuManager16ProcessUserInputEhhhha
loc_580620:
pop esi
add esp, 018h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_580628:
dd offset loc_57ff83
dd offset loc_57ff79
loc_580630:
db 00h,00h,00h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,00h,00h
loc_580654:
dd offset loc_58020d
dd offset loc_580211
loc_58065c:
db 00h,01h,00h,01h,00h,01h,00h,01h,00h,01h,08Bh,0FFh
loc_580668:
dd offset loc_58033b
dd offset loc_580330
dd offset loc_58034e
loc_580674:
db 00h,00h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h
db 02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h
db 02h,02h,00h,00h
loc_580698:
dd offset loc_5804b0
dd offset loc_5804b5
loc_5806a0:
db 00h,01h,01h,01h,01h,01h,00h,00h,00h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,00h,00h,08Bh,0FFh
loc_5806cc:
dd offset loc_580505
dd offset loc_58050a
loc_5806d4:
db 00h,01h,01h,01h,01h,01h,00h,00h,00h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,00h,00h,08Bh,0FFh
loc_580700:
dd offset loc_580600
dd offset loc_5805ed
loc_580708:
db 00h,01h,01h,00h,01h,00h,00h,00h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,01h,00h,00h,00h,01h,01h,00h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,00h,01h,01h,01h,00h,00h,090h,090h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
