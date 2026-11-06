.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CBulletTraces__AddTrace:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern g_blendDistInv_:byte
extern unk_858b3c:byte
extern unk_858c7c:byte
extern unk_858ca0:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
public sub_726af0
public loc_726b2e
public loc_726b7e
public loc_726b9c
public loc_726ba6
public loc_726bec
public loc_726cd5
public loc_726cd9
public loc_726d33
.text segment byte public use32 'CODE'
sub_726af0:
sub esp, 034h
push esi
push -1
call near ptr _Z13FindPlayerPedi
mov esi, dword ptr [esp + 04Ch]
add esp, 4
cmp esi, eax
je short loc_726b2e
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_726bec
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp eax, esi
jne near ptr loc_726bec
loc_726b2e:
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
mov ax, word ptr [eax + unk_b6f1a8]
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_726b7e
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_726b7e
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
je short loc_726b7e
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_726b7e
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_726b7e
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_726b7e
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_726b7e
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_726b7e
db 066h,03Dh,034h,00h ; cmp ax, 0x34
je short loc_726b7e
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
jne short loc_726bec
loc_726b7e:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_726b9c
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
jmp short loc_726ba6
loc_726b9c:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
loc_726ba6:
add eax, 044h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], edx
fld dword ptr [esp + 018h]
mov dword ptr [esp + 014h], ecx
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jnp near ptr loc_726d33
loc_726bec:
mov eax, dword ptr [esp + 040h]
mov esi, dword ptr [esp + 03Ch]
fld dword ptr [eax]
fsub dword ptr [esi]
lea ecx, [esp + 8]
fstp dword ptr [esp + 8]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fst dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
call near ptr _rand
mov dword ptr [esp + 4], eax
fild dword ptr [esp + 4]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 8]
fmul st(0), st(1)
fld dword ptr [esp + 0Ch]
fmul st(0), st(2)
fld dword ptr [esp + 010h]
fmul st(0), st(3)
fstp dword ptr [esp + 034h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 014h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 034h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 048h]
fsub st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 4], eax
fild dword ptr [esp + 4]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr ds:[unk_858ca0]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 5
jp short loc_726cd5
call near ptr _rand
mov dword ptr [esp + 048h], eax
fild dword ptr [esp + 048h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr ds:[unk_858ca0]
jmp short loc_726cd9
loc_726cd5:
fld dword ptr [esp + 048h]
loc_726cd9:
fld dword ptr [esp + 8]
push 046h
fmul st(0), st(1)
push 012Ch
fld dword ptr [esp + 014h]
push 03C23D70Ah
fmul st(0), st(2)
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 024h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
push edx
fmul st(0), st(2)
fstp dword ptr [esp + 03Ch]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 040h]
fstp st(0)
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 048h]
call near ptr CBulletTraces__AddTrace
add esp, 014h
loc_726d33:
pop esi
add esp, 034h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
