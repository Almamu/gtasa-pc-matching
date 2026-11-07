.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK8CVehicle11IsOnItsSideEv:near
extern _ZNK8CVehicle12IsUpsideDownEv:near
extern fOne:byte
extern fZero:byte
extern random:near
extern sub_68c9e0:near
extern unk_858628:byte
extern unk_858b40:byte
extern unk_8599d0:byte
public _ZN20CTaskComplexCopInCar14ControlSubTaskEP4CPed
public loc_68fd9b
public loc_68fdb1
public loc_68fdb6
public loc_68fe39
public loc_68fe62
public loc_68fea6
public loc_68fec7
public loc_68fedb
public loc_68fef7
public loc_68ff31
public loc_68ff3d
public loc_68ff40
public loc_68ff9e
public loc_68ffde
public loc_690023
public loc_690056
public loc_6900fe
public loc_69010d
public loc_690110
public loc_690135
public loc_690138
public loc_690148
public loc_69014b
public loc_6901ad
public loc_6901d4
public loc_6901dd
public loc_6901de
public loc_6901e9
.text segment byte public use32 'CODE'
_ZN20CTaskComplexCopInCar14ControlSubTaskEP4CPed:
sub esp, 01Ch
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
mov edi, dword ptr [esi + 8]
je near ptr loc_6901e9
mov ecx, dword ptr [eax + 0530h]
mov edx, 037h
cmp ecx, edx
je near ptr loc_6901e9
mov eax, dword ptr [esi + 0Ch]
test eax, eax
je short loc_68fd9b
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
jne short loc_68fd9b
mov cl, byte ptr [eax + 03BAh]
test cl, cl
je short loc_68fd9b
mov byte ptr [eax + 03BAh], 0
loc_68fd9b:
mov al, byte ptr [esi + 030h]
test al, 1
jne short loc_68fdb6
mov ecx, dword ptr [esi + 010h]
test ecx, ecx
je short loc_68fdb1
cmp dword ptr [ecx + 0530h], edx
jne short loc_68fdb6
loc_68fdb1:
or al, 1
mov byte ptr [esi + 030h], al
loc_68fdb6:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebp
call dword ptr [eax + 010h]
cmp eax, 0390h
jg near ptr loc_690056
je near ptr loc_690023
sub eax, 02C5h
je near ptr loc_68fe62
sub eax, 0Fh
jne near ptr loc_6901dd
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [ecx + 046Ch]
mov ebp, dword ptr [esp + 030h]
xor eax, eax
mov al, byte ptr [esi + 030h]
shr edx, 5
xor edx, eax
test dl, 8
je short loc_68fe39
mov edx, dword ptr [edi]
push 0
push 1
push ebp
mov ecx, edi
call dword ptr [edx + 018h]
test al, al
je short loc_68fe39
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 046Ch]
mov bl, byte ptr [esi + 030h]
shr ecx, 8
shl cl, 3
xor cl, bl
and cl, 8
mov dl, bl
xor dl, cl
push ebp
mov byte ptr [esi + 030h], dl
push 02D4h
jmp near ptr loc_6901d4
loc_68fe39:
test byte ptr [esi + 030h], 2
je near ptr loc_6901dd
mov edx, dword ptr [edi]
push 0
push 1
push ebp
mov ecx, edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_6901dd
push ebp
push 02C5h
jmp near ptr loc_6901d4
loc_68fe62:
mov al, byte ptr [esi + 030h]
test al, 2
je near ptr loc_6901dd
test al, 1
jne short loc_68fea6
mov ebx, dword ptr [esp + 030h]
mov eax, dword ptr [edi]
push 0
push 1
push ebx
mov ecx, edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6901dd
mov cl, byte ptr [esi + 030h]
mov edx, dword ptr [esi]
and cl, 0FDh
mov byte ptr [esi + 030h], cl
push ebx
mov ecx, esi
call dword ptr [edx + 020h]
pop ebp
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 01Ch
ret 4
loc_68fea6:
mov cl, byte ptr [esi + 020h]
test cl, cl
jne short loc_68fef7
test al, 4
je short loc_68fec7
push 07D0h
push 0
call near ptr random
add esp, 8
add eax, 0BB8h
jmp short loc_68fedb
loc_68fec7:
push 04E2h
push 0
call near ptr random
add esp, 8
add eax, 0FAh
loc_68fedb:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
pop ebp
mov dword ptr [esi + 01Ch], eax
mov eax, edi
pop edi
mov dword ptr [esi + 018h], ecx
mov byte ptr [esi + 020h], 1
pop esi
pop ebx
add esp, 01Ch
ret 4
loc_68fef7:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
mov ebp, dword ptr [esp + 030h]
je near ptr loc_68ffde
mov ebx, dword ptr [eax + 058Ch]
test ebx, ebx
je near ptr loc_68ffde
cmp ebx, dword ptr [esi + 0Ch]
je near ptr loc_68ffde
mov eax, dword ptr [ebp + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_68ff31
lea ecx, [ebp + 4]
loc_68ff31:
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_68ff3d
add eax, 030h
jmp short loc_68ff40
loc_68ff3d:
lea eax, [ebx + 4]
loc_68ff40:
push ecx
push eax
lea edx, [esp + 028h]
push edx
call near ptr CVector__Sub
add ebx, 044h
mov eax, dword ptr [ebx]
mov ecx, dword ptr [ebx + 4]
mov edx, dword ptr [ebx + 8]
mov dword ptr [esp + 024h], ecx
add esp, 0Ch
lea ecx, [esp + 014h]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 01Ch], edx
call near ptr CVector__MagnitudeSqr
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b40]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je short loc_68ff9e
lea ecx, [esp + 020h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne short loc_68ffde
loc_68ff9e:
mov eax, dword ptr [edi]
push 0
push 1
push ebp
mov ecx, edi
call dword ptr [eax + 018h]
test al, al
je short loc_68ffde
mov al, byte ptr [esi + 030h]
mov ecx, dword ptr [esi + 014h]
and al, 0F9h
mov byte ptr [esi + 030h], al
mov byte ptr [esi + 020h], 0
mov edx, dword ptr [ecx + 046Ch]
shr edx, 8
shl dl, 3
xor dl, al
and dl, 8
xor dl, al
push ebp
mov byte ptr [esi + 030h], dl
push 02D4h
jmp near ptr loc_6901d4
loc_68ffde:
lea ecx, [esi + 018h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_6901dd
mov eax, dword ptr [edi]
push 0
push 1
push ebp
mov ecx, edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6901dd
mov cl, byte ptr [esi + 030h]
mov edx, dword ptr [esi]
and cl, 0FDh
mov byte ptr [esi + 030h], cl
push ebp
mov ecx, esi
mov byte ptr [esi + 020h], 0
call dword ptr [edx + 020h]
pop ebp
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 01Ch
ret 4
loc_690023:
lea ecx, [esi + 024h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_6901dd
mov ebx, dword ptr [esp + 030h]
mov eax, dword ptr [edi]
push 0
push 1
push ebx
mov ecx, edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6901dd
push ebx
push 044Fh
jmp near ptr loc_6901d4
loc_690056:
cmp eax, 044Fh
jne near ptr loc_6901dd
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je near ptr loc_6901dd
mov eax, dword ptr [eax + 058Ch]
test eax, eax
je near ptr loc_6901dd
mov ecx, dword ptr [esi + 0Ch]
cmp eax, ecx
je near ptr loc_6901dd
test ecx, ecx
je near ptr loc_6901dd
test byte ptr [esi + 030h], 1
je near ptr loc_6901dd
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6901dd
mov eax, dword ptr [ecx + 0490h]
test eax, eax
jne near ptr loc_6901dd
call near ptr _ZNK8CVehicle12IsUpsideDownEv
test al, al
jne near ptr loc_6901dd
mov ecx, dword ptr [esi + 0Ch]
call near ptr _ZNK8CVehicle11IsOnItsSideEv
test al, al
jne near ptr loc_6901dd
mov ecx, dword ptr [esi + 014h]
mov ebx, dword ptr [esp + 030h]
mov edx, dword ptr [ecx + 058Ch]
mov ebp, dword ptr [ebx + 014h]
test ebp, ebp
mov dword ptr [esp + 010h], edx
lea edx, [ebp + 030h]
jne short loc_6900fe
lea edx, [ebx + 4]
loc_6900fe:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_69010d
lea eax, [ecx + 030h]
jmp short loc_690110
loc_69010d:
add eax, 4
loc_690110:
push edx
push eax
lea eax, [esp + 028h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 020h]
call near ptr CVector__MagnitudeSqr
fstp dword ptr [esp + 030h]
test ebp, ebp
je short loc_690135
add ebp, 030h
jmp short loc_690138
loc_690135:
lea ebp, [ebx + 4]
loc_690138:
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_690148
add eax, 030h
jmp short loc_69014b
loc_690148:
lea eax, [ecx + 4]
loc_69014b:
push ebp
push eax
lea ecx, [esp + 028h]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [esp + 01Ch]
add edx, 044h
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ecx
add esp, 0Ch
lea ecx, [esp + 014h]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 01Ch], edx
call near ptr CVector__MagnitudeSqr
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b40]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je short loc_6901ad
lea ecx, [esp + 020h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne short loc_6901dd
loc_6901ad:
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[unk_8599d0]
fnstsw ax
test ah, 5
jp short loc_6901dd
mov eax, dword ptr [edi]
push 0
push 1
push ebx
mov ecx, edi
call dword ptr [eax + 018h]
test al, al
je short loc_6901dd
push ebx
push 02BDh
loc_6901d4:
mov ecx, esi
call near ptr sub_68c9e0
mov edi, eax
loc_6901dd:
pop ebp
loc_6901de:
mov eax, edi
pop edi
pop esi
pop ebx
add esp, 01Ch
ret 4
loc_6901e9:
mov ebx, dword ptr [esp + 02Ch]
mov edx, dword ptr [edi]
push 0
push 1
push ebx
mov ecx, edi
call dword ptr [edx + 018h]
test al, al
je short loc_6901de
push ebx
push 0516h
mov ecx, esi
call near ptr sub_68c9e0
pop edi
pop esi
pop ebx
add esp, 01Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
