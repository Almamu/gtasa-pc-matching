.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern TheText:byte
extern _?StyledText_3:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _ZN4CCam22GetLookFromLampPostPosEP7CEntityP4CPedR7CVectorS5_:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CMessages13AddBigMessageEPtjt:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK4CPed8IsPlayerEv:near
extern _rand:near
extern aBusted:byte
extern fMinusOne:byte
extern fOne:byte
extern sub_512ef0:near
extern sub_514030:near
extern sub_515d80:near
extern sub_516010:near
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858f50:byte
extern unk_8cc7e4:byte
extern unk_8cc7e8:byte
extern unk_8cc7ec:byte
extern unk_8cc7f8:byte
extern unk_8cc7fc:byte
extern unk_8cc800:byte
extern unk_b6ec58:byte
extern unk_b6ec5c:byte
extern unk_b6ec60:byte
extern unk_b6f980:byte
public _ZN4CCam19ProcessArrestCamOneEv
public loc_5185f0
public loc_518605
public loc_51863c
public loc_51864e
public loc_518651
public loc_518665
public loc_5186e4
public loc_5186ec
public loc_5186fc
public loc_518724
public loc_518737
public loc_518848
public loc_518850
public loc_518880
public loc_518895
public loc_5188d1
public loc_5188fe
public loc_518920
public loc_518978
public loc_518987
public loc_5189b5
public loc_5189d2
public loc_518a26
public loc_518a32
public loc_518a3e
public loc_518a57
public loc_518a5b
public loc_518a7b
public loc_518ac7
public loc_518ae4
public loc_518b01
public loc_518b1e
public loc_518b2a
public loc_518b33
public loc_518b45
public loc_518b99
public loc_518bb0
public loc_518bc8
public loc_518bdb
public loc_518c0f
public loc_518c1b
public loc_518c27
public loc_518c2a
public loc_518c3e
public loc_518c91
public loc_518d5b
public loc_518d85
public loc_518eae
public loc_518ec7
public loc_5190d3
public loc_5190d5
public loc_5190d9
public loc_519111
public loc_51911b
public loc_51911d
public loc_51921d
public loc_519228
.text segment byte public use32 'CODE'
_ZN4CCam19ProcessArrestCamOneEv:
sub esp, 068h
push ebx
push ebp
mov ebp, ecx
push esi
push edi
or eax, 0FFFFFFFFh
mov ecx, 6
lea edi, [esp + 060h]
rep stosd
mov al, byte ptr [ebp + 0Ah]
xor ebx, ebx
test al, al
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 014h], ebx
mov dword ptr [ebp + 0B4h], 042340000h
db 0Fh,084h,0Eh,06h,00h,00h ; je 0x518b45
mov esi, dword ptr ds:[unk_b6f980]
mov dword ptr ds:[unk_b6ec58], ebx
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 3
jne near ptr loc_518605
push 1
mov edi, esi
push 3
lea eax, [esp + 038h]
push eax
mov ecx, edi
mov dword ptr [esp + 024h], edi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_5185f0
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0480h]
mov eax, dword ptr [ecx + 8]
add esp, 4
test eax, eax
je short loc_5185f0
push -1
call near ptr _Z13FindPlayerPedi
mov edx, dword ptr [eax + 0480h]
mov ebx, dword ptr [edx + 8]
add esp, 4
test ebx, ebx
mov dword ptr [esp + 014h], ebx
je short loc_5185f0
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_5185f0
mov eax, 2
mov dword ptr [esp + 060h], 1
mov dword ptr [esp + 064h], eax
mov dword ptr [esp + 068h], 3
mov dword ptr [esp + 06Ch], eax
mov dword ptr [esp + 070h], 8
jmp near ptr loc_5186fc
loc_5185f0:
mov dword ptr [esp + 060h], 1
mov dword ptr [esp + 06Ch], 8
jmp near ptr loc_5186ec
loc_518605:
cmp al, 2
db 0Fh,085h,010h,0Ch,00h,00h ; jne 0x51921d
mov ecx, dword ptr [esi + 0460h]
test ecx, ecx
je short loc_51863c
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_51863c
mov edi, dword ptr [esi + 0460h]
push 1
push 3
lea eax, [esp + 038h]
push eax
mov ecx, edi
mov dword ptr [esp + 024h], edi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
jmp short loc_518665
loc_51863c:
mov eax, dword ptr [esi + 014h]
xor edi, edi
test eax, eax
mov dword ptr [esp + 018h], edi
je short loc_51864e
lea esi, [eax + 030h]
jmp short loc_518651
loc_51864e:
add esi, 4
loc_518651:
mov ecx, dword ptr [esi]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [esi + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [esi + 8]
mov dword ptr [esp + 038h], eax
loc_518665:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_5186e4
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0480h]
mov eax, dword ptr [ecx + 8]
add esp, 4
test eax, eax
je short loc_5186e4
push -1
call near ptr _Z13FindPlayerPedi
mov edx, dword ptr [eax + 0480h]
mov ebx, dword ptr [edx + 8]
add esp, 4
test ebx, ebx
mov dword ptr [esp + 014h], ebx
je short loc_5186e4
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fcomp dword ptr ds:[unk_858f50]
fnstsw ax
test ah, 041h
jne short loc_5186e4
mov eax, 2
mov dword ptr [esp + 060h], eax
mov dword ptr [esp + 064h], 8
mov dword ptr [esp + 068h], 3
mov dword ptr [esp + 06Ch], eax
jmp short loc_5186fc
loc_5186e4:
mov dword ptr [esp + 060h], 8
loc_5186ec:
mov dword ptr [esp + 064h], 3
mov dword ptr [esp + 068h], 2
loc_5186fc:
mov al, byte ptr ds:[_?StyledText_3]
test al, al
jne short loc_518724
push offset aBusted
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push 2
push 01388h
push eax
call near ptr _ZN9CMessages13AddBigMessageEPtjt
add esp, 0Ch
loc_518724:
mov eax, dword ptr ds:[unk_b6ec58]
xor esi, esi
test eax, eax
mov dword ptr [esp + 01Ch], esi
je near ptr loc_518850
loc_518737:
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
lea esi, [ebp + 019Ch]
mov edi, esi
mov dword ptr [edi], eax
mov dword ptr [edi + 4], ecx
mov dword ptr [edi + 8], edx
mov dword ptr [esp + 050h], edx
mov edx, dword ptr [ebp + 0B4h]
push edx
mov dword ptr [esp + 04Ch], eax
push esi
mov dword ptr [esp + 054h], ecx
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 054h]
push ecx
mov ecx, offset TheCamera
call near ptr sub_514030
fld dword ptr [esp + 030h]
fsub dword ptr [esi]
lea edi, [ebp + 0190h]
mov edx, edi
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 040h]
fsub dword ptr [esi + 8]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, edi
fstp dword ptr [esp + 044h]
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
lea esi, [ebp + 01B4h]
mov dword ptr [esp + 03Ch], 0
mov edx, dword ptr [esp + 03Ch]
mov ecx, esi
mov dword ptr [ecx], edx
mov dword ptr [esp + 040h], 0
mov eax, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
push esi
lea eax, [esp + 058h]
mov dword ptr [esp + 048h], 03F800000h
mov edx, dword ptr [esp + 048h]
push edi
push eax
mov dword ptr [ecx + 8], edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 054h]
call near ptr _ZN7CVector9NormaliseEv
push edi
lea ecx, [esp + 058h]
push ecx
lea edx, [esp + 068h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esi], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esi + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esi + 8], eax
mov eax, dword ptr ds:[unk_b6ec58]
add esp, 0Ch
test eax, eax
db 0Fh,084h,0D7h,08h,00h,00h ; je 0x519111
mov byte ptr [ebp + 0Ah], 0
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_518848:
mov edi, dword ptr [esp + 018h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_518850:
cmp esi, 6
jge near ptr loc_518737
mov eax, dword ptr [esp + esi*4 + 060h]
test eax, eax
jle near ptr loc_518737
dec eax
cmp eax, 7
mov dword ptr ds:[unk_b6ec5c], 0
db 0Fh,087h,0E2h,01h,00h,00h ; ja 0x518a5b
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x519228]
dd offset loc_519228
loc_518880:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_518895
fadd dword ptr ds:[unk_858c54]
loc_518895:
push 1
fstp dword ptr ds:[unk_b6ec60]
push ebx
mov ecx, ebp
call near ptr sub_512ef0
test al, al
je near ptr loc_518a5b
mov eax, dword ptr ds:[unk_b6f980]
and dword ptr [eax + 01Ch], 0FFFFFF7Fh
mov dword ptr ds:[unk_b6ec58], 1
mov byte ptr [ebp + 0Ah], 0
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_5188d1:
test ebx, ebx
je short loc_5188fe
mov eax, dword ptr ds:[unk_b6f980]
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 034h]
push edx
push ebx
push eax
mov ecx, ebp
call near ptr sub_515d80
mov dword ptr ds:[unk_b6ec5c], ebx
xor ebx, ebx
mov dword ptr [esp + 014h], ebx
jmp near ptr loc_518a57
loc_5188fe:
test edi, edi
je near ptr loc_518a5b
mov ecx, dword ptr [esp + 018h]
mov eax, dword ptr [ecx + 047Ch]
add eax, 0130h
mov dword ptr [esp + 020h], eax
xor ebx, ebx
jmp short loc_518920
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_518920:
mov edx, dword ptr [esp + 020h]
mov esi, dword ptr [edx + ebx*4]
test esi, esi
je short loc_518978
mov eax, dword ptr [esi + 047Ch]
push 044Ch
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_518978
mov edi, dword ptr [eax + 8]
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp eax, edi
jne short loc_518978
mov edx, dword ptr ds:[unk_b6f980]
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 034h]
push ecx
push esi
push edx
mov ecx, ebp
call near ptr sub_515d80
test al, al
mov byte ptr [esp + 013h], al
jne near ptr loc_518a32
loc_518978:
inc ebx
cmp ebx, 010h
jl short loc_518920
mov ebx, dword ptr [esp + 014h]
jmp near ptr loc_518a5b
loc_518987:
test ebx, ebx
je short loc_5189b5
mov edx, dword ptr ds:[unk_b6f980]
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 034h]
push ecx
push ebx
push edx
mov ecx, ebp
call near ptr sub_516010
mov dword ptr ds:[unk_b6ec5c], ebx
xor ebx, ebx
mov dword ptr [esp + 014h], ebx
jmp near ptr loc_518a57
loc_5189b5:
test edi, edi
je near ptr loc_518a5b
mov eax, dword ptr [esp + 018h]
mov eax, dword ptr [eax + 047Ch]
add eax, 0130h
mov dword ptr [esp + 020h], eax
xor ebx, ebx
loc_5189d2:
mov ecx, dword ptr [esp + 020h]
mov esi, dword ptr [ecx + ebx*4]
test esi, esi
je short loc_518a26
mov eax, dword ptr [esi + 047Ch]
push 044Ch
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_518a26
mov edi, dword ptr [eax + 8]
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp eax, edi
jne short loc_518a26
mov ecx, dword ptr ds:[unk_b6f980]
lea edx, [esp + 024h]
push edx
lea eax, [esp + 034h]
push eax
push esi
push ecx
mov ecx, ebp
call near ptr sub_515d80
test al, al
mov byte ptr [esp + 013h], al
jne short loc_518a32
loc_518a26:
inc ebx
cmp ebx, 010h
jl short loc_5189d2
mov ebx, dword ptr [esp + 014h]
jmp short loc_518a5b
loc_518a32:
mov ebx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ec5c], esi
jmp short loc_518a5b
loc_518a3e:
mov ecx, dword ptr ds:[unk_b6f980]
lea edx, [esp + 024h]
push edx
lea eax, [esp + 034h]
push eax
push ebx
push ecx
mov ecx, ebp
call near ptr _ZN4CCam22GetLookFromLampPostPosEP7CEntityP4CPedR7CVectorS5_
loc_518a57:
mov byte ptr [esp + 013h], al
loc_518a5b:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_518b2a
mov ecx, dword ptr ds:[unk_b6ec5c]
test ecx, ecx
je short loc_518a7b
push offset unk_b6ec5c
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_518a7b:
mov esi, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + esi*4 + 060h]
cmp eax, 3
mov dword ptr ds:[unk_b6ec58], eax
jne near ptr loc_518b33
call near ptr _rand
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c80]
fst dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_518ac7
mov eax, 3
mov dword ptr ds:[unk_b6ec58], eax
jmp short loc_518b33
loc_518ac7:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_518ae4
mov eax, 4
mov dword ptr ds:[unk_b6ec58], eax
jmp short loc_518b33
loc_518ae4:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp short loc_518b01
mov eax, 5
mov dword ptr ds:[unk_b6ec58], eax
jmp short loc_518b33
loc_518b01:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_518b1e
mov eax, 6
mov dword ptr ds:[unk_b6ec58], eax
jmp short loc_518b33
loc_518b1e:
mov eax, 7
mov dword ptr ds:[unk_b6ec58], eax
jmp short loc_518b33
loc_518b2a:
mov esi, dword ptr [esp + 01Ch]
mov eax, dword ptr ds:[unk_b6ec58]
loc_518b33:
inc esi
test eax, eax
mov dword ptr [esp + 01Ch], esi
db 0Fh,084h,08h,0FDh,0FFh,0FFh ; je 0x518848
db 0E9h,0F2h,0FBh,0FFh,0FFh ; jmp 0x518737
loc_518b45:
mov edx, dword ptr ds:[unk_b6ec58]
cmp edx, 1
jne short loc_518bb0
mov eax, dword ptr ds:[unk_b6f980]
mov edi, dword ptr [eax + 01Ch]
and edi, 0FFFFFF7Fh
push -1
mov dword ptr [eax + 01Ch], edi
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_518b99
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0480h]
mov eax, dword ptr [ecx + 8]
add esp, 4
test eax, eax
je short loc_518b99
push -1
call near ptr _Z13FindPlayerPedi
mov edx, dword ptr [eax + 0480h]
mov ebx, dword ptr [edx + 8]
add esp, 4
loc_518b99:
push 0
push ebx
mov ecx, ebp
call near ptr sub_512ef0
test al, al
setne al
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_518bb0:
mov ecx, dword ptr ds:[unk_b6f980]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_518bdb
push 1
push 3
lea eax, [esp + 038h]
push eax
loc_518bc8:
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov edx, dword ptr ds:[unk_b6ec58]
mov ecx, dword ptr ds:[unk_b6f980]
jmp short loc_518c3e
loc_518bdb:
cmp al, 2
jne near ptr loc_51921d
mov eax, dword ptr [ecx + 0460h]
cmp eax, ebx
je short loc_518c1b
mov ecx, eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_518c0f
mov edx, dword ptr ds:[unk_b6f980]
push 1
lea ecx, [esp + 034h]
push 3
push ecx
mov ecx, dword ptr [edx + 0460h]
jmp short loc_518bc8
loc_518c0f:
mov edx, dword ptr ds:[unk_b6ec58]
mov ecx, dword ptr ds:[unk_b6f980]
loc_518c1b:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_518c27
add eax, 030h
jmp short loc_518c2a
loc_518c27:
lea eax, [ecx + 4]
loc_518c2a:
mov esi, dword ptr [eax]
mov dword ptr [esp + 030h], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [esp + 034h], esi
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
loc_518c3e:
cmp edx, 2
jne short loc_518c91
mov eax, dword ptr ds:[unk_b6ec5c]
test eax, eax
je near ptr loc_5190d9
lea edx, [esp + 024h]
push edx
lea edx, [esp + 034h]
push edx
push eax
push ecx
mov ecx, ebp
call near ptr sub_515d80
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc7ec]
mov cl, al
fadd dword ptr [ebp + 01A4h]
fld dword ptr [esp + 02Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne near ptr loc_5190d3
fstp dword ptr [esp + 02Ch]
jmp near ptr loc_5190d5
loc_518c91:
cmp edx, 3
jle near ptr loc_518ec7
cmp edx, 7
jg near ptr loc_518ec7
fld dword ptr [esp + 030h]
lea esi, [ebp + 019Ch]
fsub dword ptr [esi]
mov eax, esi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
mov dword ptr [esp + 024h], ecx
fsub dword ptr [esi + 4]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 03Ch]
lea edi, [ebp + 0190h]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 038h]
mov dword ptr [esp + 02Ch], eax
fsub dword ptr [esi + 8]
mov eax, dword ptr [esp + 040h]
mov ecx, edi
mov dword ptr [ecx], edx
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
lea eax, [ebp + 01B4h]
mov ecx, eax
mov dword ptr [esp + 048h], 0
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx], edx
push eax
mov dword ptr [esp + 050h], 0
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 4], edx
lea eax, [esp + 040h]
mov dword ptr [esp + 054h], 03F800000h
mov edx, dword ptr [esp + 054h]
push edi
push eax
mov dword ptr [ecx + 8], edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr ds:[unk_b6ec58]
cmp eax, 6
je short loc_518d5b
cmp eax, 7
jne short loc_518d85
loc_518d5b:
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 044h]
loc_518d85:
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr ds:[unk_b6f980]
fmul dword ptr ds:[unk_858b8c]
push 1
fld dword ptr [esp + 044h]
push 0
fmul dword ptr ds:[unk_858b8c]
push 1
fld dword ptr [esp + 050h]
push 0
fmul dword ptr ds:[unk_858b8c]
push 1
push 1
push ecx
fstp dword ptr [esp + 078h]
fxch st(1)
push 03ECCCCCDh
fadd dword ptr [esi]
sub esp, 0Ch
mov edx, esp
fstp dword ptr [esp + 074h]
mov eax, dword ptr [esp + 074h]
mov dword ptr [edx], eax
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 088h]
mov ecx, dword ptr [esp + 078h]
fadd dword ptr [esi + 8]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 07Ch]
mov dword ptr [edx + 8], eax
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
jne near ptr loc_5190d9
fld dword ptr [esp + 03Ch]
mov eax, dword ptr ds:[unk_b6ec58]
cmp eax, 5
fmul dword ptr ds:[unk_8cc7e4]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8cc7e4]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_8cc7e4]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 048h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fxch st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
je short loc_518eae
cmp eax, 7
je short loc_518eae
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 028h]
push 0
lea ecx, [esp + 017h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
push edx
push eax
push ecx
mov byte ptr [esp + 027h], 0
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 027h]
add esp, 014h
test al, al
je near ptr loc_51911b
fadd dword ptr ds:[unk_8cc7f8]
fstp dword ptr [esp + 02Ch]
jmp near ptr loc_51911d
loc_518eae:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc7e8]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
jmp near ptr loc_51911d
loc_518ec7:
cmp edx, 8
jne near ptr loc_5190d9
fld dword ptr [esp + 030h]
lea edx, [ebp + 019Ch]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], eax
fsub dword ptr [esp + 024h]
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
fld dword ptr [esp + 034h]
lea esi, [ebp + 0190h]
fsub dword ptr [esp + 028h]
mov eax, esi
mov dword ptr [eax], ecx
xor edi, edi
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 038h]
mov edx, dword ptr [esp + 04Ch]
fsub dword ptr [esp + 02Ch]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 8], ecx
mov ecx, esi
mov dword ptr [ebp + 0198h], edi
call near ptr _ZN7CVector9NormaliseEv
lea eax, [ebp + 01B4h]
mov ecx, edi
mov edx, eax
mov dword ptr [edx], ecx
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 050h], 03F800000h
mov ecx, dword ptr [esp + 050h]
push eax
mov dword ptr [edx + 8], ecx
lea edx, [esp + 040h]
push esi
push edx
mov dword ptr [esp + 054h], edi
mov dword ptr [esp + 058h], edi
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_8cc7fc]
mov eax, esi
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8cc7fc]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_8cc7fc]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 05Ch]
fadd st(0), st(2)
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
fld dword ptr [esp + 058h]
fadd st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 068h]
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, esi
mov dword ptr [ebp + 0198h], edi
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi]
fmul dword ptr ds:[unk_858b8c]
mov edx, dword ptr ds:[unk_b6f980]
fld dword ptr [esi + 4]
push 1
fmul dword ptr ds:[unk_858b8c]
push edi
fld dword ptr [esi + 8]
push 1
fmul dword ptr ds:[unk_858b8c]
push edi
push 1
push 1
fstp dword ptr [esp + 080h]
fxch st(1)
push edx
fadd dword ptr [esp + 040h]
push 03ECCCCCDh
sub esp, 0Ch
mov eax, esp
fstp dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 074h]
mov dword ptr [eax], ecx
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 094h]
mov edx, dword ptr [esp + 078h]
fadd dword ptr [esp + 058h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [eax + 8], ecx
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
jne short loc_5190d9
fld dword ptr ds:[unk_8cc800]
fmul dword ptr [esi]
fld dword ptr ds:[unk_8cc800]
fmul dword ptr [esi + 4]
fld dword ptr ds:[unk_8cc800]
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 054h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fxch st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
jmp short loc_51911d
loc_5190d3:
fstp st(0)
loc_5190d5:
test cl, cl
jne short loc_51911d
loc_5190d9:
lea eax, [ebp + 019Ch]
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 058h], edx
mov edx, dword ptr [ebp + 0B4h]
push edx
push eax
mov dword ptr [esp + 064h], ecx
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 060h]
push ecx
mov ecx, offset TheCamera
call near ptr sub_514030
loc_519111:
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_51911b:
fstp st(0)
loc_51911d:
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
lea esi, [ebp + 019Ch]
mov edi, esi
mov dword ptr [edi], edx
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [ebp + 0B4h]
push edx
mov dword ptr [edi + 4], eax
mov dword ptr [esp + 05Ch], eax
push esi
mov dword ptr [edi + 8], ecx
mov dword ptr [esp + 064h], ecx
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 060h]
push ecx
mov ecx, offset TheCamera
call near ptr sub_514030
fld dword ptr [esp + 030h]
fsub dword ptr [esi]
lea edi, [ebp + 0190h]
mov edx, edi
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
fld dword ptr [esp + 034h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 04Ch]
fsub dword ptr [esi + 8]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, edi
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
lea esi, [ebp + 01B4h]
mov dword ptr [esp + 048h], 0
mov edx, dword ptr [esp + 048h]
mov ecx, esi
mov dword ptr [ecx], edx
mov dword ptr [esp + 04Ch], 0
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [ecx + 4], eax
push esi
lea eax, [esp + 040h]
mov dword ptr [esp + 054h], 03F800000h
mov edx, dword ptr [esp + 054h]
push edi
push eax
mov dword ptr [ecx + 8], edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
push edi
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 068h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esi], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esi + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esi + 8], eax
add esp, 0Ch
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_51921d:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 068h
ret
nop
loc_519228:
dd offset loc_518880
dd offset loc_5188d1
dd offset loc_518987
dd offset loc_518a5b
dd offset loc_518a5b
dd offset loc_518a5b
dd offset loc_518a5b
dd offset loc_518a3e
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
