.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RpSkinGeometryGetSkin:near
extern _Z14GetFirstAtomicP7RpClump:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern crashRelatedToPlayerSkin:near
extern ClumpOffset:byte
extern fZero:byte
extern sub_4ceb60:near
extern sub_4d13d0:near
extern sub_4d1490:near
extern sub_4d1570:near
extern sub_4d2e10:near
extern sub_4d2e40:near
extern sub_4d30a0:near
extern sub_4d32d0:near
extern sub_4d41c0:near
extern unk_b4ea0c:byte
public sub_4d34f0
public loc_4d3530
public loc_4d356b
public loc_4d3596
public loc_4d359e
public loc_4d35b0
public loc_4d35d7
public loc_4d35df
public loc_4d35f3
public loc_4d3601
public loc_4d3608
public loc_4d360e
public loc_4d366e
public loc_4d3684
public loc_4d369e
public loc_4d36df
public loc_4d36fa
public loc_4d3713
public loc_4d3715
public loc_4d3720
public loc_4d373d
public loc_4d374e
public loc_4d375c
public loc_4d376d
.text segment byte public use32 'CODE'
sub_4d34f0:
sub esp, 03Ch
mov eax, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [esp + 040h]
push ebx
push ebp
mov ebp, dword ptr [eax + ecx*1]
push edi
mov edi, dword ptr [ebp]
xor ebx, ebx
cmp edi, ebx
mov dword ptr [esp + 0Ch], 0
mov dword ptr [esp + 010h], 0
mov dword ptr ds:[unk_b4ea0c], ebp
je near ptr loc_4d376d
mov dword ptr [esp + 014h], ebx
push esi
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4d3530:
mov edx, dword ptr [esp + 054h]
lea esi, [edi - 4]
mov edi, dword ptr [edi]
push edx
mov ecx, esi
call near ptr sub_4d1490
test al, al
je short loc_4d359e
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 4]
test ecx, ecx
je short loc_4d359e
push eax
call near ptr sub_4d41c0
add esp, 4
cmp ebx, 0Bh
jge short loc_4d356b
push 0
mov ecx, esi
call near ptr sub_4ceb60
mov dword ptr [esp + ebx*4 + 01Ch], eax
inc ebx
loc_4d356b:
mov al, byte ptr [esi + 02Eh]
shr al, 5
test al, 1
je short loc_4d3596
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 010h]
fdiv dword ptr [esi + 024h]
fmul dword ptr [esi + 018h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fadd dword ptr [esi + 018h]
fstp dword ptr [esp + 014h]
jmp short loc_4d359e
loc_4d3596:
mov dword ptr [esp + 018h], 1
loc_4d359e:
test edi, edi
jne short loc_4d3530
mov ecx, dword ptr [ebp]
test ecx, ecx
je short loc_4d360e
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4d35b0:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
mov al, byte ptr [ecx + 02Ah]
test ah, 044h
jp short loc_4d35df
test al, 1
je short loc_4d3608
mov dl, al
shr dl, 5
test dl, 1
jne short loc_4d35d7
fld dword ptr [ecx + 020h]
jmp short loc_4d3601
loc_4d35d7:
mov eax, dword ptr [ecx + 010h]
fld dword ptr [eax + 010h]
jmp short loc_4d3601
loc_4d35df:
test al, 1
je short loc_4d3608
mov dl, byte ptr [ecx + 02Ah]
shr dl, 5
test dl, 1
jne short loc_4d35f3
fld dword ptr [ecx + 020h]
jmp short loc_4d3601
loc_4d35f3:
mov eax, dword ptr [ecx + 010h]
fld dword ptr [eax + 010h]
fdiv dword ptr [esp + 010h]
fmul dword ptr [esp + 014h]
loc_4d3601:
fmul dword ptr [esp + 054h]
fstp dword ptr [ecx + 024h]
loc_4d3608:
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d35b0
loc_4d360e:
mov dword ptr [esp + ebx*4 + 01Ch], 0
mov eax, dword ptr [ebp + 010h]
or byte ptr [eax], 080h
mov edx, dword ptr [ebp + 010h]
mov cl, byte ptr [edx]
mov esi, dword ptr [ebp + 8]
xor eax, eax
mov al, cl
shr eax, 5
and al, 1
test cl, 040h
je short loc_4d3684
mov ecx, dword ptr [esp + 050h]
push ecx
call near ptr _Z14GetFirstAtomicP7RpClump
add esp, 4
test eax, eax
je short loc_4d366e
mov edx, dword ptr [eax + 018h]
push edx
call near ptr RpSkinGeometryGetSkin
add esp, 4
test eax, eax
setne al
test al, al
je short loc_4d366e
lea eax, [esp + 018h]
push eax
push offset sub_4d2e40
mov ecx, ebp
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
jmp near ptr loc_4d3715
loc_4d366e:
lea ecx, [esp + 018h]
push ecx
push offset sub_4d32d0
mov ecx, ebp
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
jmp near ptr loc_4d3715
loc_4d3684:
mov cl, byte ptr [esp + 058h]
test cl, cl
je short loc_4d36fa
test al, al
je short loc_4d369e
push esi
push edx
lea eax, [esp + 020h]
call near ptr sub_4d1570
add esp, 8
loc_4d369e:
mov edx, dword ptr [esp + 050h]
push edx
call near ptr _Z14GetFirstAtomicP7RpClump
add esp, 4
test eax, eax
je short loc_4d36df
mov eax, dword ptr [eax + 018h]
push eax
call near ptr RpSkinGeometryGetSkin
add esp, 4
test eax, eax
setne al
test al, al
je short loc_4d36df
lea ecx, [esp + 018h]
push ecx
push offset crashRelatedToPlayerSkin
mov ecx, ebp
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr [ebp + 010h]
mov cl, byte ptr [eax]
and cl, 0DFh
jmp short loc_4d3713
loc_4d36df:
lea edx, [esp + 018h]
push edx
push offset sub_4d30a0
mov ecx, ebp
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr [ebp + 010h]
mov cl, byte ptr [eax]
and cl, 0DFh
jmp short loc_4d3713
loc_4d36fa:
lea eax, [esp + 018h]
push eax
push offset sub_4d2e10
mov ecx, ebp
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr [ebp + 010h]
mov cl, byte ptr [eax]
or cl, 020h
loc_4d3713:
mov byte ptr [eax], cl
loc_4d3715:
mov esi, dword ptr [ebp]
test esi, esi
je short loc_4d375c
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_4d3720:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_4d373d
mov ecx, dword ptr [esp + 054h]
push 03F800000h
push ecx
jmp short loc_4d374e
loc_4d373d:
fld dword ptr [esp + 014h]
mov edx, dword ptr [esp + 054h]
fdiv dword ptr [esp + 010h]
push ecx
fstp dword ptr [esp]
push edx
loc_4d374e:
lea ecx, [esi - 4]
call near ptr sub_4d13d0
mov esi, dword ptr [esi]
test esi, esi
jne short loc_4d3720
loc_4d375c:
mov eax, dword ptr [esp + 050h]
mov ecx, dword ptr [eax + 4]
push ecx
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
add esp, 4
pop esi
loc_4d376d:
pop edi
pop ebp
pop ebx
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
