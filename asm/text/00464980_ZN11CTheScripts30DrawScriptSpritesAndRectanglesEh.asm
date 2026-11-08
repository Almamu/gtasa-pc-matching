.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern FrontEndMenuManager:byte
extern _ZN11CTheScripts15IntroRectanglesE:byte
extern _ZN12CMenuManager10DrawWindowERK5CRectPch5CRGBAhh:near
extern _ZN12CMenuManager16DrawWindowedTextEfffPcS0_h:near
extern _ZN5CRGBAC2Ehhhh:near
extern _ZN9CSprite2d4DrawERK5CRectRK5CRGBA:near
extern _ZN9CSprite2d4DrawEffffffffRK5CRGBA:near
extern _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA:near
extern _ZN11CTheScripts13ScriptSpritesE:byte
extern unk_858b8c:byte
public _ZN11CTheScripts30DrawScriptSpritesAndRectanglesEh
public loc_464994
public loc_4649b0
public loc_4649d9
public loc_464a2e
public loc_464a60
public loc_464a9a
public loc_464b84
public loc_464b98
.text segment byte public use32 'CODE'
_ZN11CTheScripts30DrawScriptSpritesAndRectanglesEh:
sub esp, 048h
push ebx
mov bl, byte ptr [esp + 050h]
push esi
push edi
mov esi, offset _ZN11CTheScripts15IntroRectanglesE
mov edi, 080h
loc_464994:
cmp byte ptr [esi + 4], bl
db 0Fh,085h,0E7h,01h,00h,00h ; jne 0x464b84
mov eax, dword ptr [esi]
dec eax
cmp eax, 4
db 0Fh,087h,0DBh,01h,00h,00h ; ja 0x464b84
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x464b98]
dd offset loc_464b98
loc_4649b0:
xor eax, eax
mov al, byte ptr [esi + 034h]
lea ecx, [esi + 02Ah]
lea edx, [esi + 020h]
push eax
mov eax, dword ptr [esi + 010h]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
mov edx, dword ptr [esi + 8]
push eax
push ecx
push edx
mov ecx, offset FrontEndMenuManager
call near ptr _ZN12CMenuManager16DrawWindowedTextEfffPcS0_h
jmp near ptr loc_464b84
loc_4649d9:
fld dword ptr [esi + 0Ch]
mov eax, dword ptr [esi + 8]
push 0BEh
fstp dword ptr [esp + 034h]
fld dword ptr [esi + 010h]
push 0
fstp dword ptr [esp + 034h]
fld dword ptr [esi + 014h]
push 0
fstp dword ptr [esp + 034h]
push 0
lea ecx, [esp + 030h]
mov dword ptr [esp + 034h], eax
call near ptr _ZN5CRGBAC2Ehhhh
mov edx, dword ptr [eax]
xor ecx, ecx
mov cl, byte ptr [esi + 038h]
push 1
lea eax, [esi + 020h]
push ecx
push edx
push 0
push eax
lea ecx, [esp + 038h]
push ecx
mov ecx, offset FrontEndMenuManager
call near ptr _ZN12CMenuManager10DrawWindowERK5CRectPch5CRGBAhh
jmp near ptr loc_464b84
loc_464a2e:
fld dword ptr [esi + 0Ch]
mov edx, dword ptr [esi + 8]
fstp dword ptr [esp + 040h]
fld dword ptr [esi + 010h]
lea eax, [esi + 01Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esi + 014h]
push eax
lea ecx, [esp + 038h]
fstp dword ptr [esp + 03Ch]
push ecx
mov dword ptr [esp + 03Ch], edx
call near ptr _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA
add esp, 8
jmp near ptr loc_464b84
loc_464a60:
fld dword ptr [esi + 0Ch]
mov edx, dword ptr [esi + 8]
lea eax, [esi + 01Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esi + 010h]
push eax
lea ecx, [esp + 048h]
push ecx
movsx ecx, word ptr [esi + 6]
lea ecx, [ecx*4 + _ZN11CTheScripts13ScriptSpritesE]
fstp dword ptr [esp + 054h]
mov dword ptr [esp + 04Ch], edx
fld dword ptr [esi + 014h]
fstp dword ptr [esp + 050h]
call near ptr _ZN9CSprite2d4DrawERK5CRectRK5CRGBA
jmp near ptr loc_464b84
loc_464a9a:
fld dword ptr [esi + 010h]
lea edx, [esi + 01Ch]
fadd dword ptr [esi + 8]
push edx
sub esp, 020h
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esi + 014h]
fadd dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_858b8c]
fld st(1)
fsub dword ptr [esi + 8]
fld st(1)
fsub dword ptr [esi + 0Ch]
fld dword ptr [esi + 018h]
fcos
fld dword ptr [esi + 018h]
fsin
fstp dword ptr [esp + 034h]
fld st(0)
fmul st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul st(0), st(3)
fstp dword ptr [esp + 038h]
fmul st(0), st(2)
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 038h]
fchs
fld dword ptr [esp + 03Ch]
fchs
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 030h]
fadd st(0), st(2)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 034h]
fadd st(0), st(3)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 030h]
fadd st(0), st(1)
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 034h]
fadd st(0), st(3)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 030h]
fadd st(0), st(2)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 03Ch]
fadd st(0), st(3)
fstp dword ptr [esp + 8]
fsub dword ptr [esp + 030h]
fadd st(0), st(1)
fstp dword ptr [esp + 4]
movsx ecx, word ptr [esi + 6]
fstp st(0)
fld dword ptr [esp + 040h]
lea ecx, [ecx*4 + _ZN11CTheScripts13ScriptSpritesE]
fadd dword ptr [esp + 034h]
fadd st(0), st(1)
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN9CSprite2d4DrawEffffffffRK5CRGBA
loc_464b84:
add esi, 03Ch
dec edi
db 0Fh,085h,06h,0FEh,0FFh,0FFh ; jne 0x464994
pop edi
pop esi
pop ebx
add esp, 048h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_464b98:
dd offset loc_4649b0
dd offset loc_4649d9
dd offset loc_464a2e
dd offset loc_464a60
dd offset loc_464a9a
nop
nop
nop
nop
.text ends
end
