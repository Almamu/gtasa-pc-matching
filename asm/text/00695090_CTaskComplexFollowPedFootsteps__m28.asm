.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern CheckTaskGoToPOINT:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK4CPed7IsAliveEv:near
extern fOne:byte
extern sub_48e180:near
extern sub_5f13a0:near
extern sub_645700:near
extern unk_858ca0:byte
extern unk_858ef0:byte
extern unk_86c938:byte
extern unk_86fc78:byte
extern unk_870c20:byte
extern unk_870c24:byte
extern unk_870c2c:byte
extern unk_870c38:byte
public _ZN30CTaskComplexFollowPedFootsteps14ControlSubTaskEP4CPed
public loc_6950e4
public loc_6950f6
public loc_695100
public loc_69511e
public loc_695141
public loc_695144
public loc_695150
public loc_695153
public loc_695181
public loc_695190
public loc_695193
public loc_6951b3
public loc_6951b6
public loc_695244
public loc_695287
public loc_6952a4
public loc_6952a7
public loc_6952e8
public loc_695307
public loc_695444
public loc_69544e
public loc_695455
public loc_69545a
public loc_695485
public loc_6954f7
public loc_695506
public loc_695509
public loc_695515
public loc_695518
public loc_69554f
public loc_695555
public loc_69557c
public loc_695599
public loc_6955a2
public loc_6955bf
.text segment byte public use32 'CODE'
_ZN30CTaskComplexFollowPedFootsteps14ControlSubTaskEP4CPed:
sub esp, 048h
push ebx
push ebp
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 0Ch]
test ecx, ecx
mov eax, dword ptr [esi + 8]
push edi
mov dword ptr [esp + 014h], eax
mov ebx, 1
je near ptr loc_695599
mov eax, dword ptr [esi + 018h]
test eax, eax
je near ptr loc_695599
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_695599
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 038Bh
jne short loc_6950e4
mov eax, dword ptr [esi + 8]
pop edi
pop esi
pop ebp
pop ebx
add esp, 048h
ret 4
loc_6950e4:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ecx + 046Ch]
test ah, 1
mov ebp, dword ptr [esp + 05Ch]
je short loc_695100
loc_6950f6:
mov edi, 038Bh
jmp near ptr loc_6955a2
loc_695100:
mov eax, dword ptr [ebp + 047Ch]
mov edx, dword ptr [eax + 0274h]
cmp edx, dword ptr ds:[unk_86c938]
jle short loc_69511e
mov edi, 01F4h
jmp near ptr loc_6955a2
loc_69511e:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edi, dword ptr [esi + 014h]
mov edx, eax
sub edx, edi
cmp edx, 01F4h
jbe short loc_695181
mov dword ptr [esi + 014h], eax
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_695141
add eax, 030h
jmp short loc_695144
loc_695141:
lea eax, [ecx + 4]
loc_695144:
mov ecx, dword ptr [ebp + 014h]
test ecx, ecx
je short loc_695150
add ecx, 030h
jmp short loc_695153
loc_695150:
lea ecx, [ebp + 4]
loc_695153:
push 0
push 0
push 0
push ebx
push 0
push 0
push ebx
push eax
push ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
and al, bl
xor ecx, ecx
mov cx, word ptr [esi + 01Eh]
movzx ax, al
add esp, 024h
and ecx, 0FFFEh
or eax, ecx
mov word ptr [esi + 01Eh], ax
loc_695181:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_695190
lea eax, [ecx + 030h]
jmp short loc_695193
loc_695190:
add eax, 4
loc_695193:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [ebp + 014h]
test eax, eax
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
je short loc_6951b3
add eax, 030h
jmp short loc_6951b6
loc_6951b3:
lea eax, [ebp + 4]
loc_6951b6:
push eax
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], edx
call near ptr CVector__MagnitudeSqr
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 018h]
fld dword ptr ds:[unk_870c20]
fmul dword ptr ds:[unk_870c20]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_695244
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0CBh
je short loc_695244
test byte ptr [esi + 01Eh], bl
je near ptr loc_6955bf
mov ecx, dword ptr [esi + 018h]
mov dword ptr [ecx], 0
mov edi, 0CBh
jmp near ptr loc_6955a2
loc_695244:
fld dword ptr ds:[unk_870c38]
fmul dword ptr ds:[unk_870c38]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp near ptr loc_6950f6
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_695287
fld dword ptr [esp + 024h]
fabs
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
je near ptr loc_6950f6
loc_695287:
test byte ptr [esi + 01Eh], bl
je short loc_695307
mov edx, dword ptr [esi + 018h]
mov dword ptr [edx], 0
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_6952a4
lea eax, [ecx + 030h]
jmp short loc_6952a7
loc_6952a4:
add eax, 4
loc_6952a7:
mov ecx, dword ptr [esi + 018h]
push eax
call near ptr sub_48e180
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 0FFFFFEB4h
mov dword ptr [esi + 010h], eax
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
push eax
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_695307
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edi, [ecx + 030h]
jne short loc_6952e8
lea edi, [eax + 4]
loc_6952e8:
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ecx, dword ptr ds:[unk_86fc78]
push 0
push ecx
push edi
mov ecx, eax
call near ptr sub_645700
loc_695307:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub edx, dword ptr [esi + 010h]
cmp edx, 0A6h
jb near ptr loc_69557c
mov edi, dword ptr [esi + 018h]
cmp dword ptr [edi], 8
jge near ptr loc_69557c
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 010h], eax
mov eax, dword ptr [edi]
test eax, eax
je near ptr loc_69544e
fld dword ptr [esp + 028h]
lea ecx, [eax + eax*2]
lea edx, [edi + ecx*4 - 8]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 034h], eax
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 03Ch], edx
fstp dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], eax
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 050h]
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 01Ch]
fstp dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
mov dword ptr [esp + 024h], edx
call near ptr CVector__MagnitudeSqr
fld dword ptr ds:[unk_870c24]
fmul dword ptr ds:[unk_870c24]
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_69545a
mov eax, dword ptr [edi]
cmp eax, 2
jl near ptr loc_695444
fld dword ptr [esp + 034h]
lea eax, [eax + eax*2]
lea ecx, [edi + eax*4 - 014h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 04Ch], edx
fsub dword ptr [esp + 04Ch]
mov dword ptr [esp + 050h], eax
mov dword ptr [esp + 054h], ecx
fstp dword ptr [esp + 040h]
lea ecx, [esp + 040h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858ef0]
fnstsw ax
test ah, 1
jne short loc_695444
mov ecx, dword ptr [esi + 018h]
mov edx, dword ptr [ecx]
dec edx
push edx
call near ptr sub_5f13a0
loc_695444:
mov ecx, dword ptr [esi + 018h]
lea eax, [esp + 028h]
push eax
jmp short loc_695455
loc_69544e:
lea ecx, [esp + 028h]
push ecx
mov ecx, edi
loc_695455:
call near ptr sub_48e180
loc_69545a:
mov eax, dword ptr [esi + 018h]
lea edx, [eax + 4]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 034h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 038h], ecx
cmp dword ptr [eax], ebx
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 03Ch], edx
jle short loc_6954f7
mov ebp, eax
lea edi, [eax + 010h]
loc_695485:
mov eax, edi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], ecx
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
fstp dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], ecx
fsub dword ptr [esp + 038h]
lea ecx, [esp + 01Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 030h]
mov edx, dword ptr [esp + 050h]
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 024h], eax
call near ptr CVector__MagnitudeSqr
fadd dword ptr [esp + 010h]
mov eax, dword ptr [ebp]
inc ebx
add edi, 0Ch
fstp dword ptr [esp + 010h]
cmp ebx, eax
jl short loc_695485
mov ebp, dword ptr [esp + 05Ch]
loc_6954f7:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_695506
add ecx, 030h
jmp short loc_695509
loc_695506:
lea ecx, [eax + 4]
loc_695509:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_695515
add eax, 030h
jmp short loc_695518
loc_695515:
lea eax, [ebp + 4]
loc_695518:
push ecx
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__MagnitudeSqr
fadd dword ptr [esp + 010h]
fld dword ptr ds:[unk_870c2c]
fmul dword ptr ds:[unk_870c2c]
fcompp
fnstsw ax
test ah, 5
jp short loc_69554f
mov word ptr [esi + 01Ch], 6
jmp short loc_695555
loc_69554f:
mov word ptr [esi + 01Ch], 4
loc_695555:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0384h
jne short loc_6955bf
movsx eax, word ptr [esi + 01Ch]
mov ecx, dword ptr [esi + 8]
pop edi
pop esi
pop ebp
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [esp + 8]
pop ebx
add esp, 048h
ret 4
loc_69557c:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
jne short loc_6955bf
mov eax, dword ptr [esi + 018h]
cmp dword ptr [eax], ebx
jle short loc_6955bf
mov edi, 0384h
jmp short loc_6955a2
loc_695599:
mov ebp, dword ptr [esp + 05Ch]
mov edi, 0516h
loc_6955a2:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push ebx
push ebp
call dword ptr [edx + 018h]
test al, al
je short loc_6955bf
mov eax, dword ptr [esi]
push ebp
push edi
mov ecx, esi
call dword ptr [eax + 02Ch]
mov dword ptr [esp + 014h], eax
loc_6955bf:
mov eax, dword ptr [esp + 014h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 048h
ret 4
db 090h,090h,090h
.text ends
end
