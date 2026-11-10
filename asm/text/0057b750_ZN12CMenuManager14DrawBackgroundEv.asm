.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern _ZN16CUserTracksStuff15InitializeUtraxEv:near
extern RenderFontBuffer:near
extern _Z14DefinedState2dv:near
extern _Z19RsCameraBeginUpdateP8RwCamera:near
extern _ZN12CMenuManager13SetHelperTextEi:near
extern _ZN12CMenuManager15ResetHelperTextEv:near
extern _ZN12CMenuManager17DisplayHelperTextEPc:near
extern _ZN12CMenuManager17DrawStandardMenusEh:near
extern _ZN12CMenuManager18DrawQuitGameScreenEv:near
extern _ZN12CMenuManager18SmallMessageScreenEPKc:near
extern _ZN12CMenuManager25DrawControllerSetupScreenEv:near
extern _ZN12CMenuManager8PrintMapEv:near
extern _ZN12CMenuManager8StretchXEf:near
extern _ZN12CMenuManager8StretchYEf:near
extern _ZN4CPad17GetEscapeJustDownEv:near
extern _ZN4CPad23NewMouseControllerStateE:byte
extern _ZN4CPad6GetPadEi:near
extern _ZN5CFont12InitPerFrameEv:near
extern _ZN5CFont16RenderFontBufferEv:near
extern _ZN5CRGBAC2Ehhhh:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer31m_snTimeInMillisecondsPauseModeE:byte
extern _ZN9CSprite2d12InitPerFrameEv:near
extern _ZN9CSprite2d16SetRecipNearClipEv:near
extern _ZN9CSprite2d4DrawERK5CRectRK5CRGBA:near
extern _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA:near
extern __ftol2:near
extern _ZN16CUserTracksStuff16startUtraxThreadEv:near
extern aFea_smp:byte
extern aFec_er2:byte
extern aFec_er3:byte
extern aFec_eri:byte
extern unk_859070:byte
extern unk_859520:byte
extern unk_859f80:byte
extern unk_865324:byte
extern unk_865550:byte
extern unk_865554:byte
extern unk_865558:byte
extern unk_86555c:byte
extern unk_865560:byte
extern unk_8cdffa:byte
extern unk_8cdffc:byte
extern unk_8ce000:byte
extern unk_b6b988:byte
extern unk_b73138:byte
extern unk_b733a8:byte
extern unk_ba8288:byte
extern unk_ba828c:byte
extern unk_ba8290:byte
extern unk_ba8294:byte
extern unk_ba8298:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern userTracksStuff:byte
public _ZN12CMenuManager14DrawBackgroundEv
public loc_57b77e
public loc_57b782
public loc_57b786
public loc_57b78a
public loc_57b78e
public loc_57b792
public loc_57b796
public loc_57b79a
public loc_57b79c
public loc_57b7e8
public loc_57b84b
public loc_57b86b
public loc_57b8b6
public loc_57b910
public loc_57b92b
public loc_57b943
public loc_57b96e
public loc_57ba02
public loc_57ba42
public loc_57ba5f
public loc_57ba66
public loc_57ba6b
public loc_57ba92
public loc_57baa8
public loc_57bb06
public loc_57bb55
public loc_57bb9e
public loc_57bbaa
public loc_57bc03
public loc_57bc19
public loc_57bc41
public loc_57bc96
public loc_57bcbc
public loc_57bccd
public loc_57bce3
public loc_57bcef
public loc_57bd03
public loc_57bd0f
public loc_57bd1f
public loc_57bd2b
public loc_57bd3a
public loc_57bd46
public loc_57bd8c
public loc_57bd98
public loc_57bdc3
public loc_57bdd2
public loc_57bdde
public loc_57bdf8
public loc_57be59
public loc_57be91
public loc_57bec4
public loc_57bed9
public loc_57bf06
public loc_57bf1b
public loc_57bf20
public loc_57bf3b
public loc_57bf3d
public loc_57bf52
public loc_57bf62
public loc_57c135
public loc_57c223
public loc_57c226
public loc_57c22c
public loc_57c24c
public loc_57c274
.text segment byte public use32 'CODE'
_ZN12CMenuManager14DrawBackgroundEv:
sub esp, 030h
push esi
mov esi, ecx
mov al, byte ptr [esi + 015Ch]
test al, al
db 0Fh,084h,0C2h,0Ah,00h,00h ; je 0x57c226
movsx eax, byte ptr [esi + 015Dh]
cmp eax, 027h
db 077h,02Ah ; ja 0x57b79a
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x57c24c]
dd offset loc_57c24c
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x57c22c]
dd offset loc_57c22c
loc_57b77e:
xor al, al
jmp short loc_57b79c
loc_57b782:
mov al, 0Dh
jmp short loc_57b79c
loc_57b786:
mov al, 0Eh
jmp short loc_57b79c
loc_57b78a:
mov al, 0Fh
jmp short loc_57b79c
loc_57b78e:
mov al, 011h
jmp short loc_57b79c
loc_57b792:
mov al, 010h
jmp short loc_57b79c
loc_57b796:
mov al, 012h
jmp short loc_57b79c
loc_57b79a:
mov al, 013h
loc_57b79c:
test al, al
push ebx
push ebp
push edi
mov edi, dword ptr ds:[unk_c17044]
mov byte ptr ds:[unk_ba8298], al
mov dword ptr [esp + 020h], 049742400h
mov dword ptr [esp + 02Ch], 049742400h
mov dword ptr [esp + 028h], 0C9742400h
mov dword ptr [esp + 024h], 0C9742400h
db 0Fh,084h,09Ch,01h,00h,00h ; je 0x57b96e
movzx eax, al
add eax, -0Dh
cmp eax, 6
db 0Fh,087h,08Dh,01h,00h,00h ; ja 0x57b96e
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x57c274]
dd offset loc_57c274
loc_57b7e8:
fild dword ptr ds:[unk_c17044]
push 043800000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
fsubr dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 038h], ecx
push 043800000h
mov ecx, esi
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 040h], 0
call near ptr _ZN12CMenuManager8StretchYEf
mov edx, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 038h]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
jmp near ptr loc_57b96e
loc_57b84b:
fild dword ptr ds:[unk_c17044]
push 043800000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
push 043800000h
jmp near ptr loc_57b92b
loc_57b86b:
mov eax, edi
cdq
sub eax, edx
sar eax, 1
mov dword ptr [esp + 014h], eax
push 043000000h
fild dword ptr [esp + 018h]
mov ecx, esi
fstp dword ptr [esp + 018h]
call near ptr _ZN12CMenuManager8StretchXEf
fsubr dword ptr [esp + 014h]
push 043000000h
mov dword ptr [esp + 040h], 0
fstp dword ptr [esp + 034h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 014h]
push 043800000h
fstp dword ptr [esp + 03Ch]
jmp near ptr loc_57b943
loc_57b8b6:
fild dword ptr ds:[unk_c17044]
push 043800000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
fsubr dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
push 043800000h
mov dword ptr [esp + 040h], 0
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 03Ch], edx
call near ptr _ZN12CMenuManager8StretchYEf
mov eax, dword ptr [esp + 030h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
jmp short loc_57b96e
loc_57b910:
fild dword ptr ds:[unk_c17044]
push 043960000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
push 043480000h
loc_57b92b:
fsubr dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 03Ch], eax
fstp dword ptr [esp + 034h]
loc_57b943:
mov ecx, esi
call near ptr _ZN12CMenuManager8StretchYEf
mov ecx, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 038h]
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
loc_57b96e:
mov edx, dword ptr ds:[unk_c17048]
add edi, 5
mov dword ptr [esp + 014h], edi
fild dword ptr [esp + 014h]
add edx, 5
push 0FFh
xor ebp, ebp
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 03Ch]
fild dword ptr [esp + 018h]
push ebp
push ebp
push ebp
fstp dword ptr [esp + 044h]
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 040h], 0C0A00000h
mov dword ptr [esp + 04Ch], 0C0A00000h
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea eax, [esp + 034h]
push eax
call near ptr _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA
mov al, byte ptr ds:[unk_ba8298]
add esp, 8
test al, al
je short loc_57ba02
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
movzx edx, byte ptr ds:[unk_ba8298]
push eax
lea ecx, [esp + 024h]
push ecx
lea ecx, [esi + edx*4 + 0F8h]
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
loc_57ba02:
mov al, byte ptr [esi + 015Dh]
mov ebx, 5
db 03Ah,0C3h ; cmp al, bl
jne short loc_57ba42
mov ecx, dword ptr [esi + 068h]
mov eax, dword ptr [esi + 064h]
mov edx, dword ptr [esi + 06Ch]
mov dword ptr [esp + 010h], ecx
mov ecx, esi
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], edx
call near ptr _ZN12CMenuManager8PrintMapEv
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esi + 064h], eax
mov dword ptr [esi + 068h], ecx
mov dword ptr [esi + 06Ch], edx
loc_57ba42:
mov al, byte ptr [esi + 015Dh]
cmp al, 026h
mov edi, 1
mov ecx, esi
je short loc_57ba66
cmp al, 02Bh
je short loc_57ba5f
push edi
call near ptr _ZN12CMenuManager17DrawStandardMenusEh
jmp short loc_57ba6b
loc_57ba5f:
call near ptr _ZN12CMenuManager18DrawQuitGameScreenEv
jmp short loc_57ba6b
loc_57ba66:
call near ptr _ZN12CMenuManager25DrawControllerSetupScreenEv
loc_57ba6b:
mov cl, byte ptr [esi + 01AEAh]
test cl, cl
je near ptr loc_57bc19
test byte ptr ds:[unk_ba8294], 1
mov eax, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
jne short loc_57ba92
or dword ptr ds:[unk_ba8294], edi
mov dword ptr ds:[unk_ba8290], eax
loc_57ba92:
mov dl, byte ptr ds:[unk_ba828c]
test dl, dl
je short loc_57baa8
mov dword ptr ds:[unk_ba8290], eax
mov byte ptr ds:[unk_ba828c], 0
loc_57baa8:
movsx eax, cl
dec eax
je near ptr loc_57bb55
dec eax
je short loc_57bb06
mov eax, dword ptr ds:[Camera]
push eax
call near ptr _Z19RsCameraBeginUpdateP8RwCamera
add esp, 4
test eax, eax
je near ptr loc_57bbaa
call near ptr _ZN9CSprite2d16SetRecipNearClipEv
call near ptr _ZN9CSprite2d12InitPerFrameEv
call near ptr _ZN5CFont12InitPerFrameEv
call near ptr _Z14DefinedState2dv
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push offset aFec_eri
jmp near ptr loc_57bb9e
loc_57bb06:
mov ecx, dword ptr ds:[Camera]
push ecx
call near ptr _Z19RsCameraBeginUpdateP8RwCamera
add esp, 4
test eax, eax
je near ptr loc_57bbaa
call near ptr _ZN9CSprite2d16SetRecipNearClipEv
call near ptr _ZN9CSprite2d12InitPerFrameEv
call near ptr _ZN5CFont12InitPerFrameEv
call near ptr _Z14DefinedState2dv
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push offset aFec_er2
jmp short loc_57bb9e
loc_57bb55:
mov edx, dword ptr ds:[Camera]
push edx
call near ptr _Z19RsCameraBeginUpdateP8RwCamera
add esp, 4
test eax, eax
je short loc_57bbaa
call near ptr _ZN9CSprite2d16SetRecipNearClipEv
call near ptr _ZN9CSprite2d12InitPerFrameEv
call near ptr _ZN5CFont12InitPerFrameEv
call near ptr _Z14DefinedState2dv
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push offset aFec_er3
loc_57bb9e:
mov ecx, esi
call near ptr _ZN12CMenuManager18SmallMessageScreenEPKc
call near ptr RenderFontBuffer
loc_57bbaa:
call near ptr RenderFontBuffer
mov eax, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
sub eax, dword ptr ds:[unk_ba8290]
cmp eax, 01B58h
ja short loc_57bc03
movzx ecx, byte ptr [esi + 0EAh]
push ecx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733a8], bp
je near ptr loc_57c223
cmp word ptr ds:[unk_b73138], bp
jne near ptr loc_57c223
mov edx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
sub edx, dword ptr ds:[unk_ba8290]
cmp edx, 03E8h
jbe near ptr loc_57c223
loc_57bc03:
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 01AEAh], 0
mov byte ptr ds:[unk_ba828c], 1
pop esi
add esp, 030h
ret
loc_57bc19:
mov al, byte ptr [esi + 01AEBh]
test al, al
je near ptr loc_57bf62
test byte ptr ds:[unk_ba8294], 2
jne short loc_57bc41
or dword ptr ds:[unk_ba8294], 2
mov eax, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
mov dword ptr ds:[unk_ba8288], eax
loc_57bc41:
mov ecx, dword ptr ds:[Camera]
push ecx
call near ptr _Z19RsCameraBeginUpdateP8RwCamera
add esp, 4
test eax, eax
je short loc_57bc96
call near ptr _ZN9CSprite2d16SetRecipNearClipEv
call near ptr _ZN9CSprite2d12InitPerFrameEv
call near ptr _ZN5CFont12InitPerFrameEv
call near ptr _Z14DefinedState2dv
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push offset aFea_smp
mov ecx, esi
call near ptr _ZN12CMenuManager18SmallMessageScreenEPKc
call near ptr RenderFontBuffer
loc_57bc96:
test byte ptr ds:[_ZN6CTimer14m_FrameCounterE], 4
je short loc_57bccd
mov eax, dword ptr ds:[unk_8ce000]
sub eax, dword ptr ds:[unk_8cdffc]
cmp eax, 0172h
mov dword ptr ds:[unk_8ce000], eax
jl short loc_57bcbc
mov dword ptr ds:[unk_8cdffc], edi
loc_57bcbc:
cmp eax, 010Eh
jg short loc_57bccd
mov dword ptr ds:[unk_8cdffc], 0FFFFFFFFh
loc_57bccd:
mov ecx, dword ptr ds:[unk_c17048]
cmp ecx, 01C0h
jne short loc_57bce3
fld dword ptr ds:[unk_859f80]
jmp short loc_57bcef
loc_57bce3:
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_865560]
loc_57bcef:
mov eax, dword ptr ds:[unk_c17044]
cmp eax, 0280h
jne short loc_57bd03
fld dword ptr ds:[unk_86555c]
jmp short loc_57bd0f
loc_57bd03:
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_865558]
loc_57bd0f:
cmp ecx, 01C0h
jne short loc_57bd1f
fld dword ptr ds:[unk_865554]
jmp short loc_57bd2b
loc_57bd1f:
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_865324]
loc_57bd2b:
cmp eax, 0280h
jne short loc_57bd3a
fld dword ptr ds:[unk_859070]
jmp short loc_57bd46
loc_57bd3a:
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_865550]
loc_57bd46:
fstp dword ptr [esp + 030h]
push 0FFh
push 032h
fstp dword ptr [esp + 044h]
push 032h
push 032h
fstp dword ptr [esp + 048h]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 044h]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea edx, [esp + 034h]
push edx
call near ptr _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA
mov eax, dword ptr ds:[unk_c17048]
add esp, 8
cmp eax, 01C0h
jne short loc_57bd8c
fld dword ptr ds:[unk_859f80]
jmp short loc_57bd98
loc_57bd8c:
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_865560]
loc_57bd98:
mov ecx, dword ptr ds:[unk_8ce000]
add ecx, 5
mov dword ptr [esp + 018h], ecx
mov ecx, dword ptr ds:[unk_c17044]
fild dword ptr [esp + 018h]
cmp ecx, 0280h
je short loc_57bdc3
fimul dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
loc_57bdc3:
cmp eax, 01C0h
jne short loc_57bdd2
fld dword ptr ds:[unk_865554]
jmp short loc_57bdde
loc_57bdd2:
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_865324]
loc_57bdde:
cmp ecx, 0280h
fild dword ptr ds:[unk_8ce000]
je short loc_57bdf8
fimul dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
loc_57bdf8:
fstp dword ptr [esp + 030h]
push 0FFh
push 0E1h
fstp dword ptr [esp + 044h]
push 0E1h
push 0E1h
fstp dword ptr [esp + 048h]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 044h]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea edx, [esp + 034h]
push edx
call near ptr _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA
add esp, 8
call near ptr RenderFontBuffer
mov ecx, esi
call near ptr _ZN12CMenuManager15ResetHelperTextEv
mov al, byte ptr ds:[unk_8cdffa]
test al, al
je short loc_57be59
mov eax, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
mov dword ptr ds:[unk_ba8288], eax
mov byte ptr ds:[unk_8cdffa], 0
loc_57be59:
mov ecx, offset userTracksStuff
call near ptr _ZN16CUserTracksStuff16startUtraxThreadEv
test al, al
jne short loc_57be91
movzx ecx, byte ptr [esi + 0EAh]
push ecx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr ds:[unk_b733a8], bp
je near ptr loc_57c223
cmp word ptr ds:[unk_b73138], bp
jne near ptr loc_57c223
loc_57be91:
mov edx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
sub edx, dword ptr ds:[unk_ba8288]
cmp edx, 0BB8h
ja short loc_57bec4
movzx eax, byte ptr [esi + 0EAh]
push eax
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17GetEscapeJustDownEv
test al, al
je near ptr loc_57c223
loc_57bec4:
mov eax, dword ptr ds:[unk_b6b988]
cmp eax, 2
jl short loc_57bf06
cmp eax, 3
jg short loc_57bed9
mov dword ptr ds:[unk_b6b988], ebp
loc_57bed9:
cmp eax, 2
jne short loc_57bf06
movzx ecx, byte ptr [esi + 0EAh]
push ecx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17GetEscapeJustDownEv
test al, al
jne short loc_57bf06
mov ecx, offset userTracksStuff
call near ptr _ZN16CUserTracksStuff15InitializeUtraxEv
push ebx
jmp short loc_57bf3d
loc_57bf06:
mov eax, dword ptr ds:[unk_b6b988]
cmp eax, 2
jl short loc_57bf1b
cmp eax, 3
jg short loc_57bf20
mov dword ptr ds:[unk_b6b988], ebp
loc_57bf1b:
cmp eax, 3
je short loc_57bf3b
loc_57bf20:
movzx edx, byte ptr [esi + 0EAh]
push edx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17GetEscapeJustDownEv
test al, al
je short loc_57bf52
loc_57bf3b:
push 4
loc_57bf3d:
mov ecx, esi
mov byte ptr [esi + 01AEBh], 0
mov byte ptr ds:[unk_8cdffa], 1
call near ptr _ZN12CMenuManager13SetHelperTextEi
loc_57bf52:
push ebp
mov ecx, esi
call near ptr _ZN12CMenuManager17DisplayHelperTextEPc
pop edi
pop ebp
pop ebx
pop esi
add esp, 030h
ret
loc_57bf62:
mov al, byte ptr [esi + 0B8h]
test al, al
je near ptr loc_57c223
call near ptr _ZN5CFont16RenderFontBufferEv
push 042700000h
mov ecx, esi
call near ptr _ZN12CMenuManager8StretchYEf
call near ptr __ftol2
fild dword ptr ds:[unk_c17048]
push 042700000h
mov ecx, esi
fstp dword ptr [esp + 01Ch]
mov edi, eax
call near ptr _ZN12CMenuManager8StretchYEf
fsubr dword ptr [esp + 018h]
call near ptr __ftol2
push 042700000h
mov ecx, esi
mov ebp, eax
call near ptr _ZN12CMenuManager8StretchXEf
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push 042700000h
mov ecx, esi
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], eax
call near ptr _ZN12CMenuManager8StretchXEf
fsubr dword ptr [esp + 018h]
call near ptr __ftol2
mov dword ptr [esp + 018h], eax
cmp byte ptr [esi + 015Dh], bl
jne near ptr loc_57c135
movzx eax, byte ptr [esi + 0EAh]
mov bl, byte ptr ds:[_ZN4CPad23NewMouseControllerStateE]
push eax
call near ptr _ZN4CPad6GetPadEi
add esp, 4
test bl, bl
je near ptr loc_57c135
mov eax, dword ptr [esi + 0C0h]
cmp eax, edi
mov dword ptr [esp + 01Ch], eax
jle near ptr loc_57c135
cmp eax, ebp
jge near ptr loc_57c135
mov eax, dword ptr [esi + 0BCh]
cmp eax, dword ptr [esp + 014h]
mov dword ptr [esp + 010h], eax
jle near ptr loc_57c135
cmp eax, dword ptr [esp + 018h]
jge near ptr loc_57c135
fild dword ptr [esp + 010h]
push 040C00000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 040400000h
fstp dword ptr [esp + 034h]
fild dword ptr [esp + 020h]
fstp dword ptr [esp + 018h]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 041C00000h
fstp dword ptr [esp + 040h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 041A80000h
fstp dword ptr [esp + 03Ch]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 032h
push 064h
push 064h
fstp dword ptr [esp + 040h]
push 064h
lea ecx, [esp + 02Ch]
lea edi, [esi + 0158h]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea ecx, [esp + 034h]
push ecx
mov ecx, edi
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
fild dword ptr [esi + 0BCh]
push 041900000h
mov ecx, esi
fst dword ptr [esp + 014h]
fstp dword ptr [esp + 034h]
fild dword ptr [esi + 0C0h]
fst dword ptr [esp + 018h]
fstp dword ptr [esp + 040h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 041900000h
fstp dword ptr [esp + 03Ch]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 0FFh
push 0FFh
push 0FFh
fstp dword ptr [esp + 040h]
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea edx, [esp + 034h]
push edx
mov ecx, edi
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
pop edi
pop ebp
pop ebx
pop esi
add esp, 030h
ret
loc_57c135:
fild dword ptr [esi + 0BCh]
push 040C00000h
mov ecx, esi
fstp dword ptr [esp + 014h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 040400000h
fstp dword ptr [esp + 034h]
fild dword ptr [esi + 0C0h]
fstp dword ptr [esp + 018h]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 041C00000h
fstp dword ptr [esp + 040h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 041A80000h
fstp dword ptr [esp + 03Ch]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 032h
push 064h
push 064h
fstp dword ptr [esp + 040h]
push 064h
lea ecx, [esp + 02Ch]
lea edi, [esi + 0154h]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea eax, [esp + 034h]
push eax
mov ecx, edi
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
fild dword ptr [esi + 0BCh]
push 041900000h
mov ecx, esi
fst dword ptr [esp + 014h]
fstp dword ptr [esp + 034h]
fild dword ptr [esi + 0C0h]
fst dword ptr [esp + 018h]
fstp dword ptr [esp + 040h]
call near ptr _ZN12CMenuManager8StretchXEf
fadd dword ptr [esp + 010h]
push 041900000h
fstp dword ptr [esp + 03Ch]
call near ptr _ZN12CMenuManager8StretchYEf
fadd dword ptr [esp + 014h]
push 0FFh
push 0FFh
push 0FFh
fstp dword ptr [esp + 040h]
push 0FFh
lea ecx, [esp + 02Ch]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
lea ecx, [esp + 034h]
push ecx
mov ecx, edi
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
loc_57c223:
pop edi
pop ebp
pop ebx
loc_57c226:
pop esi
add esp, 030h
ret
nop
loc_57c22c:
dd offset loc_57b78a
dd offset loc_57b786
dd offset loc_57b782
dd offset loc_57b792
dd offset loc_57b796
dd offset loc_57b77e
dd offset loc_57b78e
dd offset loc_57b79a
loc_57c24c:
db 00h,01h,02h,03h,04h,05h,07h,07h,07h,02h,02h,07h,07h,07h,07h,07h
db 02h,07h,07h,07h,07h,07h,07h,07h,07h,07h,01h,04h,00h,07h,07h,07h
db 07h,01h,07h,00h,06h,07h,05h,06h
loc_57c274:
dd offset loc_57b7e8
dd offset loc_57b84b
dd offset loc_57b8b6
dd offset loc_57b86b
dd offset loc_57b8b6
dd offset loc_57b7e8
dd offset loc_57b910
.text ends
end
