.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEntity__updateRwMatrix:near
extern CPlaceable__GetMatrix:near
extern CVector__Scale:near
extern Camera:byte
extern TheCamera:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN10CCullZones21Cam1stPersonForPlayerEv:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN4CPed19SetPedPositionInCarEv:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern _vectorOpPlus:near
extern sub_509ca0:near
extern sub_509ce0:near
extern sub_50cde0:near
extern sub_520190:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858f08:byte
extern unk_858f14:byte
extern unk_858f9c:byte
extern unk_858fe4:byte
extern unk_863230:byte
extern unk_8cc494:byte
extern unk_8cc498:byte
extern unk_8cc49c:byte
extern unk_8cce50:byte
extern unk_b6fc70:byte
public sub_520e40
public loc_520e5f
public loc_520e75
public loc_520e7a
public loc_520e98
public loc_520e9a
public loc_520eb8
public loc_520ebc
public loc_520ede
public loc_520eea
public loc_520eed
public loc_520f13
public loc_520f50
public loc_520f70
public loc_52104a
public loc_52104d
public loc_521083
public loc_521092
public loc_5210a9
public loc_5210b5
public loc_5210db
public loc_521101
public loc_521103
public loc_521122
public loc_521137
public loc_52113d
public loc_521152
public loc_52116a
public loc_52116d
public loc_5211dc
public loc_5211f1
public loc_5211ff
public loc_521203
public loc_5212a0
public loc_5212b2
public loc_52132b
public loc_52133d
public loc_521366
public loc_5213b7
public loc_5213d7
public loc_52141c
public loc_521469
public loc_521487
public loc_5214ef
.text segment byte public use32 'CODE'
sub_520e40:
sub esp, 034h
push ebx
push ebp
push esi
mov esi, ecx
mov cx, word ptr [esi + 0Ch]
cmp cx, 012h
push edi
je short loc_520e5f
cmp cx, 016h
je short loc_520e5f
cmp cx, 3
jne short loc_520e75
loc_520e5f:
mov eax, dword ptr [esi + 021Ch]
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
mov byte ptr [esp + 013h], 1
je short loc_520e7a
loc_520e75:
mov byte ptr [esp + 013h], 0
loc_520e7a:
mov edi, dword ptr [esi + 021Ch]
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 3
sete dl
cmp cx, 010h
jne short loc_520e98
cmp al, 2
jne short loc_520e98
mov al, 1
jmp short loc_520e9a
loc_520e98:
xor al, al
loc_520e9a:
mov bl, byte ptr [esp + 048h]
test bl, bl
mov dword ptr [esp + 01Ch], 03F800000h
jne short loc_520eb8
mov byte ptr [esi + 8], 1
mov dword ptr [esp + 01Ch], 0BF800000h
jmp short loc_520ebc
loc_520eb8:
mov byte ptr [esi + 9], 1
loc_520ebc:
mov bl, byte ptr [esp + 013h]
test bl, bl
jne short loc_520ede
test al, al
jne near ptr loc_5211f1
test dl, dl
jne near ptr loc_5214ef
pop edi
pop esi
pop ebp
pop ebx
add esp, 034h
ret 4
loc_520ede:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_520eea
add eax, 030h
jmp short loc_520eed
loc_520eea:
lea eax, [edi + 4]
loc_520eed:
cmp cx, 012h
mov ebx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
jne short loc_520f13
mov ecx, dword ptr [esi + 0D0h]
mov dword ptr [esp + 014h], ecx
jmp short loc_520f50
loc_520f13:
cmp cx, 016h
mov dword ptr [esp + 014h], 041100000h
jne short loc_520f50
lea edx, [esp + 018h]
push edx
mov ecx, esi
mov dword ptr [esp + 01Ch], 0
call near ptr sub_509ca0
test al, al
je short loc_520f50
call near ptr _ZN10CCullZones21Cam1stPersonForPlayerEv
test al, al
jne short loc_520f50
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esi + 01A4h]
loc_520f50:
mov edi, dword ptr [esi + 021Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_520f70
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_520f70:
mov eax, dword ptr [edi + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 02Ch]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858fe4]
lea ebp, [esi + 019Ch]
mov ecx, dword ptr [esi + 021Ch]
add esp, 8
faddp st(1), st(0)
fld st(0)
fcos
fmul dword ptr [esp + 014h]
fadd dword ptr [esp + 020h]
fstp dword ptr [ebp]
fsin
fmul dword ptr [esp + 014h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esi + 01A0h]
call near ptr _ZN7CEntity11GetColModelEv
mov edx, dword ptr [esi + 01A4h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 038h], ebx
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [esi + 021Ch]
mov dword ptr [esp + 040h], ecx
xor ebx, ebx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], eax
mov dword ptr ds:[unk_b6fc70], ebx
mov ecx, dword ptr [esi + 021Ch]
push ecx
mov ecx, offset TheCamera
mov dword ptr [esp + 020h], edx
call near ptr sub_50cde0
lea edx, [esp + 038h]
push edx
push ebp
call near ptr sub_520190
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
mov edi, dword ptr [esi + 021Ch]
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_52104a
add eax, 030h
jmp short loc_52104d
loc_52104a:
lea eax, [edi + 4]
loc_52104d:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
mov al, byte ptr [esp + 048h]
test al, al
mov eax, dword ptr [edi + 014h]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jne short loc_521092
cmp eax, ebx
jne short loc_521083
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_521083:
mov edx, dword ptr [esp + 014h]
fld dword ptr [edx + 0Ch]
mov eax, dword ptr [edi + 014h]
fmul dword ptr [eax + 8]
jmp short loc_5210b5
loc_521092:
cmp eax, ebx
jne short loc_5210a9
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5210a9:
mov edx, dword ptr [edi + 014h]
fld dword ptr [edx + 8]
mov eax, dword ptr [esp + 014h]
fmul dword ptr [eax]
loc_5210b5:
mov edi, dword ptr [esi + 021Ch]
fadd dword ptr [esp + 028h]
cmp dword ptr [edi + 014h], ebx
fstp dword ptr [esp + 028h]
jne short loc_5210db
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5210db:
mov edx, dword ptr [esp + 014h]
fld dword ptr [edx + 014h]
mov eax, dword ptr [edi + 014h]
fmul dword ptr [eax + 028h]
fadd dword ptr [esp + 028h]
fcom dword ptr [esi + 0150h]
fnstsw ax
test ah, 5
jp short loc_521101
fld dword ptr [esi + 0150h]
jmp short loc_521103
loc_521101:
fld st(0)
loc_521103:
fld dword ptr ds:[unk_858b1c]
fadd st(0), st(1)
fld dword ptr [esp + 01Ch]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_521122
fstp st(0)
fld dword ptr [esp + 01Ch]
jmp short loc_52113d
loc_521122:
fcom dword ptr [esi + 0150h]
fnstsw ax
test ah, 5
jp short loc_521137
fstp st(0)
fld dword ptr [esi + 0150h]
loc_521137:
fadd dword ptr ds:[unk_858b1c]
loc_52113d:
fcom dword ptr [esi + 01A4h]
fnstsw ax
test ah, 041h
je short loc_521152
fstp st(0)
fld dword ptr [esi + 01A4h]
loc_521152:
mov eax, dword ptr [esi + 021Ch]
fstp dword ptr [esi + 01A4h]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_52116a
lea eax, [ecx + 030h]
jmp short loc_52116d
loc_52116a:
add eax, 4
loc_52116d:
cmp word ptr [esi + 0Ch], 016h
fld dword ptr [eax]
fsub dword ptr [ebp]
lea ecx, [esi + 0190h]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 024h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 024h]
fsub dword ptr [ebp + 8]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
fld dword ptr [esi + 0198h]
fadd dword ptr ds:[unk_858f14]
fst dword ptr [esi + 0198h]
jne short loc_5211dc
fadd dword ptr ds:[unk_858f08]
mov ecx, esi
fstp dword ptr [esi + 0198h]
call near ptr sub_509ce0
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 034h
ret 4
loc_5211dc:
mov ecx, esi
fstp st(0)
call near ptr sub_509ce0
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 034h
ret 4
loc_5211f1:
mov al, byte ptr [esp + 048h]
test al, al
jne short loc_5211ff
mov byte ptr [esi + 8], 1
jmp short loc_521203
loc_5211ff:
mov byte ptr [esi + 9], 1
loc_521203:
mov eax, dword ptr ds:[unk_8cce50]
mov ecx, dword ptr ds:[Camera]
push eax
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
mov eax, dword ptr [esi + 021Ch]
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne near ptr loc_52133d
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
je near ptr loc_52132b
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
mov edi, ecx
call near ptr _ZN4CPed19SetPedPositionInCarEv
mov ecx, edi
call near ptr CEntity__updateRwMatrix
mov ecx, edi
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, edi
call near ptr _ZN7CEntity13UpdateRpHAnimEv
push 1
push 4
lea edx, [esp + 028h]
push edx
mov ecx, edi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov al, byte ptr [esp + 048h]
test al, al
mov ecx, dword ptr [esi + 021Ch]
je short loc_5212a0
call near ptr CPlaceable__GetMatrix
push eax
mov eax, dword ptr ds:[unk_8cc498]
push eax
lea ecx, [esp + 040h]
push ecx
jmp short loc_5212b2
loc_5212a0:
call near ptr CPlaceable__GetMatrix
mov edx, dword ptr ds:[unk_8cc49c]
push eax
push edx
lea eax, [esp + 040h]
push eax
loc_5212b2:
call near ptr CVector__Scale
add esp, 0Ch
lea ecx, [esp + 020h]
push eax
call near ptr _vectorOpPlus
mov ecx, dword ptr [esi + 021Ch]
call near ptr CPlaceable__GetMatrix
fld dword ptr ds:[unk_8cc494]
fmul dword ptr [eax + 020h]
add eax, 020h
fld dword ptr ds:[unk_8cc494]
lea ecx, [esi + 019Ch]
fmul dword ptr [eax + 4]
fld dword ptr ds:[unk_8cc494]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
jmp short loc_52133d
loc_52132b:
fld dword ptr [esi + 01A4h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esi + 01A4h]
loc_52133d:
mov edi, dword ptr [esi + 021Ch]
cmp dword ptr [edi + 0590h], 9
je short loc_5213b7
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_521366
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_521366:
mov eax, dword ptr [edi + 014h]
fld dword ptr [eax]
fmul dword ptr ds:[unk_858f9c]
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_858f9c]
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858f9c]
fstp dword ptr [esp + 040h]
fld dword ptr [esi + 019Ch]
fsub st(0), st(2)
fstp dword ptr [esi + 019Ch]
fld dword ptr [esi + 01A0h]
fsub st(0), st(1)
fstp dword ptr [esi + 01A0h]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 01A4h]
fsub dword ptr [esp + 040h]
fstp dword ptr [esi + 01A4h]
loc_5213b7:
mov edi, dword ptr [esi + 021Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_5213d7
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5213d7:
mov edx, dword ptr [edi + 014h]
add edx, 020h
mov ecx, dword ptr [edx]
lea ebx, [esi + 01B4h]
mov eax, ebx
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov ecx, ebx
mov dword ptr [eax + 8], edx
call near ptr _ZN7CVector9NormaliseEv
mov ebp, dword ptr [esi + 021Ch]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_52141c
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp + 014h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_52141c:
mov ecx, dword ptr [ebp + 014h]
add ecx, 010h
mov eax, dword ptr [ecx]
lea edi, [esi + 0190h]
mov edx, edi
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov dword ptr [edx + 4], eax
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 8], ecx
mov ecx, edi
call near ptr _ZN7CVector9NormaliseEv
mov al, byte ptr [esp + 048h]
test al, al
je short loc_521469
push ebx
lea edx, [esp + 03Ch]
push edi
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
jmp short loc_521487
loc_521469:
push edi
lea ecx, [esp + 03Ch]
push ebx
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
loc_521487:
add esp, 0Ch
mov ecx, edi
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 021Ch]
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 2
jne short loc_5214ef
fld dword ptr [edi]
fmul dword ptr ds:[unk_863230]
fld dword ptr [edi + 4]
fmul dword ptr ds:[unk_863230]
fld dword ptr [edi + 8]
fmul dword ptr ds:[unk_863230]
fstp dword ptr [esp + 040h]
fld dword ptr [esi + 019Ch]
fsub st(0), st(2)
fstp dword ptr [esi + 019Ch]
fld dword ptr [esi + 01A0h]
fsub st(0), st(1)
fstp dword ptr [esi + 01A0h]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 01A4h]
fsub dword ptr [esp + 040h]
fstp dword ptr [esi + 01A4h]
loc_5214ef:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 034h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
