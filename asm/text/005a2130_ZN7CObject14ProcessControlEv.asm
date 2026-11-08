.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CObject__LockDoorObject:near
extern _ZN9CPhysical12SetMoveSpeedEfff:near
extern CVector__Add:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern MI_BUOY:byte
extern _Pi:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN12CAudioEngine18ReportDoorMovementEP9CPhysical:near
extern _ZN6CRopes15IsCarriedByRopeEP9CPhysical:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZN9CPhysical14ProcessControlEv:near
extern _ZN9CPhysical20AttachEntityToEntityEP7CEntityP7CVectorP6RtQuat:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_:near
extern __CIpow:near
extern _isCraneMagnet:near
extern _miRcbomb:byte
extern _rand:near
extern _scaleVector:near
extern _twoPi:byte
extern fOne:byte
extern fZero:byte
extern mod_Buoyancy:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858c80:byte
extern unk_859948:byte
extern unk_859cd8:byte
extern unk_866f48:byte
extern unk_866f4c:byte
extern unk_866f50:byte
extern unk_866f54:byte
extern unk_866f58:byte
extern unk_866fd0:byte
extern unk_8d0a2c:byte
extern unk_8d0a30:byte
extern unk_8d0a34:byte
public _ZN7CObject14ProcessControlEv
public loc_5a2167
public loc_5a21ed
public loc_5a2240
public loc_5a2271
public loc_5a227d
public loc_5a2280
public loc_5a2307
public loc_5a245e
public loc_5a24d5
public loc_5a24dc
public loc_5a24f1
public loc_5a2502
public loc_5a25d5
public loc_5a25eb
public loc_5a2644
public loc_5a2734
public loc_5a2742
public loc_5a2776
public loc_5a2779
public loc_5a2798
public loc_5a27b5
public loc_5a27e0
public loc_5a27fd
public loc_5a2818
public loc_5a281a
public loc_5a283b
public loc_5a285e
public loc_5a2874
public loc_5a289d
public loc_5a28f6
public loc_5a298c
.text segment byte public use32 'CODE'
_ZN7CObject14ProcessControlEv:
sub esp, 040h
push ebx
push ebp
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
push edi
mov edi, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [edi]
mov ecx, edi
mov byte ptr [esp + 013h], 0
call dword ptr [edx + 024h]
cmp eax, 2
jne short loc_5a2167
test byte ptr [edi + 013h], 1
je short loc_5a2167
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_5a2167
mov byte ptr [esp + 013h], 1
loc_5a2167:
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5a2307
test dword ptr [esi + 0140h], 080000h
je near ptr loc_5a2307
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne near ptr loc_5a2307
movsx eax, word ptr [esi + 022h]
push eax
call near ptr _isCraneMagnet
add esp, 4
test al, al
jne near ptr loc_5a2307
test byte ptr [esi + 040h], 060h
jne near ptr loc_5a2307
mov eax, dword ptr [esi + 0DCh]
test eax, eax
je near ptr loc_5a2307
mov cx, word ptr [eax + 022h]
cmp cx, 0196h
je short loc_5a21ed
cmp cx, 0212h
jne near ptr loc_5a2307
cmp word ptr [eax + 086Ch], 0
jbe near ptr loc_5a2307
loc_5a21ed:
push esi
call near ptr _ZN6CRopes15IsCarriedByRopeEP9CPhysical
add esp, 4
test al, al
jne near ptr loc_5a2307
mov al, byte ptr [esi + 0144h]
test al, al
je short loc_5a2240
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 041h
jne short loc_5a2240
mov ecx, dword ptr [esi + 0DCh]
push 031h
push ecx
mov ecx, dword ptr [esi + 0D8h]
lea edx, [esi + 0E0h]
push edx
lea eax, [esi + 0ECh]
push eax
push ecx
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
loc_5a2240:
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne near ptr loc_5a2307
mov edi, dword ptr [esi + 0DCh]
mov byte ptr [esi + 0B8h], 0
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5a2271
lea ecx, [edi + 4]
loc_5a2271:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5a227d
add eax, 030h
jmp short loc_5a2280
loc_5a227d:
lea eax, [esi + 4]
loc_5a2280:
push ecx
push eax
lea edx, [esp + 040h]
push edx
call near ptr CVector__Sub
mov edx, dword ptr [esp + 044h]
add esp, 0Ch
lea eax, [esi + 044h]
push eax
mov eax, dword ptr [esp + 040h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 4], eax
lea eax, [esp + 03Ch]
mov dword ptr [ecx + 8], edx
push eax
mov ecx, edi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
push eax
lea ecx, [esp + 040h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 038h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_866f50]
fnstsw ax
test ah, 5
jp short loc_5a2307
lea ecx, [esi + 050h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_866f54]
fnstsw ax
test ah, 5
jp short loc_5a2307
push 0
push 0
push edi
mov ecx, esi
call near ptr _ZN9CPhysical20AttachEntityToEntityEP7CEntityP7CVectorP6RtQuat
mov dword ptr [esi + 09Ch], 03E4CCCCDh
loc_5a2307:
mov eax, dword ptr [esi + 01Ch]
mov ebx, dword ptr [esi + 0140h]
mov edx, eax
and ebx, 0FFF7FFFFh
shr edx, 4
test dl, 1
mov dword ptr [esi + 0140h], ebx
jne near ptr loc_5a24dc
test al, 4
jne near ptr loc_5a24dc
test eax, 040000h
jne near ptr loc_5a24dc
mov eax, dword ptr [esi + 040h]
test al, 0E0h
mov dword ptr [esp + 018h], eax
jne near ptr loc_5a24dc
push 040000000h
lea edi, [esi + 044h]
push edi
lea ebx, [esi + 074h]
lea eax, [esp + 040h]
push ebx
push eax
call near ptr CVector__Add
add esp, 0Ch
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr _scaleVector
mov ecx, dword ptr [eax]
mov edx, ebx
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
add esp, 0Ch
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
push 040000000h
mov dword ptr [edx + 8], eax
lea ebp, [esi + 050h]
lea eax, [esi + 080h]
push ebp
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr CVector__Add
add esp, 0Ch
push eax
lea edx, [esp + 034h]
push edx
call near ptr _scaleVector
mov edx, dword ptr [eax]
lea ecx, [esi + 080h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_859cd8]
add esp, 0Ch
mov ecx, ebx
fst dword ptr [esp + 01Ch]
fstp dword ptr [esp + 014h]
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_5a24d5
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 014h], ecx
lea ecx, [esi + 080h]
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_5a24d5
mov cl, byte ptr [esi + 0B8h]
inc cl
mov al, cl
cmp al, 0Ah
mov byte ptr [esi + 0B8h], cl
jbe near ptr loc_5a24dc
mov eax, dword ptr [esp + 018h]
shr eax, 019h
test al, 1
jne near ptr loc_5a24dc
mov al, byte ptr [esp + 013h]
test al, al
mov byte ptr [esi + 0B8h], 0Ah
jne short loc_5a245e
mov edx, dword ptr [esi]
push 1
mov ecx, esi
call dword ptr [edx + 010h]
loc_5a245e:
mov dword ptr [esp + 020h], 0
mov eax, dword ptr [esp + 020h]
mov dword ptr [edi], eax
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edi + 4], ecx
mov dword ptr [esp + 028h], 0
mov edx, dword ptr [esp + 028h]
mov dword ptr [edi + 8], edx
lea edi, [esi + 05Ch]
mov dword ptr [edi], eax
mov dword ptr [esp + 020h], 0
mov eax, dword ptr [esp + 020h]
add esi, 068h
mov dword ptr [edi + 4], ecx
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esi], eax
mov dword ptr [edi + 8], edx
mov dword ptr [esp + 028h], 0
mov edx, dword ptr [esp + 028h]
mov dword ptr [ebp], eax
mov dword ptr [esi + 4], ecx
mov dword ptr [ebp + 4], ecx
mov dword ptr [ebp + 8], edx
mov dword ptr [esi + 8], edx
pop edi
pop esi
pop ebp
pop ebx
add esp, 040h
ret
loc_5a24d5:
mov byte ptr [esi + 0B8h], 0
loc_5a24dc:
mov eax, dword ptr [esi + 01Ch]
test al, 4
jne short loc_5a24f1
test eax, 040000h
jne short loc_5a24f1
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
loc_5a24f1:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_5a2502
mov eax, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [eax + 010h]
loc_5a2502:
mov eax, dword ptr [esi + 0A0h]
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 048h]
push edx
push eax
push esi
mov ecx, offset mod_Buoyancy
call near ptr _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_
test al, al
je near ptr loc_5a25d5
mov ebx, dword ptr [esi + 040h]
mov edx, dword ptr [esi]
or ebx, 08000100h
push 0
mov ecx, esi
mov dword ptr [esi + 040h], ebx
call dword ptr [edx + 010h]
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 048h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 058h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
fld qword ptr ds:[unk_866fd0]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld st(0)
fmul dword ptr [esi + 044h]
fstp dword ptr [esi + 044h]
fld st(0)
fmul dword ptr [esi + 048h]
fstp dword ptr [esi + 048h]
fld st(0)
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
fld st(0)
fmul dword ptr [esi + 050h]
fstp dword ptr [esi + 050h]
fld st(0)
fmul dword ptr [esi + 054h]
fstp dword ptr [esi + 054h]
fmul dword ptr [esi + 058h]
fstp dword ptr [esi + 058h]
jmp short loc_5a25eb
loc_5a25d5:
movzx eax, word ptr ds:[MI_BUOY]
movsx ecx, word ptr [esi + 022h]
cmp ecx, eax
je short loc_5a25eb
and dword ptr [esi + 040h], 0F7FFFFFFh
loc_5a25eb:
mov edx, dword ptr [esi + 0160h]
mov al, byte ptr [edx + 01Fh]
test al, al
je short loc_5a2644
test byte ptr [esi + 0140h], 040h
je short loc_5a2644
mov al, byte ptr [esi + 01Ch]
test al, al
jns short loc_5a2644
call near ptr _rand
and eax, 01Fh
cmp al, 0Ah
jne short loc_5a2644
mov ebp, dword ptr [esi + 040h]
mov ebx, dword ptr [esi + 01Ch]
push 0
push 0
or ebp, 0800000h
and ebx, 0FFFFFF7Eh
push 0
mov ecx, esi
mov dword ptr [esi + 040h], ebp
mov dword ptr [esi + 01Ch], ebx
call near ptr _ZN9CPhysical12SetMoveSpeedEfff
and dword ptr [esi + 040h], 0FFFFFFFDh
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 020h]
loc_5a2644:
movzx ecx, word ptr ds:[_miRcbomb]
movsx edx, word ptr [esi + 022h]
cmp edx, ecx
jne near ptr loc_5a2734
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
add eax, 010h
fchs
sub esp, 0Ch
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
fld dword ptr [eax + 4]
fchs
fstp dword ptr [esp + 03Ch]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 03Ch]
fchs
mov eax, esp
fstp dword ptr [esp + 040h]
fld dword ptr ds:[unk_866f48]
mov dword ptr [eax], ecx
fmul dword ptr [esi + 090h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
fld st(0)
sub esp, 0Ch
fmul dword ptr [esi + 044h]
mov edx, esp
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
mov dword ptr [edx], eax
fld st(0)
fmul dword ptr [esi + 048h]
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
fmul dword ptr [esi + 04Ch]
mov dword ptr [edx + 4], ecx
mov ecx, esi
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 058h]
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
mov eax, dword ptr [esi + 044h]
mov edx, dword ptr [esi + 048h]
mov ecx, dword ptr [esi + 04Ch]
mov dword ptr [esp + 014h], eax
fld dword ptr [esp + 014h]
mov dword ptr [esp + 018h], edx
fmul dword ptr [esp + 014h]
mov dword ptr [esp + 01Ch], ecx
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fmul dword ptr ds:[unk_866f4c]
fsubr dword ptr ds:[fOne]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld st(0)
fmul dword ptr [esi + 044h]
fstp dword ptr [esi + 044h]
fld st(0)
fmul dword ptr [esi + 048h]
fstp dword ptr [esi + 048h]
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
loc_5a2734:
mov eax, dword ptr [esi + 01Ch]
test ah, 1
je short loc_5a2742
or eax, 020h
mov dword ptr [esi + 01Ch], eax
loc_5a2742:
test byte ptr [esi + 040h], 020h
je near ptr loc_5a298c
fld dword ptr [esi + 0158h]
fcomp dword ptr ds:[unk_859948]
fnstsw ax
test ah, 041h
jne near ptr loc_5a298c
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5a2776
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_5a2779
loc_5a2776:
fld dword ptr [esi + 010h]
loc_5a2779:
fld dword ptr [esi + 0158h]
fadd dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_5a2798
fsub dword ptr ds:[_twoPi]
jmp short loc_5a27b5
loc_5a2798:
fld dword ptr [esi + 0158h]
fsub dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_5a27b5
fadd dword ptr ds:[_twoPi]
loc_5a27b5:
fld dword ptr [esi + 0158h]
fsub st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 014h]
fabs
fcomp dword ptr ds:[unk_866f58]
fnstsw ax
test ah, 041h
jne short loc_5a27e0
or dword ptr [esi + 0140h], 08000h
loc_5a27e0:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8d0a34]
fnstsw ax
test ah, 041h
jne short loc_5a27fd
mov ecx, dword ptr ds:[unk_8d0a34]
mov dword ptr [esp + 014h], ecx
jmp short loc_5a281a
loc_5a27fd:
fld dword ptr ds:[unk_8d0a34]
fchs
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5a2818
fstp dword ptr [esp + 014h]
jmp short loc_5a281a
loc_5a2818:
fstp st(0)
loc_5a281a:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_5a283b
fld dword ptr [esi + 058h]
fcomp dword ptr ds:[unk_8d0a30]
fnstsw ax
test ah, 5
jnp short loc_5a285e
loc_5a283b:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5a2874
fld dword ptr ds:[unk_8d0a30]
fchs
fcomp dword ptr [esi + 058h]
fnstsw ax
test ah, 5
jp short loc_5a2874
loc_5a285e:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8d0a2c]
fmul dword ptr [esp + 014h]
fadd dword ptr [esi + 058h]
fstp dword ptr [esi + 058h]
loc_5a2874:
fld dword ptr [esp + 014h]
mov edi, 04000h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_5a289d
test dword ptr [esi + 0140h], edi
je short loc_5a289d
push esi
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine18ReportDoorMovementEP9CPhysical
loc_5a289d:
mov eax, dword ptr [esi + 01Ch]
mov edx, eax
shr edx, 4
test dl, 1
jne near ptr loc_5a298c
test al, 4
jne near ptr loc_5a298c
test eax, 040000h
jne near ptr loc_5a298c
fld dword ptr [esp + 014h]
fabs
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp near ptr loc_5a298c
test dword ptr [esi + 0140h], edi
jne short loc_5a28f6
fld dword ptr [esi + 058h]
fabs
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp near ptr loc_5a298c
loc_5a28f6:
mov eax, dword ptr [esi]
push 1
mov ecx, esi
call dword ptr [eax + 010h]
lea ecx, [esi + 044h]
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
mov ebx, ecx
mov dword ptr [ebx], eax
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [ebx + 4], ecx
mov dword ptr [esp + 040h], 0
mov edx, dword ptr [esp + 040h]
mov dword ptr [ebx + 8], edx
lea ebx, [esi + 05Ch]
mov dword ptr [ebx], eax
mov dword ptr [ebx + 4], ecx
mov dword ptr [ebx + 8], edx
lea edx, [esi + 050h]
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
mov ebx, edx
mov dword ptr [ebx], eax
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [ebx + 4], ecx
mov dword ptr [esp + 040h], 0
mov edx, dword ptr [esp + 040h]
mov dword ptr [ebx + 8], edx
lea ebx, [esi + 068h]
mov dword ptr [ebx], eax
mov eax, dword ptr [esi + 0140h]
db 085h,0C7h ; test edi, eax
mov dword ptr [ebx + 4], ecx
mov dword ptr [ebx + 8], edx
je short loc_5a298c
test ah, ah
jns short loc_5a298c
mov ecx, esi
call near ptr CObject__LockDoorObject
loc_5a298c:
pop edi
pop esi
pop ebp
pop ebx
add esp, 040h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
