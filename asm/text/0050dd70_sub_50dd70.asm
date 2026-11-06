.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN11CHandShaker7ProcessEf:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern gHandShaker:byte
extern sub_50d7a0:near
extern unk_8ccb9c:byte
extern unk_b6eca8:byte
extern unk_b6ecdc:byte
public sub_50dd70
public loc_50de80
public loc_50e01a
.text segment byte public use32 'CODE'
sub_50dd70:
sub esp, 024h
mov eax, dword ptr [esp + 02Ch]
fld dword ptr [eax]
push ebx
push ebp
mov ebp, dword ptr [esp + 030h]
fsub dword ptr [ebp]
mov ebx, ecx
push esi
lea esi, [ebx + 0190h]
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
push edi
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 014h]
fsub dword ptr [ebp + 8]
mov eax, esi
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fsin
mov edx, ebp
mov ecx, dword ptr [edx]
lea eax, [ebx + 019Ch]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
lea edi, [ebx + 01B4h]
mov eax, edi
mov dword ptr [esp + 020h], 0
mov edx, dword ptr [esp + 020h]
push edi
push esi
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 024h]
fcos
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
lea edx, [esp + 018h]
push edx
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esi]
mov ecx, dword ptr [eax]
fcomp dword ptr ds:[fZero]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
fnstsw ax
add esp, 0Ch
test ah, 044h
jp short loc_50de80
fld dword ptr [ebx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_50de80
mov dword ptr [esi], 038D1B717h
mov dword ptr [ebx + 0194h], 038D1B717h
loc_50de80:
push edi
lea ecx, [esp + 020h]
push esi
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [edx + 8], eax
mov dword ptr [ebx + 0B4h], ecx
mov edx, dword ptr ds:[Camera]
push 03ECCCCCDh
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 014h
mov ecx, ebx
call near ptr sub_50d7a0
mov ecx, dword ptr [esp + 04Ch]
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
push ecx
mov ecx, offset gHandShaker
mov dword ptr ds:[unk_8ccb9c], eax
call near ptr _ZN11CHandShaker7ProcessEf
fld dword ptr ds:[unk_b6eca8]
fmul dword ptr [esp + 04Ch]
push offset unk_b6ecdc
lea edx, [esp + 02Ch]
push esi
push edx
fstp dword ptr [esp + 04Ch]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 038h]
mov eax, esi
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
add esp, 0Ch
mov ecx, esi
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fsin
mov edx, dword ptr [ebp]
mov dword ptr [ebx + 019Ch], edx
mov eax, dword ptr [ebp + 4]
mov dword ptr [ebx + 01A0h], eax
mov ecx, dword ptr [ebp + 8]
mov edx, edi
mov dword ptr [ebx + 01A4h], ecx
mov dword ptr [esp + 020h], 0
mov ecx, dword ptr [esp + 020h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 01Ch]
fcos
mov dword ptr [edx], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
push edi
lea ecx, [esp + 020h]
push esi
push ecx
mov dword ptr [edx + 8], eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esi]
mov ecx, dword ptr [eax]
fcomp dword ptr ds:[fZero]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
fnstsw ax
add esp, 0Ch
test ah, 044h
jp short loc_50e01a
fld dword ptr [ebx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_50e01a
mov dword ptr [esi], 038D1B717h
mov dword ptr [ebx + 0194h], 038D1B717h
loc_50e01a:
push edi
lea ecx, [esp + 020h]
push esi
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [edi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edi + 4], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edi + 8], edx
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
