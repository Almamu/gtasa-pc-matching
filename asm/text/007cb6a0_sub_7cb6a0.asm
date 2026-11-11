.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public sub_7cb6a0
public loc_7cb6e6
public loc_7cb72b
public loc_7cb776
public loc_7cb7c1
public loc_7cb808
public loc_7cb809
public sub_7cb828
public loc_7cb8a1
public sub_7cb8b0
public loc_7cb91a
public sub_7cb929
.text segment byte public use32 'CODE'
sub_7cb6a0:
push ebp
mov ebp, esp
push ecx
push ebx
push esi
push edi
push ecx
mov ecx, dword ptr [ebp + 8]
push edi
mov edi, 010h
imul edi, ecx
sub edi, 010h
add edi, dword ptr [ebp + 0Ch]
push esi
mov esi, 4
imul esi, ecx
sub esi, 4
add esi, dword ptr [ebp + 010h]
push eax
push ebx
push edx
mov eax, dword ptr [ebp + 028h]
imul eax, ecx
sub eax, dword ptr [ebp + 028h]
mov dword ptr [ebp - 4], eax
mov edx, 0Ch
imul edx, ecx
sub edx, 0Ch
add edx, dword ptr [ebp + 01Ch]
loc_7cb6e6:
push edi
cmp dword ptr [edi], 0
jle near ptr loc_7cb809
mov ebx, dword ptr [esi]
and ebx, 0FFh
shl ebx, 6
add ebx, dword ptr [ebp + 014h]
mov eax, dword ptr [ebp - 4]
add eax, dword ptr [ebp + 018h]
push esi
mov esi, 0FFFFFFFFh
call near ptr sub_7cb828
mov eax, dword ptr [ebp + 020h]
cmp eax, 0
je short loc_7cb72b
add eax, dword ptr [ebp - 4]
sub edx, dword ptr [ebp + 01Ch]
add edx, dword ptr [ebp + 024h]
call near ptr sub_7cb8b0
sub edx, dword ptr [ebp + 024h]
add edx, dword ptr [ebp + 01Ch]
loc_7cb72b:
pop esi
add edi, 4
cmp dword ptr [edi], 0
jle near ptr loc_7cb809
mov ebx, dword ptr [esi]
shr ebx, 8
and ebx, 0FFh
shl ebx, 6
add ebx, dword ptr [ebp + 014h]
mov eax, dword ptr [ebp - 4]
add eax, dword ptr [ebp + 018h]
push esi
mov esi, 0
call near ptr sub_7cb828
mov eax, dword ptr [ebp + 020h]
cmp eax, 0
je short loc_7cb776
add eax, dword ptr [ebp - 4]
sub edx, dword ptr [ebp + 01Ch]
add edx, dword ptr [ebp + 024h]
call near ptr sub_7cb8b0
sub edx, dword ptr [ebp + 024h]
add edx, dword ptr [ebp + 01Ch]
loc_7cb776:
pop esi
add edi, 4
cmp dword ptr [edi], 0
jle near ptr loc_7cb809
mov ebx, dword ptr [esi]
shr ebx, 010h
and ebx, 0FFh
shl ebx, 6
add ebx, dword ptr [ebp + 014h]
mov eax, dword ptr [ebp - 4]
add eax, dword ptr [ebp + 018h]
push esi
mov esi, 0
call near ptr sub_7cb828
mov eax, dword ptr [ebp + 020h]
cmp eax, 0
je short loc_7cb7c1
add eax, dword ptr [ebp - 4]
sub edx, dword ptr [ebp + 01Ch]
add edx, dword ptr [ebp + 024h]
call near ptr sub_7cb8b0
sub edx, dword ptr [ebp + 024h]
add edx, dword ptr [ebp + 01Ch]
loc_7cb7c1:
pop esi
add edi, 4
cmp dword ptr [edi], 0
jle short loc_7cb809
mov ebx, dword ptr [esi]
shr ebx, 018h
and ebx, 0FFh
shl ebx, 6
add ebx, dword ptr [ebp + 014h]
mov eax, dword ptr [ebp - 4]
add eax, dword ptr [ebp + 018h]
push esi
mov esi, 0
call near ptr sub_7cb828
mov eax, dword ptr [ebp + 020h]
cmp eax, 0
je short loc_7cb808
add eax, dword ptr [ebp - 4]
sub edx, dword ptr [ebp + 01Ch]
add edx, dword ptr [ebp + 024h]
call near ptr sub_7cb8b0
sub edx, dword ptr [ebp + 024h]
add edx, dword ptr [ebp + 01Ch]
loc_7cb808:
pop esi
loc_7cb809:
pop edi
mov eax, dword ptr [ebp - 4]
sub edx, 0Ch
sub eax, dword ptr [ebp + 028h]
mov dword ptr [ebp - 4], eax
sub edi, 010h
sub esi, 4
dec ecx
jne near ptr loc_7cb6e6
jmp near ptr sub_7cb929
sub_7cb828:
fld dword ptr [edx]
fld dword ptr [ebx]
fmul st(0), st(1)
fld dword ptr [ebx + 4]
fmul st(0), st(2)
fld dword ptr [ebx + 8]
fmulp st(3), st(0)
fld dword ptr [edx + 4]
fld dword ptr [ebx + 010h]
fmul st(0), st(1)
faddp st(3), st(0)
fld dword ptr [ebx + 014h]
fmul st(0), st(1)
faddp st(2), st(0)
fld dword ptr [ebx + 018h]
fmulp st(1), st(0)
faddp st(3), st(0)
fld dword ptr [edx + 8]
fld dword ptr [ebx + 020h]
fmul st(0), st(1)
faddp st(3), st(0)
fld dword ptr [ebx + 030h]
faddp st(3), st(0)
fld dword ptr [ebx + 024h]
fmul st(0), st(1)
fld dword ptr [edi]
fmulp st(4), st(0)
faddp st(2), st(0)
fld dword ptr [ebx + 034h]
faddp st(2), st(0)
fld dword ptr [ebx + 028h]
fmulp st(1), st(0)
fld dword ptr [edi]
fmulp st(2), st(0)
faddp st(3), st(0)
fld dword ptr [ebx + 038h]
faddp st(3), st(0)
cmp esi, 0
jne short loc_7cb8a1
fld dword ptr [eax]
faddp st(2), st(0)
fld dword ptr [edi]
fmulp st(3), st(0)
fld dword ptr [eax + 4]
faddp st(1), st(0)
fxch st(1)
fstp dword ptr [eax]
fld dword ptr [eax + 8]
faddp st(2), st(0)
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
ret
loc_7cb8a1:
fxch st(1)
fstp dword ptr [eax]
fld dword ptr [edi]
fmulp st(2), st(0)
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
ret
sub_7cb8b0:
fld dword ptr [edx]
fld dword ptr [ebx]
fmul st(0), st(1)
fld dword ptr [ebx + 4]
fmul st(0), st(2)
fld dword ptr [ebx + 8]
fmulp st(3), st(0)
fld dword ptr [edx + 4]
fld dword ptr [ebx + 010h]
fmul st(0), st(1)
faddp st(3), st(0)
fld dword ptr [ebx + 014h]
fmul st(0), st(1)
faddp st(2), st(0)
fld dword ptr [ebx + 018h]
fmulp st(1), st(0)
faddp st(3), st(0)
fld dword ptr [edx + 8]
fld dword ptr [ebx + 020h]
fmul st(0), st(1)
faddp st(3), st(0)
fld dword ptr [ebx + 024h]
fmul st(0), st(1)
fld dword ptr [edi]
fmulp st(4), st(0)
faddp st(2), st(0)
fld dword ptr [ebx + 028h]
fmulp st(1), st(0)
fld dword ptr [edi]
fmulp st(2), st(0)
faddp st(3), st(0)
cmp esi, 0
jne short loc_7cb91a
fld dword ptr [eax]
faddp st(2), st(0)
fld dword ptr [edi]
fmulp st(3), st(0)
fld dword ptr [eax + 4]
faddp st(1), st(0)
fxch st(1)
fstp dword ptr [eax]
fld dword ptr [eax + 8]
faddp st(2), st(0)
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
ret
loc_7cb91a:
fxch st(1)
fstp dword ptr [eax]
fld dword ptr [edi]
fmulp st(2), st(0)
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
ret
sub_7cb929:
pop edx
pop ebx
pop eax
pop esi
pop edi
pop ecx
pop edi
pop esi
pop ebx
mov esp, ebp
pop ebp
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
