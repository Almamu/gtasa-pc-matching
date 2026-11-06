.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern unk_858c7c:byte
extern unk_86f650:byte
extern unk_86f654:byte
extern unk_86f658:byte
public sub_65b820
public loc_65b837
public loc_65b83a
public loc_65b903
public loc_65b906
.text segment byte public use32 'CODE'
sub_65b820:
sub esp, 028h
push esi
push edi
mov edi, dword ptr [esp + 034h]
mov eax, dword ptr [edi + 014h]
test eax, eax
mov esi, ecx
je short loc_65b837
add eax, 030h
jmp short loc_65b83a
loc_65b837:
lea eax, [edi + 4]
loc_65b83a:
fld dword ptr [eax]
lea ecx, [esp + 018h]
fsub dword ptr [esi + 0Ch]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 4]
mov dword ptr [esp + 020h], 0
fsub dword ptr [esi + 010h]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_86f650]
mov eax, dword ptr ds:[unk_86f650]
fchs
mov dword ptr [esp + 0Ch], eax
fstp dword ptr [esp + 034h]
call near ptr _rand
mov dword ptr [esp + 8], eax
fild dword ptr [esp + 8]
mov ecx, dword ptr ds:[unk_86f658]
mov edx, dword ptr ds:[unk_86f654]
mov dword ptr [esp + 8], ecx
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 034h]
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
mov dword ptr [esp + 034h], edx
fld st(0)
fcos
fstp dword ptr [esp + 014h]
fsin
fstp dword ptr [esp + 010h]
call near ptr _rand
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 8]
fsub dword ptr [esp + 034h]
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 014h]
fld st(0)
fadd st(0), st(2)
fmul st(0), st(3)
fstp dword ptr [esp + 024h]
fsub st(0), st(1)
fmulp st(2), st(0)
fstp st(0)
je short loc_65b903
add eax, 030h
jmp short loc_65b906
loc_65b903:
lea eax, [edi + 4]
loc_65b906:
fld dword ptr [esp + 024h]
pop edi
fadd dword ptr [eax]
fstp dword ptr [esi + 018h]
fadd dword ptr [eax + 4]
fstp dword ptr [esi + 01Ch]
mov eax, dword ptr [eax + 8]
mov dword ptr [esi + 020h], eax
pop esi
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
