.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox:near
extern _ZN8CColLineC2ERK7CVectorS2_:near
public sub_415590
.text segment byte public use32 'CODE'
sub_415590:
sub esp, 03Ch
mov eax, dword ptr [esp + 040h]
fld dword ptr [eax + 0Ch]
push esi
mov esi, dword ptr [esp + 04Ch]
push edi
mov ecx, 7
lea edi, [esp + 8]
rep movsd
fld dword ptr [esp + 8]
fsub st(0), st(1)
fstp dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fsub st(0), st(1)
mov ecx, dword ptr [esp + 04Ch]
push ecx
push eax
fstp dword ptr [esp + 018h]
lea ecx, [esp + 02Ch]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fadd st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
call near ptr _ZN8CColLineC2ERK7CVectorS2_
lea edx, [esp + 8]
push edx
lea eax, [esp + 028h]
push eax
call near ptr _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox
add esp, 8
test al, al
pop edi
setne al
pop esi
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
