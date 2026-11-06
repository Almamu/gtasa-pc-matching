.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fTrainPlaneLODDistance:byte
extern unk_858c98:byte
public sub_429520
public loc_429549
public loc_429562
public loc_42956e
public loc_429571
public loc_4295f1
.text segment byte public use32 'CODE'
sub_429520:
sub esp, 0Ch
push esi
mov esi, dword ptr [esp + 014h]
mov dl, byte ptr [esi + 042Ch]
mov al, byte ptr [esi + 0513h]
and dl, 0EFh
test al, al
mov byte ptr [esi + 042Ch], dl
je short loc_429549
cmp al, 1
jne near ptr loc_4295f1
loc_429549:
mov edx, dword ptr [esp + 018h]
test edx, edx
je near ptr loc_4295f1
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_429562
lea ecx, [esi + 4]
loc_429562:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_42956e
add eax, 030h
jmp short loc_429571
loc_42956e:
lea eax, [edx + 4]
loc_429571:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 4]
fst dword ptr [esp + 8]
fld st(1)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 4]
fmul dword ptr [esp + 4]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[fTrainPlaneLODDistance]
fnstsw ax
test ah, 5
jp short loc_4295f1
lea ecx, [esp + 4]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esi + 014h]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esp + 8]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 4]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 041h
jne short loc_4295f1
or byte ptr [esi + 042Ch], 010h
loc_4295f1:
pop esi
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
