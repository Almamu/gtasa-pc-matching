.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskComplexLeaveAnyCar@@6B@:byte
extern CPathNode__GetCoors:near
extern CTask_858EB0__constructor:near
extern _ZN12CTaskComplexC2Ev:near
extern _ZN12CTaskManager7SetTaskEP5CTaskib:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_433ba0:near
extern sub_433280:near
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_96f854:byte
public sub_433ba0
public loc_433ca4
public loc_433cb8
public loc_433cf7
public loc_433d09
public loc_433d0c
public loc_433d5e
public loc_433dbc
public loc_433dbe
public loc_433ddf
public loc_433df0
public loc_433e2a
public loc_433e2c
public loc_433e49
public loc_433e62
public loc_433e87
.text segment byte public use32 'CODE'
sub_433ba0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_433ba0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 034h]
mov eax, dword ptr [esi + 0394h]
movzx ecx, ax
mov edx, dword ptr [ecx*4 + unk_96f854]
test edx, edx
push edi
je near ptr loc_433e62
mov ecx, dword ptr [esi + 0390h]
movzx edx, cx
mov edi, dword ptr [edx*4 + unk_96f854]
test edi, edi
je near ptr loc_433e62
mov dword ptr [esp + 038h], eax
mov edi, dword ptr [esp + 038h]
movzx eax, ax
mov ebp, dword ptr [eax*4 + unk_96f854]
mov eax, ecx
shr ecx, 010h
shr edi, 010h
imul ecx, ecx, 01Ch
imul edi, edi, 01Ch
movzx edx, ax
add ecx, dword ptr [edx*4 + unk_96f854]
mov dword ptr [esp + 038h], eax
mov al, byte ptr [esi + 03BAh]
mov bl, 02Eh
add edi, ebp
db 03Ah,0C3h ; cmp al, bl
jne short loc_433ca4
lea eax, [esp + 01Ch]
push eax
call near ptr CPathNode__GetCoors
lea ecx, [esp + 010h]
push ecx
mov ecx, edi
mov ebp, eax
call near ptr CPathNode__GetCoors
fld dword ptr [eax + 8]
fsub dword ptr [ebp + 8]
lea ecx, [esp + 010h]
fld dword ptr [eax + 4]
fsub dword ptr [ebp + 4]
fld dword ptr [eax]
fsub dword ptr [ebp]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
lea edx, [esp + 01Ch]
push edx
mov ecx, edi
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 018h]
fadd dword ptr [eax + 8]
fld dword ptr [esp + 014h]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 010h]
fadd dword ptr [eax]
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
jmp short loc_433cb8
loc_433ca4:
lea ecx, [esp + 01Ch]
push ecx
mov ecx, edi
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
loc_433cb8:
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [esp + 048h]
push eax
mov eax, dword ptr [esp + 048h]
push eax
mov eax, dword ptr [esp + 048h]
push eax
mov eax, dword ptr [esp + 048h]
push eax
push edx
push ecx
push 0
push esi
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
call near ptr sub_433280
mov al, byte ptr [esi + 03D0h]
add esp, 020h
cmp al, 8
movzx eax, al
jb short loc_433cf7
mov eax, 8
loc_433cf7:
mov byte ptr [esi + 03D0h], al
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_433d09
add eax, 030h
jmp short loc_433d0c
loc_433d09:
lea eax, [esi + 4]
loc_433d0c:
fld dword ptr [esp + 014h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 010h]
fsub dword ptr [eax]
mov al, byte ptr [esi + 03BAh]
db 03Ah,0C3h ; cmp al, bl
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
jne short loc_433d5e
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp near ptr loc_433e87
pop edi
mov byte ptr [esi + 03BAh], 032h
pop esi
pop ebp
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret
loc_433d5e:
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp near ptr loc_433e87
mov cl, byte ptr [esi + 0428h]
mov eax, dword ptr [esi + 0460h]
and cl, 0AFh
test eax, eax
mov byte ptr [esi + 03BAh], 0Bh
mov byte ptr [esi + 0428h], cl
mov ebx, 1
je short loc_433ddf
push 014h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 0
je short loc_433dbc
push 0
push ebx
push 0
mov ecx, eax
call near ptr CTask_858EB0__constructor
jmp short loc_433dbe
loc_433dbc:
xor eax, eax
loc_433dbe:
mov ecx, dword ptr [esi + 0460h]
mov ecx, dword ptr [ecx + 047Ch]
push 0
push 3
push eax
add ecx, 4
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
loc_433ddf:
lea edi, [esi + 0464h]
mov ebp, 8
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_433df0:
cmp dword ptr [edi], 0
je short loc_433e49
push 014h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 038h], esi
test esi, esi
mov dword ptr [esp + 030h], ebx
je short loc_433e2a
mov ecx, esi
call near ptr _ZN12CTaskComplexC2Ev
mov dword ptr [esi], offset ??_7CTaskComplexLeaveAnyCar@@6B@
mov dword ptr [esi + 0Ch], 0
mov byte ptr [esi + 010h], bl
mov byte ptr [esi + 011h], 0
jmp short loc_433e2c
loc_433e2a:
xor esi, esi
loc_433e2c:
mov edx, dword ptr [edi]
mov ecx, dword ptr [edx + 047Ch]
push 0
push 3
push esi
add ecx, 4
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
loc_433e49:
add edi, 4
dec ebp
jne short loc_433df0
pop edi
pop esi
pop ebp
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret
loc_433e62:
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 03Ch]
mov byte ptr [esi + 03BAh], 0Bh
mov dword ptr [eax], 0
mov dword ptr [ecx], 0
mov dword ptr [edx], 0
loc_433e87:
mov ecx, dword ptr [esp + 028h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 024h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
