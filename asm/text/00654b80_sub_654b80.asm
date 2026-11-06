.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern unk_86f360:byte
public sub_654b80
public loc_654b90
public loc_654b93
public loc_654c27
.text segment byte public use32 'CODE'
sub_654b80:
mov edx, dword ptr [esp + 4]
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_654b90
add eax, 030h
jmp short loc_654b93
loc_654b90:
lea eax, [edx + 4]
loc_654b93:
fld dword ptr [ecx + 014h]
push ebx
fsub dword ptr [eax]
push esi
fld dword ptr [ecx + 018h]
push edi
fsub dword ptr [eax + 4]
lea eax, [ecx + 02Ch]
mov ecx, dword ptr [esp + 014h]
mov esi, eax
mov ebx, dword ptr [esi]
fld st(0)
mov edi, ecx
mov dword ptr [edi], ebx
mov ebx, dword ptr [esi + 4]
mov dword ptr [edi + 4], ebx
mov esi, dword ptr [esi + 8]
mov dword ptr [edi + 8], esi
fmul dword ptr [eax + 4]
fld st(2)
pop edi
fmul dword ptr [eax]
pop esi
pop ebx
faddp st(1), st(0)
fld dword ptr [eax + 8]
mov dword ptr [ecx + 8], 0
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld st(0)
fmul dword ptr [ecx]
fsubr st(0), st(3)
fst dword ptr [esp + 4]
fstp dword ptr [ecx]
fmul dword ptr [ecx + 4]
fsubr st(0), st(1)
fstp st(2)
fstp st(0)
fst dword ptr [ecx + 4]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 4]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86f360]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_654c27
mov eax, dword ptr [edx + 014h]
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
ret 8
loc_654c27:
call near ptr _ZN7CVector9NormaliseEv
ret 8
db 090h
.text ends
end
