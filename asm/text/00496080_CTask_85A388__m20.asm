.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _eh_handler_496080:near
extern fZero:byte
extern sub_496270:near
public CTask_85A388__m20
public loc_496115
public loc_496130
public loc_49613a
public loc_496144
public loc_49616f
public loc_496180
public loc_49619f
public loc_4961c1
public loc_4961c4
public loc_496221
public loc_496223
public loc_49622a
public loc_496242
public loc_496247
public loc_496248
public loc_49624a
public loc_49624f
public loc_496254
public loc_496256
.text segment byte public use32 'CODE'
CTask_85A388__m20:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_496080
push eax
mov dword ptr fs:[0], esp
sub esp, 02Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
push edi
xor edi, edi
test eax, eax
je near ptr loc_49613a
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 02CFh
jg near ptr loc_496180
je near ptr loc_49616f
cmp eax, 0F4h
jg short loc_496144
je short loc_49613a
sub eax, 0CBh
je short loc_496115
sub eax, 010h
jne near ptr loc_496256
push 041000000h
push edi
push edi
push -1
lea ecx, [esp + 024h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov dword ptr [esp + 03Ch], edi
mov edi, dword ptr [esp + 044h]
push edi
lea ecx, [esp + 018h]
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 014h]
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
jmp near ptr loc_496247
loc_496115:
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [eax + 0FCh]
test ecx, ecx
push eax
mov ecx, esi
je short loc_496130
push 0CBh
jmp near ptr loc_49624f
loc_496130:
mov edx, dword ptr [esi]
call dword ptr [edx + 024h]
jmp near ptr loc_496254
loc_49613a:
mov eax, dword ptr [esp + 044h]
push eax
jmp near ptr loc_496248
loc_496144:
cmp eax, 02C0h
jne near ptr loc_496256
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
push eax
mov ecx, esi
jne near ptr loc_49624a
push 02CFh
jmp near ptr loc_49624f
loc_49616f:
mov eax, dword ptr [esp + 044h]
mov edx, dword ptr [esi]
push eax
mov ecx, esi
call dword ptr [edx + 024h]
jmp near ptr loc_496254
loc_496180:
sub eax, 0387h
je short loc_49619f
sub eax, 3
je short loc_49619f
sub eax, 0Eh
jne near ptr loc_496256
mov ecx, dword ptr [esp + 044h]
push ecx
jmp near ptr loc_496248
loc_49619f:
mov edi, dword ptr [esp + 044h]
mov edx, dword ptr [esi + 040h]
lea eax, [esp + 8]
push eax
mov eax, dword ptr [esi + 0Ch]
lea ecx, [esi + 040h]
push eax
push edi
call dword ptr [edx]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4961c1
add eax, 030h
jmp short loc_4961c4
loc_4961c1:
lea eax, [edi + 4]
loc_4961c4:
fld dword ptr [eax]
fsub dword ptr [esp + 8]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0Ch]
fld st(1)
fmulp st(2), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(2), st(0)
fstp st(0)
fld dword ptr [esi + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_49622a
fld dword ptr [esi + 020h]
push edi
fcomp dword ptr ds:[fZero]
mov ecx, esi
fnstsw ax
test ah, 044h
jnp short loc_496221
fld dword ptr [esi + 020h]
fld st(0)
fmul st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
je short loc_496223
push 0387h
jmp short loc_49624f
loc_496221:
fstp st(0)
loc_496223:
push 038Ah
jmp short loc_49624f
loc_49622a:
mov al, byte ptr [esi + 050h]
fstp st(0)
test al, 2
je short loc_496242
or al, 4
push edi
mov byte ptr [esi + 050h], al
push 0398h
mov ecx, esi
jmp short loc_49624f
loc_496242:
or al, 4
mov byte ptr [esi + 050h], al
loc_496247:
push edi
loc_496248:
mov ecx, esi
loc_49624a:
push 0516h
loc_49624f:
call near ptr sub_496270
loc_496254:
mov edi, eax
loc_496256:
mov ecx, dword ptr [esp + 034h]
mov eax, edi
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 038h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
