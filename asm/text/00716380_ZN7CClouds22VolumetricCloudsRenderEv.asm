.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Scale_0:near
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _RwIm3DRenderPrimitive:near
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z17FindPlayerVehicleib:near
extern _Z9RwIm3DEndv:near
extern _ZN12CPostEffects28ImmediateModeRenderStatesSetEv:near
extern _ZN12CPostEffects30ImmediateModeRenderStatesStoreEv:near
extern _ZN12CPostEffects32ImmediateModeRenderStatesReStoreEv:near
extern _ZN4Fx_c12GetFxQualityEv:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CClouds5ms_vcE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather7WindDirE:byte
extern __ftol2:near
extern _vectorOpPlus:near
extern fZero:byte
extern g_fx:byte
extern randomf:near
extern sniperZoomValue:byte
extern sub_509760:near
extern sub_7135f0:near
extern sub_713630:near
extern sub_715f40:near
extern unk_858628:byte
extern unk_858a48:byte
extern unk_858b90:byte
extern unk_85a994:byte
extern unk_863994:byte
extern unk_8d5388:byte
extern unk_8d538c:byte
extern unk_8d5390:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f9ac:byte
extern unk_b7c4c4:byte
extern unk_b7c4c6:byte
extern unk_b7c4c8:byte
extern unk_b7c4ca:byte
extern unk_b7c4cc:byte
extern unk_b7c4ce:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
extern unk_c6aa58:byte
extern unk_c6aa5c:byte
extern unk_c6aab0:byte
extern unk_c6ab64:byte
extern unk_c6ac20:byte
extern unk_c6bcf8:byte
extern unk_c6bfcc:byte
extern unk_c6bff0:byte
extern unk_c6c038:byte
extern unk_c6c080:byte
extern unk_c6e958:byte
extern unk_c6e95c:byte
extern unk_c6e960:byte
extern unk_c6e964:byte
extern unk_c6e968:byte
extern unk_c6e96c:byte
extern unk_c6e970:byte
extern unk_c6e974:byte
extern windVelocY:byte
public _ZN7CClouds22VolumetricCloudsRenderEv
public loc_7163ca
public loc_7163d8
public loc_716407
public loc_716420
public loc_716425
public loc_71644b
public loc_716496
public loc_71649a
public loc_7164b3
public loc_7164bd
public loc_716527
public loc_716541
public loc_716559
public loc_7165e5
public loc_7165f4
public loc_716641
public loc_716693
public loc_7166eb
public loc_716710
public loc_71679b
public loc_7167c3
public loc_7167ca
public loc_7167ea
public loc_716866
public loc_716870
public loc_716878
public loc_7168f0
public loc_71693b
public loc_716944
public loc_7169f0
public loc_716a61
public loc_716aa7
public loc_716aa9
public loc_716abc
public loc_716afa
.text segment byte public use32 'CODE'
_ZN7CClouds22VolumetricCloudsRenderEv:
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
sub esp, 07Ch
test eax, eax
jne near ptr loc_716496
push -1
call near ptr _Z13FindPlayerPedi
mov cl, byte ptr [eax + 02Fh]
add esp, 4
test cl, cl
jne near ptr loc_716496
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12GetFxQualityEv
cmp eax, 1
mov dword ptr ds:[unk_8d5388], 03F800000h
jne short loc_7163ca
mov dword ptr ds:[unk_8d5388], 03F28F5C3h
jmp short loc_7163d8
loc_7163ca:
test eax, eax
jne short loc_7163d8
mov dword ptr ds:[unk_8d5388], 03F000000h
loc_7163d8:
fld dword ptr ds:[unk_8d5388]
fmul dword ptr ds:[unk_85a994]
call near ptr __ftol2
test eax, eax
mov dword ptr ds:[unk_c6aa5c], eax
jle near ptr loc_716496
cmp eax, 0B4h
jle short loc_716407
mov dword ptr ds:[unk_c6aa5c], 0B4h
loc_716407:
call near ptr sub_713630
fstp dword ptr ds:[unk_c6aa58]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_716420
add eax, 030h
jmp short loc_716425
loc_716420:
mov eax, offset unk_b6f02c
loc_716425:
push ebp
mov ebp, dword ptr [eax + 4]
push esi
mov esi, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], eax
test byte ptr ds:[unk_c6e974], 1
mov dword ptr [esp + 048h], esi
mov dword ptr [esp + 04Ch], ebp
jne short loc_71644b
or dword ptr ds:[unk_c6e974], 1
loc_71644b:
mov al, byte ptr ds:[unk_8d538c]
test al, al
je short loc_7164b3
fld dword ptr [esp + 050h]
fcomp dword ptr ds:[unk_863994]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_71649a
fadd dword ptr ds:[unk_c6e970]
fst dword ptr ds:[unk_c6e970]
fcomp dword ptr ds:[sniperZoomValue]
fnstsw ax
test ah, 1
jne short loc_7164bd
pop esi
mov dword ptr ds:[unk_c6e970], 0437F0000h
pop ebp
loc_716496:
add esp, 07Ch
ret
loc_71649a:
fsubr dword ptr ds:[unk_c6e970]
fst dword ptr ds:[unk_c6e970]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_7164bd
loc_7164b3:
mov dword ptr ds:[unk_c6e970], 0
loc_7164bd:
push ebx
push edi
call near ptr _ZN12CPostEffects30ImmediateModeRenderStatesStoreEv
call near ptr _ZN12CPostEffects28ImmediateModeRenderStatesSetEv
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_ZN7CClouds5ms_vcE]
mov eax, dword ptr [edx]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 1
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
mov ebx, 2
push ebx
push 9
call dword ptr [edx + 020h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edi, eax
lea eax, [esp + 094h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov al, byte ptr ds:[unk_c6e974]
add esp, 028h
db 084h,0C3h ; test bl, al
jne short loc_716527
or dword ptr ds:[unk_c6e974], ebx
loc_716527:
lea ecx, [esp + 050h]
push offset unk_c6e964
push ecx
xor bl, bl
call near ptr sub_509760
add esp, 8
test al, al
je short loc_716541
mov bl, 1
loc_716541:
lea edx, [esp + 074h]
push offset unk_c6e958
push edx
call near ptr sub_509760
add esp, 8
test al, al
je short loc_716559
mov bl, 1
loc_716559:
test bl, bl
mov eax, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 078h]
mov dword ptr ds:[unk_c6e96c], eax
mov eax, dword ptr [esp + 07Ch]
mov dword ptr ds:[unk_c6e964], esi
mov dword ptr ds:[unk_c6e968], ebp
mov dword ptr ds:[unk_c6e958], ecx
mov dword ptr ds:[unk_c6e95c], edx
mov dword ptr ds:[unk_c6e960], eax
je near ptr loc_716693
test edi, edi
fld dword ptr ds:[unk_c6aa58]
fadd dword ptr ds:[unk_858a48]
push ecx
fstp dword ptr [esp]
je short loc_7165f4
mov esi, dword ptr [edi + 014h]
lea ecx, [esi + 010h]
push ecx
lea edx, [esp + 088h]
push edx
call near ptr CVector__Scale_0
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
test esi, esi
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 04Ch], eax
je short loc_7165e5
add esi, 030h
push esi
lea ecx, [esp + 048h]
call near ptr _vectorOpPlus
jmp short loc_716641
loc_7165e5:
lea esi, [edi + 4]
push esi
lea ecx, [esp + 048h]
call near ptr _vectorOpPlus
jmp short loc_716641
loc_7165f4:
lea ecx, [esp + 084h]
push offset unk_b6f9ac
push ecx
call near ptr CVector__Scale_0
fld dword ptr [esp + 05Ch]
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 050h], edx
fadd dword ptr [esp + 050h]
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
fstp dword ptr [esp + 050h]
mov dword ptr [esp + 058h], edx
fld dword ptr [esp + 060h]
add esp, 0Ch
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
loc_716641:
push 043480000h
push 0C3480000h
call near ptr randomf
fadd dword ptr [esp + 04Ch]
push 043480000h
push 0C3480000h
fstp dword ptr [esp + 054h]
call near ptr randomf
fadd dword ptr [esp + 058h]
push 042480000h
push 0C2480000h
fstp dword ptr [esp + 060h]
call near ptr randomf
fadd dword ptr [esp + 064h]
lea eax, [esp + 05Ch]
push eax
fstp dword ptr [esp + 068h]
call near ptr sub_715f40
add esp, 01Ch
loc_716693:
movzx edx, word ptr ds:[unk_b7c4cc]
movzx ecx, word ptr ds:[unk_b7c4ce]
movzx eax, word ptr ds:[unk_b7c4ca]
add ecx, edx
movzx edx, word ptr ds:[unk_b7c4c8]
add ecx, eax
movzx eax, word ptr ds:[unk_b7c4c6]
add ecx, edx
movzx edx, word ptr ds:[unk_b7c4c4]
add ecx, eax
add ecx, edx
mov eax, 02AAAAAABh
imul ecx
mov eax, edx
shr eax, 01Fh
lea edx, [edx + eax*1 + 040h]
cmp edx, 0FFh
mov dword ptr [esp + 01Ch], edx
jle short loc_7166eb
mov dword ptr [esp + 01Ch], 0FFh
loc_7166eb:
mov eax, dword ptr ds:[unk_c6aa5c]
xor esi, esi
xor ebp, ebp
test eax, eax
mov dword ptr [esp + 02Ch], esi
jle near ptr loc_716afa
mov ebx, offset unk_c6ac20
jmp short loc_716710
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_716710:
mov al, byte ptr [esi + unk_c6aab0]
test al, al
je near ptr loc_716abc
fld dword ptr [ebx - 8]
fsub dword ptr [esp + 050h]
fld dword ptr [ebx - 4]
fsub dword ptr [esp + 054h]
fld dword ptr [ebx]
fsub dword ptr [esp + 058h]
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
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_8d5390]
fmul dword ptr ds:[_ZN8CWeather7WindDirE]
fadd dword ptr [ebx - 8]
fstp dword ptr [ebx - 8]
fld dword ptr ds:[windVelocY]
fmul dword ptr ds:[unk_8d5390]
fadd dword ptr [ebx - 4]
fstp dword ptr [ebx - 4]
mov al, byte ptr [esi + unk_c6ab64]
test al, al
jne short loc_71679b
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_c6aa58]
fnstsw ax
test ah, 041h
jne short loc_71679b
push esi
call near ptr sub_7135f0
add esp, 4
jmp near ptr loc_716abc
loc_71679b:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_c6aa58]
fnstsw ax
test ah, 5
jnp short loc_7167c3
fld dword ptr ds:[unk_c6aa58]
fadd dword ptr ds:[unk_858a48]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_7167ca
loc_7167c3:
mov byte ptr [esi + unk_c6ab64], 0
loc_7167ca:
fld dword ptr ds:[unk_c6e970]
call near ptr __ftol2
mov ecx, dword ptr [esi*4 + unk_c6bcf8]
sub ecx, eax
mov dword ptr [esp + 014h], ecx
jns short loc_7167ea
xor ecx, ecx
mov dword ptr [esp + 014h], ecx
loc_7167ea:
fld dword ptr ds:[unk_c6aa58]
fsub dword ptr ds:[unk_858628]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_716878
test ecx, ecx
mov edi, ecx
je near ptr loc_716abc
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_c6aa58]
fnstsw ax
test ah, 041h
je near ptr loc_716abc
fld dword ptr ds:[unk_c6aa58]
fsub dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 018h]
fsubr st(0), st(1)
fild dword ptr [esp + 014h]
fmulp st(1), st(0)
fdiv st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
call near ptr __ftol2
test eax, eax
mov dword ptr [esp + 014h], eax
jge short loc_716866
xor eax, eax
mov dword ptr [esp + 014h], eax
loc_716866:
cmp eax, edi
jle short loc_716870
mov eax, edi
mov dword ptr [esp + 014h], eax
loc_716870:
test eax, eax
je near ptr loc_716abc
loc_716878:
mov ecx, dword ptr [ebx + 0868h]
mov edx, dword ptr [ebx + 086Ch]
mov eax, dword ptr [ebx + 0870h]
mov dword ptr [esp + 038h], ecx
mov ecx, dword ptr [ebx - 8]
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 020h]
mov dword ptr [esp + 03Ch], edx
fsub dword ptr [esp + 050h]
mov edx, dword ptr [ebx - 4]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 040h], eax
mov eax, dword ptr [ebx]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 028h], eax
fsub dword ptr [esp + 054h]
mov dword ptr [esp + 018h], 0
lea edi, [esp + 080h]
mov esi, offset unk_c6bfcc
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 034h]
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_7168f0:
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 05Ch], ecx
fld dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
mov dword ptr [esp + 064h], eax
mov dword ptr [esp + 060h], edx
fnstsw ax
test ah, 044h
jp short loc_71693b
fld dword ptr [esp + 060h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_71693b
fld dword ptr [esp + 064h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_716944
loc_71693b:
lea ecx, [esp + 05Ch]
call near ptr _ZN7CVector9NormaliseEv
loc_716944:
mov ecx, esi
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 070h], ecx
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 064h]
mov dword ptr [esp + 06Ch], eax
fld dword ptr [esp + 06Ch]
mov dword ptr [esp + 068h], edx
fmul dword ptr [esp + 060h]
faddp st(1), st(0)
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 05Ch]
faddp st(1), st(0)
fabs
fmul dword ptr [esp + 014h]
call near ptr __ftol2
mov dword ptr [edi], eax
add esi, 0Ch
add edi, 4
cmp esi, offset unk_c6bff0
jl near ptr loc_7168f0
mov al, byte ptr [esp + 01Ch]
mov dl, byte ptr [esp + 080h]
mov cl, byte ptr [esp + 084h]
mov byte ptr [esp + 047h], dl
mov dl, byte ptr [esp + 088h]
mov byte ptr [esp + 044h], al
mov byte ptr [esp + 045h], al
mov byte ptr [esp + 046h], al
mov byte ptr [esp + 048h], al
mov byte ptr [esp + 049h], al
mov byte ptr [esp + 04Ah], al
mov byte ptr [esp + 04Bh], cl
mov byte ptr [esp + 04Ch], al
mov byte ptr [esp + 04Dh], al
mov byte ptr [esp + 04Eh], al
mov byte ptr [esp + 04Fh], dl
lea edi, [esp + 044h]
mov esi, offset unk_c6c038
jmp short loc_7169f0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_7169f0:
fld dword ptr [esp + 038h]
movzx edx, byte ptr [edi + 1]
fmul dword ptr [esi - 048h]
xor ecx, ecx
mov ch, byte ptr [edi + 3]
lea eax, [ebp + ebp*8]
fadd dword ptr [esp + 020h]
shl eax, 2
fstp dword ptr [eax + TempVertexBuffer]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esi]
mov cl, byte ptr [edi]
fadd dword ptr [esp + 024h]
fstp dword ptr [eax + unk_c4d95c]
fld dword ptr [esp + 040h]
fmul dword ptr [esi + 048h]
shl ecx, 8
or ecx, edx
movzx edx, byte ptr [edi + 2]
fadd dword ptr [esp + 028h]
shl ecx, 8
or ecx, edx
mov dword ptr [eax + unk_c4d970], ecx
fstp dword ptr [eax + unk_c4d960]
mov ecx, dword ptr [esp + 018h]
inc ecx
cmp ecx, 6
mov dword ptr [esp + 018h], ecx
jne short loc_716a61
add edi, 4
mov dword ptr [esp + 018h], 0
loc_716a61:
fld dword ptr [esi + 090h]
inc ebp
cmp ebp, 07F2h
fstp dword ptr [eax + unk_c4d974]
fld dword ptr [esi + 0D8h]
fstp dword ptr [eax + unk_c4d978]
jne short loc_716aa9
push 9
push 0
push ebp
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_716aa7
push 3
call near ptr _RwIm3DRenderPrimitive
add esp, 4
call near ptr _Z9RwIm3DEndv
loc_716aa7:
xor ebp, ebp
loc_716aa9:
add esi, 4
cmp esi, offset unk_c6c080
jl near ptr loc_7169f0
mov esi, dword ptr [esp + 02Ch]
loc_716abc:
mov eax, dword ptr ds:[unk_c6aa5c]
inc esi
add ebx, 0Ch
cmp esi, eax
mov dword ptr [esp + 02Ch], esi
jl near ptr loc_716710
test ebp, ebp
jle short loc_716afa
push 9
push 0
push ebp
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_716afa
push 3
call near ptr _RwIm3DRenderPrimitive
add esp, 4
call near ptr _Z9RwIm3DEndv
loc_716afa:
pop edi
pop ebx
pop esi
pop ebp
add esp, 07Ch
jmp near ptr _ZN12CPostEffects32ImmediateModeRenderStatesReStoreEv
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
