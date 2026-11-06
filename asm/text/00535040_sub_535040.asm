.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CTimer11m_CodePauseE:byte
extern _ZN6CTimer11m_UserPauseE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather4WindE:byte
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern __ftol2:near
extern fOne:byte
extern unk_858b1c:byte
extern unk_858c98:byte
extern unk_858cc4:byte
extern unk_85ba50:byte
extern unk_86398c:byte
extern unk_863990:byte
extern unk_8ccf6c:byte
extern unk_8ccf70:byte
public _sub_535040
public loc_535071
public loc_5350df
public loc_5350e4
public loc_5350ff
public loc_535105
public loc_535138
public loc_535152
public loc_5351b6
public loc_5351fd
public loc_535220
public loc_535244
public loc_535268
public loc_53528c
public loc_5352b0
public loc_5352d6
public loc_5352de
public loc_5352f1
.text segment byte public use32 'CODE'
_sub_535040:
mov al, byte ptr ds:[_ZN6CTimer11m_UserPauseE]
sub esp, 02Ch
test al, al
push esi
mov esi, ecx
jne near ptr loc_5352f1
mov al, byte ptr ds:[_ZN6CTimer11m_CodePauseE]
test al, al
jne near ptr loc_5352f1
push edi
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ecx, [edi + 030h]
jne short loc_5350df
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_535071:
fld dword ptr [eax + 4]
fadd dword ptr [ecx]
call near ptr __ftol2
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shl eax, 6
add eax, edx
shl eax, 4
mov cx, ax
and eax, 07FFh
mov dword ptr [esp + 8], eax
fild dword ptr [esp + 8]
shr cx, 0Bh
movzx eax, cx
inc eax
fmul dword ptr ds:[unk_863990]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [eax*4 + unk_8ccf6c]
and eax, 01Fh
fxch st(1)
fmul dword ptr [eax*4 + unk_8ccf70]
faddp st(1), st(0)
fld dword ptr ds:[_ZN8CWeather4WindE]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp short loc_5350e4
fld dword ptr ds:[unk_858cc4]
jmp short loc_535105
loc_5350df:
lea eax, [edi + 030h]
jmp short loc_535071
loc_5350e4:
fld dword ptr ds:[_ZN8CWeather4WindE]
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 5
jp short loc_5350ff
fld dword ptr ds:[unk_86398c]
jmp short loc_535105
loc_5350ff:
fld dword ptr ds:[unk_85ba50]
loc_535105:
test edi, edi
fmul st(0), st(1)
fstp dword ptr [esp + 8]
fstp st(0)
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
fsubr dword ptr ds:[fOne]
fsqrt
fstp dword ptr [esp + 0Ch]
jne short loc_535138
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535138:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_535152
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535152:
mov edx, dword ptr [esi + 014h]
add edi, 020h
push edi
add edx, 010h
push edx
lea eax, [esp + 018h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 8]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [esp + 0Ch]
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 024h], ecx
fld dword ptr [esp + 014h]
pop edi
fmul dword ptr [esp + 4]
fstp dword ptr [esp + 01Ch]
jne short loc_5351b6
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5351b6:
mov eax, dword ptr [esi + 014h]
lea ecx, [esp + 018h]
push ecx
add eax, 010h
push eax
lea edx, [esp + 02Ch]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [esi + 014h]
add esp, 0Ch
test eax, eax
jne short loc_5351fd
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5351fd:
mov eax, dword ptr [esp + 0Ch]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_535220
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535220:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_535244
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535244:
mov eax, dword ptr [esp + 014h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_535268
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535268:
mov eax, dword ptr [esp + 018h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 020h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_53528c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_53528c:
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 024h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_5352b0
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5352b0:
mov eax, dword ptr [esp + 020h]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 028h], eax
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_5352de
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_5352d6
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_5352de
loc_5352d6:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_5352de:
mov esi, dword ptr [esi + 018h]
test esi, esi
je short loc_5352f1
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
add esp, 4
loc_5352f1:
pop esi
add esp, 02Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
