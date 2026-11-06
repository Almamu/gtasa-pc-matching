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
extern aTaskavoidentity:byte
extern g_ikChainMan:byte
extern sub_6181d0:near
extern unk_85eed4:byte
extern unk_86fd40:byte
extern unk_c18d48:byte
public _sub_66AB40
public loc_66ab71
public loc_66abe2
public loc_66abee
public loc_66abf1
public loc_66ac73
public loc_66acfd
public loc_66acfe
.text segment byte public use32 'CODE'
_sub_66AB40:
sub esp, 024h
push ebx
push esi
push edi
push 0
mov esi, ecx
call near ptr _ZN4CPad6GetPadEi
push -1
mov ebx, eax
call near ptr _Z13FindPlayerPedi
mov edi, dword ptr [esp + 03Ch]
add esp, 8
cmp edi, eax
jne short loc_66ab71
cmp word ptr [ebx + 010Eh], 0
je near ptr loc_66acfe
loc_66ab71:
mov ecx, edi
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
je near ptr loc_66acfe
mov al, byte ptr [esi + 050h]
mov bl, 1
db 084h,0C3h ; test bl, al
jne near ptr loc_66acfe
push edi
mov ecx, offset g_ikChainMan
call near ptr sub_6181d0
test eax, eax
jne near ptr loc_66acfe
mov eax, dword ptr [edi + 047Ch]
push 5
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne near ptr loc_66acfe
mov ecx, dword ptr [esi + 4]
test ecx, ecx
je short loc_66abe2
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0395h
je near ptr loc_66acfe
mov ecx, dword ptr [esi + 4]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03ABh
je near ptr loc_66acfe
loc_66abe2:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_66abee
add eax, 030h
jmp short loc_66abf1
loc_66abee:
lea eax, [edi + 4]
loc_66abf1:
push ebp
push eax
lea ebp, [esi + 020h]
lea eax, [esp + 020h]
push ebp
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 01Ch]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_85eed4]
fnstsw ax
test ah, 041h
jne near ptr loc_66acfd
lea ecx, [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
mov ecx, dword ptr [edi + 014h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_c18d48]
fnstsw ax
test ah, 5
jp near ptr loc_66acfd
test ecx, ecx
mov edx, dword ptr [ebp]
mov eax, dword ptr [ebp + 4]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], edx
lea eax, [ecx + 030h]
jne short loc_66ac73
lea eax, [edi + 4]
loc_66ac73:
fld dword ptr [eax + 8]
push 0
fld dword ptr [esp + 020h]
push 3
db 0DCh,0C0h ; fadd st(0), st(0)
push 01F4h
fld dword ptr [esp + 02Ch]
push 03E800000h
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
fld dword ptr [esp + 038h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 044h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
mov dword ptr [esp + 03Ch], eax
fadd st(0), st(1)
lea eax, [esp + 03Ch]
push eax
push -1
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
push 01388h
fstp st(0)
push 0
fld dword ptr [esp + 054h]
push edi
fadd st(0), st(1)
mov dword ptr [esp + 054h], ecx
push offset aTaskavoidentity
mov ecx, offset g_ikChainMan
fadd dword ptr ds:[unk_86fd40]
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 05Ch], edx
fstp st(0)
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
or byte ptr [esi + 050h], bl
loc_66acfd:
pop ebp
loc_66acfe:
pop edi
pop esi
pop ebx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
