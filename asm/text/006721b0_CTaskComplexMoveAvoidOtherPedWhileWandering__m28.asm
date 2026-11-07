.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CVector__Add:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale_0:near
extern CheckTaskGoToPOINT:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _eh_handler_6721b0:near
extern dotProduct:near
extern dummy_66A230:near
extern fOne:byte
extern g_ikChainMan:byte
extern random:near
extern sub_645700:near
extern sub_65ed40:near
extern sub_66a850:near
extern sub_672180:near
extern unk_858b3c:byte
extern unk_86c8c0:byte
extern unk_86c938:byte
extern unk_86cd98:byte
extern unk_86fc78:byte
extern unk_870140:byte
extern unk_870144:byte
extern unk_c18d24:byte
extern unk_c18d28:byte
public CTaskComplexMoveAvoidOtherPedWhileWandering__m28
public loc_6721fc
public loc_672217
public loc_67223b
public loc_672255
public loc_6722d2
public loc_6722df
public loc_6722ee
public loc_6722f1
public loc_672306
public loc_67230e
public loc_672315
public loc_67231c
public loc_672328
public loc_67232b
public loc_672335
public loc_672425
public loc_672451
public loc_6724c4
public loc_6724c7
public loc_6724ed
public loc_672512
public loc_672515
.text segment byte public use32 'CODE'
CTaskComplexMoveAvoidOtherPedWhileWandering__m28:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6721b0
push eax
mov dword ptr fs:[0], esp
sub esp, 01Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
test eax, eax
mov al, byte ptr [esi + 05Ch]
jne short loc_672217
test al, 1
mov esi, dword ptr [esp + 030h]
je short loc_6721fc
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_6721fc
push 0FAh
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_6721fc:
and dword ptr [esi + 0478h], 0FFFFFFBFh
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
loc_672217:
test al, 2
push ebx
push ebp
push edi
mov edi, dword ptr [esp + 03Ch]
mov ebx, 1
je short loc_67223b
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push ebx
push edi
call dword ptr [eax + 018h]
test al, al
jne near ptr loc_67230e
loc_67223b:
mov al, byte ptr [esi + 048h]
test al, al
jne short loc_672255
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 040h], ecx
mov dword ptr [esi + 044h], 0C8h
mov byte ptr [esi + 048h], bl
loc_672255:
push edi
mov ecx, esi
call near ptr sub_66a850
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
je near ptr loc_672512
mov eax, dword ptr [edi + 047Ch]
mov eax, dword ptr [eax + 0274h]
cmp eax, dword ptr ds:[unk_86c938]
jle short loc_6722d2
push edi
mov ecx, esi
call near ptr dummy_66A230
push 020h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 03Ch], esi
test esi, esi
mov dword ptr [esp + 034h], 0
je short loc_672315
push 041000000h
push 0
push 0
push 07D0h
push 0
call near ptr random
add esp, 8
add eax, 01F4h
push eax
mov ecx, esi
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp near ptr loc_672515
loc_6722d2:
mov ebp, dword ptr [edi + 014h]
test ebp, ebp
lea edx, [ebp + 030h]
jne short loc_6722df
lea edx, [edi + 4]
loc_6722df:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6722ee
add eax, 030h
jmp short loc_6722f1
loc_6722ee:
lea eax, [ecx + 4]
loc_6722f1:
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
fabs
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
jne short loc_67231c
loc_672306:
push edi
mov ecx, esi
call near ptr dummy_66A230
loc_67230e:
and dword ptr [edi + 0478h], 0FFFFFFBFh
loc_672315:
xor eax, eax
jmp near ptr loc_672515
loc_67231c:
mov edx, dword ptr [ecx + 014h]
test edx, edx
je short loc_672328
add edx, 030h
jmp short loc_67232b
loc_672328:
lea edx, [ecx + 4]
loc_67232b:
test ebp, ebp
lea eax, [ebp + 030h]
jne short loc_672335
lea eax, [edi + 4]
loc_672335:
fld dword ptr [eax]
mov ecx, dword ptr [ecx + 047Ch]
fsub dword ptr [edx]
add ecx, 4
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 03Ch]
fstp st(0)
fstp st(0)
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ebp, eax
test ebp, ebp
je near ptr loc_672425
lea ecx, [esi + 04Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_672425
push ebp
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je near ptr loc_672425
mov ebp, dword ptr [esi + 0Ch]
mov eax, dword ptr [ebp + 014h]
mov ecx, dword ptr [edi + 014h]
add eax, 010h
push eax
add ecx, 010h
push ecx
call near ptr dotProduct
fcomp dword ptr ds:[unk_86cd98]
add esp, 8
fnstsw ax
test ah, 1
jne short loc_672425
push 042480000h
lea edx, [edi + 044h]
push edx
lea eax, [esp + 028h]
push eax
call near ptr CVector__Scale_0
push 042480000h
add ebp, 044h
lea ecx, [esp + 024h]
push ebp
push ecx
call near ptr CVector__Scale_0
add esp, 018h
lea ecx, [esp + 014h]
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 01Ch], 0
call near ptr CVector__MagnitudeSqr
fadd dword ptr ds:[unk_870144]
lea ecx, [esp + 020h]
fstp dword ptr [esp + 010h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_672425
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_870140]
fnstsw ax
test ah, 041h
je near ptr loc_672306
loc_672425:
test byte ptr ds:[unk_c18d28], bl
jne short loc_672451
fld dword ptr ds:[unk_86c8c0]
mov eax, dword ptr ds:[unk_c18d28]
fmul dword ptr ds:[unk_86c8c0]
or eax, ebx
mov dword ptr ds:[unk_c18d28], eax
fadd dword ptr ds:[fOne]
fstp dword ptr ds:[unk_c18d24]
loc_672451:
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_c18d24]
fnstsw ax
test ah, 041h
je near ptr loc_672306
lea ebp, [esi + 040h]
mov ecx, ebp
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_672512
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebp], edx
mov dword ptr [ebp + 4], 0C8h
mov byte ptr [ebp + 8], bl
test byte ptr [esi + 05Ch], 4
je short loc_6724ed
mov ecx, dword ptr [edi + 047Ch]
push 04B7h
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_6724ed
mov ebx, dword ptr [eax + 010h]
test ebx, ebx
je short loc_6724ed
lea ecx, [esp + 020h]
push ecx
mov ecx, eax
call near ptr sub_65ed40
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_6724c4
add eax, 030h
jmp short loc_6724c7
loc_6724c4:
lea eax, [ebx + 4]
loc_6724c7:
lea edx, [esp + 020h]
push edx
push eax
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Add
mov edx, dword ptr [eax]
lea ecx, [esi + 01Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
loc_6724ed:
push edi
mov ecx, esi
call near ptr sub_672180
test al, al
je near ptr loc_672306
mov ecx, dword ptr ds:[unk_86fc78]
push 0
push ecx
mov ecx, dword ptr [esi + 8]
lea edx, [esi + 028h]
push edx
call near ptr sub_645700
loc_672512:
mov eax, dword ptr [esi + 8]
loc_672515:
mov ecx, dword ptr [esp + 02Ch]
pop edi
pop ebp
pop ebx
pop esi
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
