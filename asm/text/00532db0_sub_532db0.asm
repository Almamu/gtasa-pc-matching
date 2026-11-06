.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather7WindDirE:byte
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern unk_858c58:byte
extern windVelocY:byte
extern windVelocZ:byte
public sub_532db0
public loc_532eaf
public loc_532ed2
public loc_532ef6
public loc_532f1a
public loc_532f3e
public loc_532f62
public loc_532f86
public loc_532faa
public loc_532fce
public loc_532ff4
public loc_532ffc
public loc_53300f
.text segment byte public use32 'CODE'
sub_532db0:
sub esp, 030h
mov eax, dword ptr ds:[_ZN8CWeather7WindDirE]
mov edx, dword ptr ds:[windVelocZ]
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fadd dword ptr ds:[unk_858c58]
push esi
mov esi, ecx
mov ecx, dword ptr ds:[windVelocY]
mov dword ptr [esp + 8], ecx
fld dword ptr [esp + 8]
fadd dword ptr ds:[unk_858c58]
mov dword ptr [esp + 0Ch], edx
fxch st(1)
mov dword ptr [esp + 018h], 03DCCCCCDh
mov edx, dword ptr [esp + 018h]
fchs
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 4], eax
fchs
mov dword ptr [esp + 0Ch], edx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 8], ecx
lea ecx, [esp + 4]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 4]
push eax
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 030h]
push edx
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 8]
push edx
lea eax, [esp + 030h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr [esi + 014h]
add esp, 0Ch
test eax, eax
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
jne short loc_532eaf
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532eaf:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532ed2
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532ed2:
mov eax, dword ptr [esp + 014h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532ef6
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532ef6:
mov eax, dword ptr [esp + 018h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532f1a
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532f1a:
mov eax, dword ptr [esp + 4]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 010h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532f3e
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532f3e:
mov eax, dword ptr [esp + 8]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 014h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532f62
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532f62:
mov eax, dword ptr [esp + 0Ch]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 018h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532f86
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532f86:
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 020h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532faa
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532faa:
mov eax, dword ptr [esp + 020h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 024h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_532fce
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_532fce:
mov eax, dword ptr [esp + 024h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 028h], eax
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_532ffc
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_532ff4
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_532ffc
loc_532ff4:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_532ffc:
mov esi, dword ptr [esi + 018h]
test esi, esi
je short loc_53300f
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
add esp, 4
loc_53300f:
pop esi
add esp, 030h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
