.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathNode__GetCoors:near
extern CVector__Add:near
extern CVector__Scale:near
extern CVector__Sub:near
extern _Z15FindPlayerCoorsi:near
extern _Z16FindPlayerWantedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN11CRoadBlocks13NumRoadBlocksE:byte
extern _ZN11CRoadBlocks14RoadBlockNodesE:byte
extern _ZN11CRoadBlocks17aScriptRoadBlocksE:byte
extern _ZN11CRoadBlocks20GetRoadBlockNodeInfoE12CNodeAddressRfR7CVector:near
extern _ZN11CRoadBlocks26bGenerateDynamicRoadBlocksE:byte
extern _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j:near
extern _ZN11CRoadBlocks7InOrOutE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4629e0:near
extern _rand:near
extern unk_858620:byte
extern unk_858b8c:byte
extern unk_858c48:byte
extern unk_858ca4:byte
extern unk_858cb0:byte
extern unk_85991c:byte
extern unk_859ce4:byte
extern unk_859ce8:byte
extern unk_96f854:byte
extern unk_a43abc:byte
extern unk_a43ac0:byte
extern unk_a43ac4:byte
extern unk_a43ac8:byte
extern unk_a43acc:byte
extern unk_a43ad0:byte
extern unk_a43ad1:byte
extern unk_a43ad2:byte
public _ZN11CRoadBlocks18GenerateRoadBlocksEv
public loc_462a6e
public loc_462aa6
public loc_462ab5
public loc_462d98
public loc_462d9f
public loc_462ebc
public loc_462ed0
public loc_4631f7
public loc_4632c2
public loc_4632c4
public loc_4632c8
public loc_4632db
public loc_4632e2
public loc_4632ee
public loc_4632f5
.text segment byte public use32 'CODE'
_ZN11CRoadBlocks18GenerateRoadBlocksEv:
push -1
push offset _eh_handler_4629e0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 02F4h
push ebx
push ebp
push esi
xor esi, esi
push edi
mov dword ptr [esp + 0288h], esi
mov dword ptr [esp + 028Ch], esi
mov dword ptr [esp + 030Ch], esi
mov dword ptr [esp + 02D0h], esi
mov dword ptr [esp + 02D4h], esi
push -1
mov byte ptr [esp + 0310h], 1
call near ptr _Z16FindPlayerWantedi
add esp, 4
cmp word ptr [eax + 01Ch], si
je near ptr loc_462d98
push esi
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_462d98
mov al, byte ptr ds:[_ZN11CRoadBlocks26bGenerateDynamicRoadBlocksE]
test al, al
jne short loc_462a6e
mov ecx, 051h
mov eax, 01010101h
mov edi, offset _ZN11CRoadBlocks7InOrOutE
rep stosd
stosb
loc_462a6e:
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and ecx, 0Fh
imul ecx, ecx, 0145h
mov eax, ecx
cdq
and edx, 0Fh
add eax, edx
mov ebp, eax
lea eax, [ecx + 0145h]
cdq
and edx, 0Fh
add eax, edx
mov ecx, eax
sar ebp, 4
sar ecx, 4
mov byte ptr ds:[_ZN11CRoadBlocks26bGenerateDynamicRoadBlocksE], 1
mov dword ptr [esp + 02Ch], ecx
loc_462aa6:
mov eax, dword ptr ds:[_ZN11CRoadBlocks13NumRoadBlocksE]
cmp eax, ecx
mov dword ptr [esp + 018h], ebp
jl short loc_462ab5
mov eax, ecx
loc_462ab5:
cmp ebp, eax
jge near ptr loc_462d9f
mov edi, dword ptr [ebp*4 + _ZN11CRoadBlocks14RoadBlockNodesE]
movzx eax, di
mov eax, dword ptr [eax*4 + unk_96f854]
cmp eax, esi
mov dword ptr [esp + 010h], edi
je near ptr loc_4632e2
mov esi, edi
shr esi, 010h
imul esi, esi, 01Ch
movsx ecx, word ptr [esi + eax*1 + 8]
add esi, eax
mov dword ptr [esp + 010h], ecx
lea edx, [esp + 01C4h]
fild dword ptr [esp + 010h]
push -1
push edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 094h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [esp + 094h]
add esp, 8
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_859ce8]
fnstsw ax
test ah, 041h
jne near ptr loc_4632db
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_85991c]
fnstsw ax
test ah, 5
jp near ptr loc_4632db
movsx eax, word ptr [esi + 0Ah]
mov dword ptr [esp + 014h], eax
lea ecx, [esp + 0218h]
push -1
fild dword ptr [esp + 018h]
push ecx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 040h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 4]
fsub dword ptr [esp + 040h]
add esp, 8
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_859ce8]
fnstsw ax
test ah, 041h
jne near ptr loc_4632db
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_85991c]
fnstsw ax
test ah, 5
jp near ptr loc_4632db
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_85991c]
fnstsw ax
test ah, 5
jp near ptr loc_4632db
mov al, byte ptr [ebp + _ZN11CRoadBlocks7InOrOutE]
test al, al
jne near ptr loc_4632e2
push -1
mov byte ptr [ebp + _ZN11CRoadBlocks7InOrOutE], 1
call near ptr _Z16FindPlayerWantedi
movzx ebx, word ptr [eax + 01Ch]
add esp, 4
call near ptr _rand
and eax, 07Fh
cmp eax, ebx
jge near ptr loc_4632e2
lea edx, [esp + 01Ch]
push edx
lea eax, [esp + 02Ch]
push eax
push edi
call near ptr _ZN11CRoadBlocks20GetRoadBlockNodeInfoE12CNodeAddressRfR7CVector
add esp, 0Ch
test al, al
je near ptr loc_4632e2
mov al, byte ptr [esi + 016h]
test al, al
je near ptr loc_462ebc
movzx ecx, al
mov dword ptr [esp + 010h], ecx
lea edx, [esp + 01Ch]
fild dword ptr [esp + 010h]
push edx
lea eax, [esp + 01F8h]
fmul dword ptr ds:[unk_858620]
fstp dword ptr [esp + 014h]
mov ebp, dword ptr [esp + 014h]
push ebp
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 0C0h]
push ecx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 019Ch]
push edx
call near ptr CVector__Add
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b8c]
mov edi, eax
lea eax, [esp + 028h]
push eax
fadd dword ptr [esp + 020h]
lea ecx, [esp + 0E4h]
fstp dword ptr [esp + 020h]
mov ebx, dword ptr [esp + 020h]
push ebx
push ecx
call near ptr CVector__Scale
add esp, 018h
push eax
lea edx, [esp + 0234h]
push edx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 0F4h]
push eax
call near ptr CVector__Add
mov edx, dword ptr [edi]
add esp, 0Ch
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 01CCh]
push ebx
push edx
call near ptr CVector__Scale
add esp, 028h
push eax
lea eax, [esp + 0108h]
push eax
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0214h]
push ecx
call near ptr CVector__Sub
mov edi, eax
lea edx, [esp + 028h]
push edx
lea eax, [esp + 012Ch]
push ebp
push eax
call near ptr CVector__Scale
add esp, 018h
push eax
lea ecx, [esp + 09Ch]
push ecx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 013Ch]
push edx
call near ptr CVector__Sub
mov edx, dword ptr [edi]
add esp, 0Ch
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
mov ebp, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 048h]
add esp, 01Ch
inc ebp
xor esi, esi
jmp near ptr loc_462aa6
loc_462d98:
mov byte ptr ds:[_ZN11CRoadBlocks26bGenerateDynamicRoadBlocksE], 0
loc_462d9f:
mov esi, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and esi, 0Fh
imul esi, esi, 01Ch
mov al, byte ptr [esi + unk_a43ad0]
test al, al
je near ptr loc_4632f5
fld dword ptr [esi + unk_a43ac0]
lea ecx, [esp + 080h]
fadd dword ptr [esi + unk_a43acc]
push -1
fld dword ptr [esi + unk_a43abc]
push ecx
fadd dword ptr [esi + unk_a43ac8]
fld dword ptr [esi + unk_a43ac4]
fadd dword ptr [esi + _ZN11CRoadBlocks17aScriptRoadBlocksE]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 03Ch]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 034h]
add esp, 8
fsub dword ptr [eax + 8]
fld dword ptr [esp + 030h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 034h]
fsub dword ptr [eax]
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
fcomp dword ptr ds:[unk_85991c]
fnstsw ax
test ah, 5
jp near ptr loc_4632ee
mov al, byte ptr [esi + unk_a43ad1]
test al, al
je near ptr loc_4632f5
movzx edx, byte ptr [esi + unk_a43ad2]
mov ecx, dword ptr [esi + unk_a43ac4]
push edx
mov edx, dword ptr [esi + unk_a43ac8]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esi + unk_a43acc]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esi + _ZN11CRoadBlocks17aScriptRoadBlocksE]
mov ecx, dword ptr [esi + unk_a43abc]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esi + unk_a43ac0]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
add esp, 01Ch
mov byte ptr [esi + unk_a43ad1], 0
jmp near ptr loc_4632f5
loc_462ebc:
mov eax, dword ptr ds:[_ZN11CRoadBlocks13NumRoadBlocksE]
xor ebx, ebx
test eax, eax
jle near ptr loc_4631f7
jmp short loc_462ed0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_462ed0:
cmp ebp, ebx
mov eax, dword ptr [ebx*4 + _ZN11CRoadBlocks14RoadBlockNodesE]
mov dword ptr [esp + 010h], eax
je near ptr loc_4632c8
mov cl, byte ptr [ebx + _ZN11CRoadBlocks7InOrOutE]
test cl, cl
jne near ptr loc_4632c8
movzx ecx, ax
mov eax, dword ptr [ecx*4 + unk_96f854]
test eax, eax
je near ptr loc_4632c8
mov edi, dword ptr [esp + 010h]
shr edi, 010h
imul edi, edi, 01Ch
lea edx, [esp + 023Ch]
push edx
mov ecx, esi
add edi, eax
call near ptr CPathNode__GetCoors
mov ebp, eax
lea eax, [esp + 014Ch]
push eax
mov ecx, edi
call near ptr CPathNode__GetCoors
fld dword ptr [ebp]
fsub dword ptr [eax]
fcom dword ptr ds:[unk_859ce4]
fnstsw ax
test ah, 041h
jne near ptr loc_4632c2
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 5
jp near ptr loc_4632c4
lea ecx, [esp + 01DCh]
push ecx
mov ecx, esi
call near ptr CPathNode__GetCoors
lea edx, [esp + 0164h]
push edx
mov ecx, edi
mov ebp, eax
call near ptr CPathNode__GetCoors
fld dword ptr [ebp + 4]
fsub dword ptr [eax + 4]
fcom dword ptr ds:[unk_859ce4]
fnstsw ax
test ah, 041h
jne near ptr loc_4632c2
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 5
jp near ptr loc_4632c4
mov edx, dword ptr [esp + 010h]
lea eax, [esp + 064h]
push eax
lea ecx, [esp + 034h]
push ecx
push edx
call near ptr _ZN11CRoadBlocks20GetRoadBlockNodeInfoE12CNodeAddressRfR7CVector
add esp, 0Ch
test al, al
je near ptr loc_4632c4
fld dword ptr [esp + 028h]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 044h
jp near ptr loc_4632c4
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fabs
fcomp dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 041h
jne near ptr loc_4632c4
lea eax, [esp + 040h]
push eax
lea ecx, [esp + 0228h]
push ecx
mov ecx, esi
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 04Ch], 0
mov dword ptr [esp + 050h], 03F800000h
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 0184h]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 058h], ecx
mov edx, dword ptr [eax + 4]
add esp, 0Ch
mov dword ptr [esp + 050h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 070h]
push ecx
lea edx, [esp + 0A8h]
push edx
mov ecx, edi
mov dword ptr [esp + 05Ch], eax
mov dword ptr [esp + 078h], 0
mov dword ptr [esp + 07Ch], 0
mov dword ptr [esp + 080h], 03F800000h
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 0B8h]
push eax
call near ptr CVector__Add
mov ecx, dword ptr [eax]
push 0
push 0
push 0
push 0
push 0
push 0
mov dword ptr [esp + 07Ch], ecx
mov edx, dword ptr [eax + 4]
push 0
push 1
mov dword ptr [esp + 088h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 0A8h]
push ecx
lea edx, [esp + 0308h]
mov dword ptr [esp + 090h], eax
push edx
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 084h]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 03Ch
test al, al
jne near ptr loc_4632c4
lea edx, [esp + 0C8h]
push edx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 0E4h]
push eax
mov ecx, edi
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0100h]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b8c]
lea eax, [esp + 01Ch]
push eax
lea edx, [esp + 0114h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
push ecx
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 012Ch]
push eax
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0148h]
push ecx
call near ptr CVector__Sub
lea edx, [esp + 028h]
mov ebp, eax
mov eax, dword ptr [esp + 01Ch]
push edx
push eax
lea ecx, [esp + 016Ch]
push ecx
call near ptr CVector__Scale
add esp, 018h
push eax
lea edx, [esp + 0174h]
push edx
mov ecx, edi
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 0190h]
push eax
call near ptr CVector__Add
mov edx, dword ptr [ebp]
add esp, 0Ch
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
add esp, 01Ch
mov byte ptr [ebx + _ZN11CRoadBlocks7InOrOutE], 1
mov ebp, dword ptr [esp + 018h]
loc_4631f7:
cmp ebx, dword ptr ds:[_ZN11CRoadBlocks13NumRoadBlocksE]
jne near ptr loc_4632e2
fld dword ptr [esp + 028h]
lea ecx, [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
push ecx
lea edx, [esp + 01A4h]
fstp dword ptr [esp + 014h]
mov ebx, dword ptr [esp + 014h]
push ebx
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 01BCh]
push eax
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 01D8h]
push ecx
call near ptr CVector__Sub
lea edx, [esp + 028h]
push edx
mov edi, eax
lea eax, [esp + 01F8h]
push ebx
push eax
call near ptr CVector__Scale
add esp, 018h
push eax
lea ecx, [esp + 0204h]
push ecx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 088h]
push edx
call near ptr CVector__Add
mov edx, dword ptr [edi]
add esp, 0Ch
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
mov ecx, dword ptr [esp + 048h]
add esp, 01Ch
inc ebp
xor esi, esi
jmp near ptr loc_462aa6
loc_4632c2:
fstp st(0)
loc_4632c4:
mov ebp, dword ptr [esp + 018h]
loc_4632c8:
mov eax, dword ptr ds:[_ZN11CRoadBlocks13NumRoadBlocksE]
inc ebx
cmp ebx, eax
jl near ptr loc_462ed0
jmp near ptr loc_4631f7
loc_4632db:
mov byte ptr [ebp + _ZN11CRoadBlocks7InOrOutE], 0
loc_4632e2:
mov ecx, dword ptr [esp + 02Ch]
inc ebp
xor esi, esi
jmp near ptr loc_462aa6
loc_4632ee:
mov byte ptr [esi + unk_a43ad1], 1
loc_4632f5:
lea ecx, [esp + 0290h]
mov byte ptr [esp + 030Ch], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0248h]
mov dword ptr [esp + 030Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 0304h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0300h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
