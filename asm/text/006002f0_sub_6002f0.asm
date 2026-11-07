.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _Z22GetPedAttractorManagerv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern __chkstk:near
extern strcasecmp:near
extern sub_5ebb00:near
public sub_6002f0
public loc_600380
public loc_60039a
public loc_6003b0
public loc_6003cd
public loc_600408
public loc_600427
public loc_60048f
public loc_600491
public loc_60049e
public loc_6004c6
.text segment byte public use32 'CODE'
sub_6002f0:
mov eax, 0101Ch
call near ptr __chkstk
mov eax, dword ptr [esp + 0103Ch]
mov ecx, dword ptr [esp + 01040h]
push ebx
push 0
push 1
push 0
push 0
push 1
lea edx, [esp + 034h]
push edx
mov edx, dword ptr [esp + 0103Ch]
mov dword ptr [eax], 0
push 0400h
lea eax, [esp + 024h]
push eax
mov dword ptr [ecx], 0
mov ecx, dword ptr [esp + 01048h]
push 0
push ecx
xor bl, bl
push edx
mov byte ptr [esp + 033h], bl
mov dword ptr [esp + 038h], 04CBEBC20h
mov dword ptr [esp + 034h], 0FFFFFFFFh
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 8], 0
mov dword ptr [esp + 010h], 0
jle near ptr loc_6004c6
push ebp
push esi
push edi
lea edi, [esp + 02Ch]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_600380:
mov ecx, dword ptr [esp + 01038h]
cmp ecx, -1
mov eax, dword ptr [edi]
movsx eax, word ptr [eax + 022h]
je short loc_60039a
cmp ecx, eax
jne near ptr loc_60049e
loc_60039a:
mov ebx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov al, byte ptr [ebx + 0Dh]
xor ebp, ebp
test al, al
jbe near ptr loc_60049e
mov edi, edi
loc_6003b0:
push ebp
mov ecx, ebx
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov esi, eax
mov eax, dword ptr [esp + 01048h]
test eax, eax
je short loc_6003cd
cmp eax, esi
je near ptr loc_600491
loc_6003cd:
cmp byte ptr [esi + 0Ch], 3
jne near ptr loc_600491
movzx ecx, byte ptr [esi + 034h]
cmp ecx, dword ptr [esp + 0103Ch]
jne near ptr loc_600491
mov eax, dword ptr [esp + 01040h]
test eax, eax
je short loc_600408
lea edx, [esi + 038h]
push edx
push eax
call near ptr strcasecmp
add esp, 8
test eax, eax
jne near ptr loc_600491
loc_600408:
mov al, byte ptr [esp + 01044h]
test al, al
je short loc_600427
mov eax, dword ptr [edi]
push eax
push esi
call near ptr _Z22GetPedAttractorManagerv
mov ecx, eax
call near ptr sub_5ebb00
test al, al
je short loc_600491
loc_600427:
push esi
lea ecx, [esp + 024h]
push ecx
mov ecx, dword ptr [edi]
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov eax, dword ptr [esp + 01030h]
fld dword ptr [eax]
fsub dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 024h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 028h]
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
fcom dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_60048f
mov edx, dword ptr [esp + 0104Ch]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [edi]
mov ecx, dword ptr [esp + 01050h]
mov dword ptr [edx], esi
mov dword ptr [ecx], eax
mov byte ptr [esp + 013h], 1
jmp short loc_600491
loc_60048f:
fstp st(0)
loc_600491:
movzx edx, byte ptr [ebx + 0Dh]
inc ebp
cmp ebp, edx
jl near ptr loc_6003b0
loc_60049e:
mov eax, dword ptr [esp + 01Ch]
movsx ecx, word ptr [esp + 014h]
inc eax
add edi, 4
cmp eax, ecx
mov dword ptr [esp + 01Ch], eax
jl near ptr loc_600380
mov al, byte ptr [esp + 013h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 0101Ch
ret
loc_6004c6:
mov al, bl
pop ebx
add esp, 0101Ch
ret
.text ends
end
