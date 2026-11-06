.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CCollision10DistToLineEPK7CVectorS2_S2_:near
extern _ZN10CCullZones19CurrentFlags_CameraE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern unk_858628:byte
extern unk_858c58:byte
extern unk_b6f02c:byte
extern unk_b6f038:byte
extern unk_b6f03c:byte
extern unk_c81334:byte
extern unk_c81424:byte
extern unk_c81428:byte
extern unk_c8142c:byte
extern unk_c81430:byte
extern unk_c81434:byte
extern unk_c81438:byte
extern unk_c8143c:byte
public _ZN8CWeather18UpdateInTunnelnessEv
public loc_72b66b
public loc_72b6a4
public loc_72b6be
public loc_72b742
public loc_72b76c
public loc_72b798
public loc_72b79a
public loc_72b7c4
public loc_72b7c6
public loc_72b7e5
public loc_72b7e7
public loc_72b81f
public loc_72b840
.text segment byte public use32 'CODE'
_ZN8CWeather18UpdateInTunnelnessEv:
sub esp, 020h
mov eax, dword ptr ds:[_ZN10CCullZones19CurrentFlags_CameraE]
test ah, 020h
mov dword ptr [esp + 4], 0
je near ptr loc_72b7e7
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
mov dword ptr [esp + 4], 03F800000h
db 0C7h,044h,024h,00h,00h,00h,0C8h,042h ; mov dword ptr [esp], 0x42c80000
lea eax, [ecx + 030h]
jne short loc_72b66b
mov eax, offset unk_b6f02c
loc_72b66b:
test ecx, ecx
mov edx, dword ptr [eax]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 01Ch], 0
je short loc_72b6a4
add ecx, 010h
mov edx, dword ptr [ecx]
mov dword ptr [esp + 8], edx
mov eax, dword ptr [ecx + 4]
mov dword ptr [esp + 0Ch], eax
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 010h], ecx
jmp short loc_72b6be
loc_72b6a4:
fld dword ptr ds:[unk_b6f038]
fsin
fchs
fstp dword ptr [esp + 8]
fld dword ptr ds:[unk_b6f038]
fcos
fstp dword ptr [esp + 0Ch]
loc_72b6be:
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 8]
fmul dword ptr ds:[unk_858628]
mov eax, dword ptr ds:[unk_c8143c]
test al, 1
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858628]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858628]
fstp dword ptr [esp + 010h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fstp dword ptr [esp + 0Ch]
fstp st(0)
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
jne short loc_72b742
or eax, 1
mov dword ptr ds:[unk_c8143c], eax
mov dword ptr ds:[unk_c81430], 042AA0000h
mov dword ptr ds:[unk_c81434], 0C47F0000h
mov dword ptr ds:[unk_c81438], 0
loc_72b742:
test al, 2
jne short loc_72b76c
or eax, 2
mov dword ptr ds:[unk_c8143c], eax
mov dword ptr ds:[unk_c81424], 044D26000h
mov dword ptr ds:[unk_c81428], 0C4F48000h
mov dword ptr ds:[unk_c8142c], 0
loc_72b76c:
push offset unk_c81430
lea edx, [esp + 0Ch]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _ZN10CCollision10DistToLineEPK7CVectorS2_S2_
fld dword ptr ds:[unk_858628]
fcomp st(1)
add esp, 0Ch
fnstsw ax
test ah, 5
jnp short loc_72b798
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
jmp short loc_72b79a
loc_72b798:
fstp st(0)
loc_72b79a:
push offset unk_c81424
lea ecx, [esp + 0Ch]
push ecx
lea edx, [esp + 01Ch]
push edx
call near ptr _ZN10CCollision10DistToLineEPK7CVectorS2_S2_
fld dword ptr [esp + 0Ch]
fcomp st(1)
add esp, 0Ch
fnstsw ax
test ah, 5
jnp short loc_72b7c4
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
jmp short loc_72b7c6
loc_72b7c4:
fstp st(0)
loc_72b7c6:
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fmul dword ptr ds:[unk_858c58]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_72b7e5
fstp dword ptr [esp + 4]
jmp short loc_72b7e7
loc_72b7e5:
fstp st(0)
loc_72b7e7:
fld dword ptr [esp + 4]
fsub dword ptr ds:[unk_c81334]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858c58]
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
fld st(0)
fabs
db 0D8h,05Ch,024h,00h ; fcomp dword ptr [esp]
fnstsw ax
test ah, 5
jp short loc_72b81f
mov eax, dword ptr [esp + 4]
fstp st(0)
mov dword ptr ds:[unk_c81334], eax
add esp, 020h
ret
loc_72b81f:
fcomp dword ptr ds:[fZero]
fld dword ptr ds:[unk_c81334]
fnstsw ax
test ah, 5
jp short loc_72b840
db 0D8h,064h,024h,00h ; fsub dword ptr [esp]
fstp dword ptr ds:[unk_c81334]
add esp, 020h
ret
loc_72b840:
db 0D8h,044h,024h,00h ; fadd dword ptr [esp]
fstp dword ptr ds:[unk_c81334]
add esp, 020h
ret
db 090h,090h
.text ends
end
