.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCreepingFire__TryToStartFireAtCoors:near
extern CVector__Scale_1:near
extern _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh:near
extern _ZN10FxSystem_c11PlayAndKillEv:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld16TriggerExplosionERK7CVectorffP7CEntityS4_bf:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _rand:near
extern _vectorOpPlus:near
extern aExplosion_fuel:byte
extern fZero:byte
extern g_fxMan:byte
extern random:near
extern randomf:near
extern sub_565610:near
extern sub_5659f0:near
extern sub_56b910:near
extern unk_858b38:byte
extern unk_858c54:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858cdc:byte
extern unk_859948:byte
extern unk_c88980:byte
extern unk_c89140:byte
public _ZN10CExplosion6UpdateEv
public loc_737630
public loc_737687
public loc_73768b
public loc_7376b1
public loc_7376e6
public loc_73770c
public loc_737794
public loc_737797
public loc_7377db
public loc_737856
public loc_7378c9
public loc_7378ff
public loc_737902
public loc_737936
public loc_7379e0
public loc_7379e6
public loc_7379f3
public loc_7379f7
public loc_737a31
public loc_737a50
public loc_737a74
public loc_737af0
public loc_737afd
public loc_737b18
public loc_737b24
.text segment byte public use32 'CODE'
_ZN10CExplosion6UpdateEv:
sub esp, 08Ch
push ebx
push ebp
push esi
push edi
mov esi, offset unk_c88980
nop
loc_737630:
mov al, byte ptr [esi - 8]
test al, al
db 0Fh,084h,0C2h,04h,00h,00h ; je 0x737afd
mov eax, dword ptr [esi]
test eax, eax
je short loc_7376b1
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], eax
db 0Fh,086h,0B0h,04h,00h,00h ; jbe 0x737afd
fld dword ptr [esi + 4]
mov dword ptr [esi], 0
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
db 0Fh,08Bh,096h,04h,00h,00h ; jnp 0x737afd
mov eax, dword ptr [esi - 030h]
cmp eax, 2
je short loc_737687
cmp eax, 5
je short loc_737687
cmp eax, 8
je short loc_737687
cmp eax, 9
je short loc_737687
cmp eax, 0Ah
je short loc_737687
xor al, al
jmp short loc_73768b
loc_737687:
xor eax, eax
mov al, 1
loc_73768b:
mov ecx, dword ptr [esi - 0Ch]
mov edx, dword ptr [esi - 018h]
push ecx
mov ecx, dword ptr [esi + 4]
push eax
mov eax, dword ptr [esi - 014h]
push edx
mov edx, dword ptr [esi - 020h]
push eax
push ecx
push edx
lea eax, [esi - 02Ch]
push eax
call near ptr _ZN6CWorld16TriggerExplosionERK7CVectorffP7CEntityS4_bf
add esp, 01Ch
db 0E9h,04Ch,04h,00h,00h ; jmp 0x737afd
loc_7376b1:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
fmul dword ptr [esi - 01Ch]
lea edi, [esi - 02Ch]
mov ecx, edi
mov ebx, dword ptr [ecx]
mov ebp, dword ptr [ecx + 4]
mov edx, dword ptr [ecx + 8]
fadd dword ptr [esi - 020h]
mov dword ptr [esp + 06Ch], edx
fstp dword ptr [esi - 020h]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jge short loc_7376e6
fadd dword ptr ds:[unk_858c54]
loc_7376e6:
fsubr dword ptr [esi - 010h]
call near ptr __ftol2
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esi - 030h]
cmp eax, 9
db 0Fh,087h,0E8h,02h,00h,00h ; ja 0x7379e6
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x737b24]
dd offset loc_737b24
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x737b18]
dd offset loc_737b18
loc_73770c:
mov eax, dword ptr [esi - 014h]
test eax, eax
je near ptr loc_7377db
call near ptr _rand
test al, 01Fh
jne near ptr loc_7377db
push 03F000000h
push 0BF000000h
call near ptr randomf
fstp dword ptr [esp + 058h]
push 03F000000h
push 0BF000000h
call near ptr randomf
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 060h]
add esp, 010h
lea ecx, [esp + 014h]
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN7CVector9NormaliseEv
push 040000000h
push 03F800000h
call near ptr randomf
fstp dword ptr [esp + 4]
add esp, 4
lea ecx, [esp + 018h]
call near ptr CVector__Scale_1
mov eax, dword ptr [esi - 014h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_737794
lea eax, [ecx + 030h]
jmp short loc_737797
loc_737794:
add eax, 4
loc_737797:
push eax
lea ecx, [esp + 018h]
call near ptr _vectorOpPlus
fld dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858ca0]
mov edx, dword ptr [esp + 018h]
push 041200000h
push 0
fstp dword ptr [esp + 024h]
push 1
push 0
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 038h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr CCreepingFire__TryToStartFireAtCoors
add esp, 01Ch
loc_7377db:
test byte ptr ds:[_ZN6CTimer14m_FrameCounterE], 1
je near ptr loc_7379e6
push 0
push 1
push 0
push 03F000000h
push 03F333333h
push 03F800000h
push 041700000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 054h], 0
mov eax, dword ptr [esp + 054h]
mov dword ptr [edx], eax
mov dword ptr [esp + 058h], 0
mov ecx, dword ptr [esp + 058h]
mov dword ptr [edx + 4], ecx
sub esp, 0Ch
mov dword ptr [esp + 068h], 0
mov eax, dword ptr [esp + 068h]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 0A0h]
mov ecx, esp
mov dword ptr [ecx], ebx
mov dword ptr [ecx + 4], ebp
push 0
mov dword ptr [ecx + 8], edx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
jmp near ptr loc_7379e6
loc_737856:
test byte ptr ds:[_ZN6CTimer14m_FrameCounterE], 1
je short loc_7378c9
push 0
push 1
push 0
push 03F000000h
push 03F800000h
push 03F800000h
push 041A00000h
sub esp, 0Ch
mov eax, esp
mov dword ptr [esp + 06Ch], 0
mov ecx, dword ptr [esp + 06Ch]
mov dword ptr [eax], ecx
mov dword ptr [esp + 070h], 0
mov edx, dword ptr [esp + 070h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 074h], 0
mov ecx, dword ptr [esp + 074h]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [edi]
mov ecx, dword ptr [edi + 4]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [edi + 8]
mov dword ptr [edx + 4], ecx
push 0
mov dword ptr [edx + 8], eax
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
loc_7378c9:
cmp dword ptr [esi - 030h], 7
jne near ptr loc_7379e6
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 5
jge near ptr loc_7379e6
mov ecx, dword ptr [esi - 014h]
test ecx, ecx
je near ptr loc_7379e6
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_7378ff
add eax, 030h
jmp short loc_737902
loc_7378ff:
lea eax, [ecx + 4]
loc_737902:
mov edi, dword ptr [eax]
push 0
push 0BF800000h
push 1
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], edi
mov edi, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], edi
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esi - 018h]
push 2
push edx
push ecx
call near ptr _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh
add esp, 028h
jmp near ptr loc_7379e6
loc_737936:
mov ecx, dword ptr [esi - 018h]
mov eax, edi
mov edi, dword ptr [eax]
mov ebp, dword ptr [eax + 4]
mov ebx, dword ptr [eax + 8]
push ecx
push 040C00000h
push ebx
push ebp
push edi
call near ptr sub_565610
mov edx, dword ptr [esi - 018h]
push edx
push 040C00000h
push ebx
push ebp
push edi
call near ptr sub_5659f0
mov eax, dword ptr [esi - 018h]
push eax
push 03DCCCCCDh
push ebx
push ebp
push edi
call near ptr sub_56b910
mov al, byte ptr [esi - 8]
add esp, 03Ch
cmp al, 0Ah
jae short loc_7379e6
cmp al, 1
jne short loc_7379e6
push 0
push 0
push 1
push 0
push 0
lea eax, [esi - 02Ch]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push 0
push 1
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 05Ch], eax
fld dword ptr [esp + 05Ch]
fadd dword ptr ds:[unk_858c80]
lea ecx, [esp + 07Ch]
push ecx
mov dword ptr [esp + 05Ch], edx
lea edx, [esp + 090h]
fstp dword ptr [esp + 060h]
push edx
lea eax, [esp + 05Ch]
push 0C47A0000h
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_7379e0
mov ecx, dword ptr [esp + 078h]
mov dword ptr [esi + 8], ecx
jmp short loc_7379e6
loc_7379e0:
mov edx, dword ptr [esi - 024h]
mov dword ptr [esi + 8], edx
loc_7379e6:
mov eax, dword ptr [esp + 010h]
test eax, eax
jle short loc_7379f3
inc byte ptr [esi - 8]
jmp short loc_7379f7
loc_7379f3:
mov byte ptr [esi - 8], 0
loc_7379f7:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_859948]
call near ptr __ftol2
mov ecx, dword ptr [esi + 0Ch]
sub ecx, eax
mov eax, dword ptr [esi - 030h]
cmp eax, 4
mov dword ptr [esi + 0Ch], ecx
je short loc_737a31
cmp eax, 5
je short loc_737a31
cmp eax, 6
je short loc_737a31
cmp eax, 7
jne near ptr loc_737afd
loc_737a31:
cmp ecx, 0C8h
ja near ptr loc_737afd
lea ebp, [esi + 034h]
lea edi, [esi + 018h]
mov ebx, 3
jmp short loc_737a50
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_737a50:
fld dword ptr [ebp]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_737af0
mov eax, dword ptr [esi + 0Ch]
fild dword ptr [esi + 0Ch]
test eax, eax
jge short loc_737a74
fadd dword ptr ds:[unk_858c54]
loc_737a74:
fmul dword ptr ds:[unk_858cdc]
lea eax, [esi - 02Ch]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
fmul dword ptr [ebp + 0Ch]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
fadd dword ptr [ebp]
mov dword ptr [esp + 024h], edx
push 0
mov dword ptr [esp + 02Ch], eax
fld st(0)
push 0
fmul dword ptr [edi - 8]
lea ecx, [esp + 028h]
fld st(1)
push ecx
fmul dword ptr [edi - 4]
push offset aExplosion_fuel
mov ecx, offset g_fxMan
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr [edi]
fstp dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 068h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 038h]
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
test eax, eax
je short loc_737af0
mov ecx, eax
call near ptr _ZN10FxSystem_c11PlayAndKillEv
loc_737af0:
add ebp, 4
add edi, 0Ch
dec ebx
jne near ptr loc_737a50
loc_737afd:
add esi, 07Ch
cmp esi, offset unk_c89140
db 0Fh,08Ch,024h,0FBh,0FFh,0FFh ; jl 0x737630
pop edi
pop esi
pop ebp
pop ebx
add esp, 08Ch
ret
nop
loc_737b18:
dd offset loc_737856
dd offset loc_737936
dd offset loc_73770c
loc_737b24:
db 00h,01h,00h,00h,02h,02h,02h,00h,00h,00h,090h,090h
.text ends
end
