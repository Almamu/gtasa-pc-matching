.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _Z13FindPlayerPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN4CPad6GetPadEi:near
extern _ZN7CEntity13GetIsOnScreenEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern aTaskgoto:byte
extern g_ikChainMan:byte
extern sub_6181d0:near
extern unk_85eed4:byte
extern unk_86fd40:byte
extern unk_c18d48:byte
public sub_667ad0
public loc_667b48
public loc_667b72
public loc_667b7e
public loc_667b81
public loc_667c02
public loc_667c8d
.text segment byte public use32 'CODE'
sub_667ad0:
sub esp, 024h
push ebp
push esi
push edi
push 0
mov edi, ecx
call near ptr _ZN4CPad6GetPadEi
mov esi, dword ptr [esp + 038h]
add esp, 4
mov ecx, esi
mov ebp, eax
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
je near ptr loc_667c8d
test byte ptr [edi + 01Ch], 010h
jne near ptr loc_667c8d
push esi
mov ecx, offset g_ikChainMan
call near ptr sub_6181d0
test eax, eax
jne near ptr loc_667c8d
mov eax, dword ptr [esi + 047Ch]
push 5
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne near ptr loc_667c8d
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp esi, eax
jne short loc_667b48
cmp word ptr [ebp + 010Eh], 0
je near ptr loc_667c8d
loc_667b48:
mov ecx, dword ptr [edi + 4]
test ecx, ecx
je short loc_667b72
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0395h
je near ptr loc_667c8d
mov ecx, dword ptr [edi + 4]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03ABh
je near ptr loc_667c8d
loc_667b72:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_667b7e
add eax, 030h
jmp short loc_667b81
loc_667b7e:
lea eax, [esi + 4]
loc_667b81:
push eax
lea ebp, [edi + 0Ch]
lea eax, [esp + 01Ch]
push ebp
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 018h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_85eed4]
fnstsw ax
test ah, 041h
jne near ptr loc_667c8d
lea ecx, [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esi + 014h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_c18d48]
fnstsw ax
test ah, 5
jp near ptr loc_667c8d
test ecx, ecx
mov edx, dword ptr [ebp]
mov eax, dword ptr [ebp + 4]
mov dword ptr [esp + 0Ch], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], edx
lea eax, [ecx + 030h]
jne short loc_667c02
lea eax, [esi + 4]
loc_667c02:
fld dword ptr [eax + 8]
push 0
fld dword ptr [esp + 01Ch]
push 3
db 0DCh,0C0h ; fadd st(0), st(0)
push 01F4h
fld dword ptr [esp + 028h]
push 03E800000h
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
fld dword ptr [esp + 034h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 038h], eax
fadd st(0), st(1)
lea eax, [esp + 038h]
push eax
push -1
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
push 01388h
fstp st(0)
push 0
fld dword ptr [esp + 050h]
push esi
fadd st(0), st(1)
mov dword ptr [esp + 050h], ecx
push offset aTaskgoto
mov ecx, offset g_ikChainMan
fadd dword ptr ds:[unk_86fd40]
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 058h], edx
fstp st(0)
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
or byte ptr [edi + 01Ch], 010h
loc_667c8d:
pop edi
pop esi
pop ebp
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
