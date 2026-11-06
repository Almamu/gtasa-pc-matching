.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_ESCALATORSTEP:byte
extern MI_ESCALATORSTEP8:byte
extern _ZN10CEscalator9SwitchOffEv:near
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CObjectC2Eib:near
extern _ZN7CObjectnwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical12RemoveAndAddEv:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern __ftol2:near
extern _eh_handler_717d30:near
extern fOne:byte
extern g_blendDist_:byte
extern unk_858cec:byte
extern unk_858ee8:byte
extern unk_858f84:byte
extern unk_863c00:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN10CEscalator6UpdateEv
public loc_717d69
public loc_717d6e
public loc_717dd0
public loc_717dd7
public loc_717ddc
public loc_717e16
public loc_717e46
public loc_717e48
public loc_717e73
public loc_717e7c
public loc_717e90
public loc_717e9f
public loc_717eb5
public loc_717ee5
public loc_717ee7
public loc_717f28
public loc_717f31
public loc_717f59
public loc_717f70
public loc_717f7b
public loc_717fab
public loc_717fc0
public loc_717fe3
public loc_718079
public loc_718137
public loc_71813f
public loc_71814d
public loc_718164
public loc_718182
public loc_718220
public loc_7182f1
public loc_7182f9
public loc_718311
public loc_718333
public loc_718351
public loc_7183f8
public loc_7184ca
public loc_7184d2
public loc_7184ea
public loc_71850c
public loc_71851a
public loc_71851f
public loc_71856d
.text segment byte public use32 'CODE'
_ZN10CEscalator6UpdateEv:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_717d30
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
push ebp
push esi
mov esi, ecx
mov al, byte ptr [esi + 079h]
test al, al
push edi
jne near ptr loc_717f7b
mov eax, dword ptr ds:[unk_b6f03c]
xor ebp, ebp
cmp eax, ebp
je short loc_717d69
add eax, 030h
jmp short loc_717d6e
loc_717d69:
mov eax, offset unk_b6f02c
loc_717d6e:
fld dword ptr [eax + 8]
fsub dword ptr [esi + 098h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 094h]
fld dword ptr [eax]
fsub dword ptr [esi + 090h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fld dword ptr [esi + 09Ch]
fadd dword ptr ds:[g_blendDist_]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_717f70
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov eax, dword ptr [edx + 8]
xor edi, edi
xor ecx, ecx
cmp eax, ebp
jle short loc_717ddc
mov edx, dword ptr [edx + 4]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_717dd0:
cmp byte ptr [ecx + edx*1], 0
js short loc_717dd7
inc edi
loc_717dd7:
inc ecx
cmp ecx, eax
jl short loc_717dd0
loc_717ddc:
mov ecx, dword ptr [esi + 07Ch]
mov edx, dword ptr [esi + 080h]
mov ebx, dword ptr [esi + 084h]
add edx, ecx
lea edx, [edx + ebx*1 + 0Ah]
sub eax, edi
cmp eax, edx
jle near ptr loc_717f70
or ebx, 0FFFFFFFFh
test ecx, ecx
mov byte ptr [esi + 079h], 1
mov dword ptr [esi + 0A0h], ebp
jle near ptr loc_717e9f
lea edi, [esi + 0A8h]
loc_717e16:
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 068h], 0
je short loc_717e46
movzx ecx, word ptr ds:[MI_ESCALATORSTEP]
push 1
push ecx
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
jmp short loc_717e48
loc_717e46:
xor eax, eax
loc_717e48:
test eax, eax
mov dword ptr [esp + 068h], ebx
mov dword ptr [edi], eax
je short loc_717e90
mov ecx, dword ptr [eax + 014h]
fld dword ptr [esi + 014h]
test ecx, ecx
fld dword ptr [esi + 010h]
fld dword ptr [esi + 0Ch]
je short loc_717e73
fstp dword ptr [ecx + 030h]
mov edx, dword ptr [eax + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [eax + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_717e7c
loc_717e73:
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
fstp dword ptr [eax + 0Ch]
loc_717e7c:
mov ecx, dword ptr [edi]
push ecx
call near ptr _ZN6CWorld3AddEP7CEntity
mov edx, dword ptr [edi]
add esp, 4
mov byte ptr [edx + 013Ch], 5
loc_717e90:
mov eax, dword ptr [esi + 07Ch]
inc ebp
add edi, 4
cmp ebp, eax
jl near ptr loc_717e16
loc_717e9f:
mov eax, dword ptr [esi + 080h]
add eax, dword ptr [esi + 084h]
xor edi, edi
test eax, eax
jle near ptr loc_717f70
loc_717eb5:
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 068h], 1
je short loc_717ee5
movzx ecx, word ptr ds:[MI_ESCALATORSTEP8]
push 1
push ecx
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
jmp short loc_717ee7
loc_717ee5:
xor eax, eax
loc_717ee7:
mov edx, dword ptr [esi + 07Ch]
add edx, edi
mov dword ptr [esi + edx*4 + 0A8h], eax
mov eax, dword ptr [esi + 07Ch]
add eax, edi
mov eax, dword ptr [esi + eax*4 + 0A8h]
test eax, eax
mov dword ptr [esp + 068h], ebx
je short loc_717f59
mov ecx, dword ptr [eax + 014h]
fld dword ptr [esi + 014h]
test ecx, ecx
fld dword ptr [esi + 010h]
fld dword ptr [esi + 0Ch]
je short loc_717f28
fstp dword ptr [ecx + 030h]
mov ecx, dword ptr [eax + 014h]
fstp dword ptr [ecx + 034h]
mov edx, dword ptr [eax + 014h]
fstp dword ptr [edx + 038h]
jmp short loc_717f31
loc_717f28:
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
fstp dword ptr [eax + 0Ch]
loc_717f31:
mov eax, dword ptr [esi + 07Ch]
add eax, edi
mov ecx, dword ptr [esi + eax*4 + 0A8h]
push ecx
call near ptr _ZN6CWorld3AddEP7CEntity
mov edx, dword ptr [esi + 07Ch]
add esp, 4
add edx, edi
mov eax, dword ptr [esi + edx*4 + 0A8h]
mov byte ptr [eax + 013Ch], 5
loc_717f59:
mov ecx, dword ptr [esi + 080h]
mov edx, dword ptr [esi + 084h]
inc edi
add ecx, edx
cmp edi, ecx
jl near ptr loc_717eb5
loc_717f70:
mov al, byte ptr [esi + 079h]
test al, al
je near ptr loc_71856d
loc_717f7b:
mov al, byte ptr [esi + 07Ah]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
test al, al
fmul dword ptr ds:[unk_858cec]
je short loc_717fab
fsubr dword ptr [esi + 0A0h]
fadd dword ptr ds:[fOne]
fld st(0)
call near ptr __ftol2
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
jmp short loc_717fc0
loc_717fab:
fadd dword ptr [esi + 0A0h]
fld st(0)
call near ptr __ftol2
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
loc_717fc0:
mov eax, dword ptr [esi + 07Ch]
fsubr st(0), st(1)
test eax, eax
mov dword ptr [esp + 010h], 0
fstp dword ptr [esi + 0A0h]
fstp st(0)
jle near ptr loc_718164
lea edi, [esi + 0A8h]
loc_717fe3:
fld dword ptr [esi + 018h]
lea ecx, [esp + 018h]
fsub dword ptr [esi + 0Ch]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 01Ch]
fsub dword ptr [esi + 010h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 020h]
fsub dword ptr [esi + 014h]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_863c00]
mov al, byte ptr [esi + 07Ah]
test al, al
fstp dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
mov ebp, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 05Ch], edx
je short loc_718079
fld dword ptr [esp + 024h]
fchs
fstp dword ptr [esp + 030h]
mov ebx, dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fchs
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
mov ebp, dword ptr [esp + 034h]
fchs
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 05Ch], eax
loc_718079:
mov eax, dword ptr [edi]
test eax, eax
je near ptr loc_71814d
fild dword ptr [esp + 010h]
lea ecx, [esi + 030h]
push ecx
mov ecx, dword ptr [eax + 014h]
fsub dword ptr [esi + 0A0h]
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 054h]
fld dword ptr [esi + 018h]
fsub st(0), st(1)
fstp dword ptr [esp + 040h]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 01Ch]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 044h]
fld dword ptr [esi + 020h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CMatrixaSERKS_
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 034h], ecx
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 038h], ecx
mov edx, dword ptr [edi]
mov eax, dword ptr [esp + 05Ch]
add edx, 044h
mov dword ptr [edx], ebx
mov dword ptr [edx + 4], ebp
mov dword ptr [edx + 8], eax
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 018h]
test ecx, ecx
je short loc_71813f
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax + 014h]
add ecx, 010h
test edx, edx
push ecx
je short loc_718137
mov ecx, edx
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_71813f
loc_718137:
lea ecx, [eax + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_71813f:
mov ecx, dword ptr [edi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, dword ptr [edi]
call near ptr _ZN9CPhysical12RemoveAndAddEv
loc_71814d:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 07Ch]
inc eax
add edi, 4
cmp eax, ecx
mov dword ptr [esp + 010h], eax
jl near ptr loc_717fe3
loc_718164:
mov eax, dword ptr [esi + 080h]
test eax, eax
mov dword ptr [esp + 010h], 0
jle near ptr loc_718333
mov dword ptr [esp + 014h], 4
loc_718182:
fld dword ptr [esi + 0Ch]
mov edi, dword ptr [esi + 07Ch]
fsub dword ptr [esi]
mov ecx, dword ptr [esp + 010h]
add edi, ecx
lea ecx, [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 010h]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 014h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_863c00]
mov al, byte ptr [esi + 07Ah]
test al, al
fstp dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
mov ebp, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 05Ch], ecx
je short loc_718220
fld dword ptr [esp + 024h]
fchs
fstp dword ptr [esp + 03Ch]
mov ebx, dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
fchs
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 02Ch]
mov ebp, dword ptr [esp + 040h]
fchs
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 05Ch], edx
loc_718220:
mov eax, dword ptr [esi + edi*4 + 0A8h]
test eax, eax
je near ptr loc_718311
fild dword ptr [esp + 014h]
lea ecx, [esi + 030h]
push ecx
mov ecx, dword ptr [eax + 014h]
fadd dword ptr [esi + 0A0h]
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 054h]
fadd dword ptr [esi]
fstp dword ptr [esp + 034h]
fstp st(0)
fld dword ptr [esp + 050h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 054h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 03Ch]
call near ptr _ZN7CMatrixaSERKS_
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 034h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [eax + 038h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [esp + 05Ch]
add edx, 044h
mov dword ptr [edx], ebx
mov dword ptr [edx + 4], ebp
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esi + edi*4 + 0A8h]
mov ecx, dword ptr [eax + 018h]
test ecx, ecx
je short loc_7182f9
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax + 014h]
add ecx, 010h
test edx, edx
push ecx
je short loc_7182f1
mov ecx, edx
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_7182f9
loc_7182f1:
lea ecx, [eax + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_7182f9:
mov ecx, dword ptr [esi + edi*4 + 0A8h]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, dword ptr [esi + edi*4 + 0A8h]
call near ptr _ZN9CPhysical12RemoveAndAddEv
loc_718311:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
mov ecx, dword ptr [esi + 080h]
inc eax
add edx, 8
cmp eax, ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], edx
jl near ptr loc_718182
loc_718333:
mov eax, dword ptr [esi + 084h]
test eax, eax
mov dword ptr [esp + 010h], 0
jle near ptr loc_71850c
mov dword ptr [esp + 014h], 4
loc_718351:
fld dword ptr [esi + 024h]
mov edi, dword ptr [esi + 07Ch]
fsub dword ptr [esi + 018h]
mov edx, dword ptr [esi + 080h]
mov ecx, dword ptr [esp + 010h]
add edi, edx
fstp dword ptr [esp + 018h]
add edi, ecx
fld dword ptr [esi + 028h]
lea ecx, [esp + 018h]
fsub dword ptr [esi + 01Ch]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 02Ch]
fsub dword ptr [esi + 020h]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_863c00]
mov al, byte ptr [esi + 07Ah]
test al, al
fstp dword ptr [esp + 024h]
mov ebp, dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
mov ebx, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_863c00]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 05Ch], ecx
je short loc_7183f8
fld dword ptr [esp + 024h]
fchs
fstp dword ptr [esp + 03Ch]
mov ebp, dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
fchs
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 02Ch]
mov ebx, dword ptr [esp + 040h]
fchs
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 05Ch], edx
loc_7183f8:
mov eax, dword ptr [esi + edi*4 + 0A8h]
test eax, eax
je near ptr loc_7184ea
fild dword ptr [esp + 014h]
lea ecx, [esi + 030h]
push ecx
mov ecx, dword ptr [eax + 014h]
fadd dword ptr [esi + 0A0h]
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 054h]
fadd dword ptr [esi + 018h]
fstp dword ptr [esp + 034h]
fstp st(0)
fld dword ptr [esp + 050h]
fadd dword ptr [esi + 01Ch]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 054h]
fadd dword ptr [esi + 020h]
fstp dword ptr [esp + 03Ch]
call near ptr _ZN7CMatrixaSERKS_
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 034h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [eax + 038h], ecx
mov edx, dword ptr [esi + edi*4 + 0A8h]
mov eax, dword ptr [esp + 05Ch]
add edx, 044h
mov dword ptr [edx], ebp
mov dword ptr [edx + 4], ebx
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esi + edi*4 + 0A8h]
mov ecx, dword ptr [eax + 018h]
test ecx, ecx
je short loc_7184d2
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax + 014h]
add ecx, 010h
test edx, edx
push ecx
je short loc_7184ca
mov ecx, edx
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_7184d2
loc_7184ca:
lea ecx, [eax + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_7184d2:
mov ecx, dword ptr [esi + edi*4 + 0A8h]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, dword ptr [esi + edi*4 + 0A8h]
call near ptr _ZN9CPhysical12RemoveAndAddEv
loc_7184ea:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
mov ecx, dword ptr [esi + 084h]
inc eax
add edx, 8
cmp eax, ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], edx
jl near ptr loc_718351
loc_71850c:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_71851a
add eax, 030h
jmp short loc_71851f
loc_71851a:
mov eax, offset unk_b6f02c
loc_71851f:
fld dword ptr [eax]
fsub dword ptr [esi + 090h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 094h]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 098h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esi + 09Ch]
fadd dword ptr ds:[unk_858f84]
fcompp
fnstsw ax
test ah, 5
jp short loc_71856d
mov ecx, esi
call near ptr _ZN10CEscalator9SwitchOffEv
loc_71856d:
mov ecx, dword ptr [esp + 060h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret
.text ends
end
