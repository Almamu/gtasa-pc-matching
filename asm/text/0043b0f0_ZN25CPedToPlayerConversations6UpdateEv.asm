.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPed__GetWantedLevel:near
extern _ZN4CPed16DisablePedSpeechEs:near
extern CPlaceable__getTopVector:near
extern CVector__Magnitude:near
extern CVector__Sub:near
extern _CPool_CPed__atIndex:near
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN15CPedClothesDesc16HasVisibleTattooEv:near
extern _ZN15CPedClothesDesc20HasVisibleNewHairCutEi:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPad22ConversationNoJustDownEv:near
extern _ZN4CPad23ConversationYesJustDownEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed15EnablePedSpeechEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CStats12GetStatValueEt:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity13GetIsOnScreenEv:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN8CWeather4WindE:byte
extern __ftol2:near
extern _eh_handler_43b0f0:near
extern _ZN8CPedType12IsFemaleTypeEi:near
extern _rand:near
extern aPed2pl_conve_0:byte
extern dotProduct:near
extern dummy_5EFF50:near
extern fAircraftMaxHeight:byte
extern fZero:byte
extern g_blendDist_:byte
extern g_ikChainMan:byte
extern random:near
extern sub_43aac0:near
extern sub_43ab10:near
extern sub_43aba0:near
extern sub_4e38c0:near
extern sub_4e3960:near
extern taskName:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858c80:byte
extern unk_858f48:byte
extern unk_858fb4:byte
extern unk_8594d8:byte
extern unk_9691b1:byte
extern unk_9691b4:byte
extern unk_9691b8:byte
extern unk_9691bc:byte
extern unk_9691c0:byte
extern unk_969a20:byte
extern unk_969a3c:byte
extern unk_969a40:byte
public _ZN25CPedToPlayerConversations6UpdateEv
public loc_43b144
public loc_43b15e
public loc_43b1d4
public loc_43b1ee
public loc_43b24c
public loc_43b258
public loc_43b25b
public loc_43b2a4
public loc_43b2b0
public loc_43b2b3
public loc_43b2f9
public loc_43b341
public loc_43b346
public loc_43b34a
public loc_43b380
public loc_43b39b
public loc_43b3a7
public loc_43b3aa
public loc_43b406
public loc_43b44d
public loc_43b47c
public loc_43b4dc
public loc_43b516
public loc_43b597
public loc_43b5ba
public loc_43b5e9
public loc_43b676
public loc_43b6be
public loc_43b71e
public loc_43b758
public loc_43b7b7
public loc_43b7f1
public loc_43b856
public loc_43b890
public loc_43b8e8
public loc_43b923
public loc_43b941
public def_43B379
public loc_43b961
public loc_43b967
public loc_43b97e
public loc_43b98d
public loc_43b99b
public loc_43ba21
public loc_43ba38
public loc_43ba40
public loc_43ba73
public loc_43bac1
public loc_43bb16
public loc_43bb4f
public loc_43bb63
public loc_43bb77
public loc_43bb8b
public loc_43bb9f
public loc_43bbb3
public loc_43bbc7
public loc_43bbdb
public loc_43bbef
public loc_43bc3d
public loc_43bc3f
public loc_43bc7b
public loc_43bc7d
public loc_43bcb8
public loc_43bcba
public loc_43bcf8
public loc_43bd47
public loc_43bd49
public loc_43bd85
public loc_43bd87
public loc_43bdc2
public loc_43bdc4
public loc_43bdfc
public loc_43be19
public loc_43be43
public loc_43be48
public def_43BB48
public loc_43be66
public loc_43bec3
public loc_43bec8
public loc_43bee8
public loc_43bf00
public loc_43bf1b
public loc_43bf47
public loc_43bf4c
public loc_43bfa1
public loc_43bfa3
public loc_43bfdf
public loc_43bfe1
public loc_43c01c
public loc_43c01e
public loc_43c074
public loc_43c086
public loc_43c0ce
public loc_43c0eb
public loc_43c0f0
public def_43B157
public jpt_43B157
public jpt_43B379
public jpt_43B3FF
public loc_43c150
public jpt_43BB48
.text segment byte public use32 'CODE'
_ZN25CPedToPlayerConversations6UpdateEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_43b0f0
push eax
mov dword ptr fs:[0], esp
sub esp, 090h
push ebx
push ebp
push esi
push -1
call near ptr _Z13FindPlayerPedi
xor ebx, ebx
push ebx
push -1
mov ebp, eax
call near ptr _Z17FindPlayerVehicleib
add esp, 0Ch
test eax, eax
je short loc_43b144
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
push offset unk_969a40
mov ecx, eax
mov dword ptr ds:[unk_969a40], eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_43b144:
mov eax, dword ptr ds:[unk_969a20]
mov esi, 3
cmp eax, esi
db 0Fh,087h,09Bh,0Fh,00h,00h ; ja 0x43c0f1
push edi
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x43c10c]
dd offset jpt_43B157
loc_43b15e:
mov eax, dword ptr ds:[unk_9691b4]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 07530h
cmp ecx, eax
db 0Fh,086h,07Ah,0Fh,00h,00h ; jbe 0x43c0f0
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
db 0Fh,085h,067h,0Fh,00h,00h ; jne 0x43c0f0
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
test eax, eax
db 0Fh,085h,04Eh,0Fh,00h,00h ; jne 0x43c0f0
call near ptr sub_43aac0
test al, al
db 0Fh,085h,041h,0Fh,00h,00h ; jne 0x43c0f0
push 1
mov ecx, ebp
call near ptr sub_43aba0
test al, al
db 0Fh,084h,030h,0Fh,00h,00h ; je 0x43c0f0
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr ds:[unk_969a3c]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 014h], ebx
loc_43b1d4:
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [edx + 8]
inc edi
cmp edi, eax
mov dword ptr ds:[unk_969a3c], edi
jl short loc_43b1ee
xor edi, edi
mov dword ptr ds:[unk_969a3c], edi
loc_43b1ee:
mov ecx, dword ptr [esp + 018h]
push edi
call near ptr _CPool_CPed__atIndex
mov esi, eax
cmp esi, ebx
db 0Fh,084h,065h,07h,00h,00h ; je 0x43b967
cmp byte ptr [esi + 0484h], 1
db 0Fh,085h,058h,07h,00h,00h ; jne 0x43b967
push 1
mov ecx, esi
call near ptr sub_43aba0
test al, al
db 0Fh,084h,041h,07h,00h,00h ; je 0x43b961
test dword ptr [esi + 0474h], 0800000h
db 0Fh,085h,031h,07h,00h,00h ; jne 0x43b961
mov ecx, esi
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
db 0Fh,084h,022h,07h,00h,00h ; je 0x43b961
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_43b24c
lea ecx, [esi + 4]
loc_43b24c:
mov eax, dword ptr [ebp + 014h]
cmp eax, ebx
je short loc_43b258
add eax, 030h
jmp short loc_43b25b
loc_43b258:
lea eax, [ebp + 4]
loc_43b25b:
push ecx
push eax
lea eax, [esp + 09Ch]
push eax
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea ecx, [esp + 080h]
push ecx
mov ecx, esi
call near ptr CPlaceable__getTopVector
push eax
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
add esp, 8
fnstsw ax
test ah, 041h
db 0Fh,085h,0CAh,06h,00h,00h ; jne 0x43b961
mov eax, dword ptr [ebp + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_43b2a4
lea ecx, [ebp + 4]
loc_43b2a4:
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_43b2b0
add eax, 030h
jmp short loc_43b2b3
loc_43b2b0:
lea eax, [esi + 4]
loc_43b2b3:
push ecx
push eax
lea edx, [esp + 054h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea eax, [esp + 08Ch]
push eax
mov ecx, ebp
call near ptr CPlaceable__getTopVector
push eax
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
add esp, 8
fnstsw ax
test ah, 041h
db 0Fh,085h,075h,06h,00h,00h ; jne 0x43b961
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
lea edi, [eax + 030h]
jne short loc_43b2f9
lea edi, [esi + 4]
loc_43b2f9:
lea ecx, [esp + 070h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push eax
lea edx, [esp + 064h]
push edi
push edx
call near ptr CVector__Sub
add esp, 014h
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858f48]
fnstsw ax
test ah, 5
db 0Fh,08Ah,035h,06h,00h,00h ; jp 0x43b961
mov eax, dword ptr [esi + 0598h]
cmp eax, 7
je short loc_43b346
cmp eax, 9
jl short loc_43b341
cmp eax, 010h
jle short loc_43b346
loc_43b341:
push 7
push ebx
jmp short loc_43b34a
loc_43b346:
push 0Ah
push 8
loc_43b34a:
call near ptr random
add esp, 8
lea ecx, [esi + 0294h]
mov dword ptr ds:[unk_9691bc], eax
mov edx, dword ptr [ecx]
push eax
call dword ptr [edx + 014h]
test al, al
db 0Fh,084h,0F6h,05h,00h,00h ; je 0x43b961
mov eax, dword ptr ds:[unk_9691bc]
cmp eax, 9
db 0Fh,087h,0D5h,05h,00h,00h ; ja 0x43b94e
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x43c11c]
dd offset jpt_43B379
loc_43b380:
mov edi, dword ptr ds:[unk_969a40]
cmp edi, ebx
db 0Fh,084h,0C0h,05h,00h,00h ; je 0x43b94e
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_43b39b
lea ecx, [esi + 4]
loc_43b39b:
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_43b3a7
add eax, 030h
jmp short loc_43b3aa
loc_43b3a7:
lea eax, [edi + 4]
loc_43b3aa:
push ecx
push eax
lea eax, [esp + 06Ch]
push eax
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
add esp, 0Ch
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 5
db 0Fh,08Ah,06Fh,05h,00h,00h ; jp 0x43b94e
movsx ecx, word ptr [edi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx eax, byte ptr [edx + 04Dh]
dec eax
cmp eax, 8
db 0Fh,087h,056h,05h,00h,00h ; ja 0x43b94e
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x43c150]
dd offset loc_43c150
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x43c144]
dd offset jpt_43B3FF
loc_43b406:
fld dword ptr [edi + 04C0h]
fcomp dword ptr ds:[fAircraftMaxHeight]
fnstsw ax
test ah, 041h
jne near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 039h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b44d:
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 030h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b47c:
push 042h
call near ptr _ZN6CStats12GetStatValueEt
xor ecx, ecx
mov cx, word ptr [esi + 020h]
add esp, 4
and ecx, 01FFh
mov dword ptr [esp + 010h], ecx
fiadd dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858fb4]
call near ptr __ftol2
cmp eax, 01F4h
jle short loc_43b4dc
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Ah
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b4dc:
cmp eax, 096h
jge near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 031h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b516:
push 042h
call near ptr _ZN6CStats12GetStatValueEt
xor edx, edx
mov dx, word ptr [esi + 020h]
and edx, 01FFh
mov dword ptr [esp + 014h], edx
fiadd dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858fb4]
call near ptr __ftol2
push -1
mov edi, eax
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov ecx, dword ptr [eax + 4]
add esp, 8
push ebx
call near ptr _ZN15CPedClothesDesc20HasVisibleNewHairCutEi
test al, al
je near ptr def_43B379
cmp edi, 01F4h
jle short loc_43b597
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Bh
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b597:
cmp edi, 096h
jl short loc_43b5ba
push 01Fh
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[unk_858c80]
add esp, 4
fnstsw ax
test ah, 5
jp near ptr def_43B379
loc_43b5ba:
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 032h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b5e9:
push 017h
call near ptr _ZN6CStats12GetStatValueEt
xor eax, eax
mov al, byte ptr [esi + 020h]
and eax, 0FFh
mov dword ptr [esp + 014h], eax
fiadd dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858bf4]
call near ptr __ftol2
push 015h
mov edi, eax
call near ptr _ZN6CStats12GetStatValueEt
xor ecx, ecx
mov cl, byte ptr [esi + 020h]
add esp, 8
and ecx, 0FFh
mov dword ptr [esp + 010h], ecx
fiadd dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858bf4]
call near ptr __ftol2
cmp edi, 0190h
jle short loc_43b676
cmp eax, 0FAh
jge short loc_43b676
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Ch
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b676:
sub edi, eax
cmp edi, 0C8h
jge near ptr def_43B379
cmp eax, 01F4h
jle near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 033h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b6be:
push 042h
call near ptr _ZN6CStats12GetStatValueEt
xor edx, edx
mov dx, word ptr [esi + 020h]
add esp, 4
and edx, 03FFh
mov dword ptr [esp + 010h], edx
fiadd dword ptr [esp + 010h]
fsub dword ptr ds:[unk_8594d8]
call near ptr __ftol2
cmp eax, 02BCh
jle short loc_43b71e
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Dh
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b71e:
cmp eax, 012Ch
jge near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 034h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b758:
push 019h
call near ptr _ZN6CStats12GetStatValueEt
xor eax, eax
mov ax, word ptr [esi + 020h]
add esp, 4
and eax, 01FFh
mov dword ptr [esp + 010h], eax
fiadd dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858fb4]
call near ptr __ftol2
cmp eax, 02BCh
jle short loc_43b7b7
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Eh
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b7b7:
cmp eax, 012Ch
jge near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 035h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b7f1:
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov ecx, dword ptr [eax + 4]
add esp, 4
call near ptr _ZN15CPedClothesDesc16HasVisibleTattooEv
test al, al
je near ptr def_43B379
push 03E8h
push ebx
call near ptr random
add esp, 8
cmp eax, 02BCh
jle short loc_43b856
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 03Fh
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b856:
cmp eax, 012Ch
jge near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 036h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b890:
fld dword ptr ds:[_ZN8CWeather4WindE]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp short loc_43b8e8
mov al, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
cmp al, 014h
jae near ptr def_43B379
cmp al, 6
jbe near ptr def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je near ptr def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 040h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], 1
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43b99b
loc_43b8e8:
fld dword ptr ds:[_ZN8CWeather4WindE]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short def_43B379
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je short def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 037h
mov ecx, esi
mov byte ptr ds:[unk_9691b1], bl
call near ptr _ZN4CPed3SayEtjfhhh
jmp short loc_43b99b
loc_43b923:
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
je short def_43B379
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 0FBh
jmp short loc_43b98d
loc_43b941:
push esi
call near ptr sub_4e38c0
add esp, 4
test al, al
jne short loc_43b97e
def_43B379:
call near ptr _rand
and eax, 0FFFh
cmp eax, 3
je near ptr loc_43ba21
loc_43b961:
mov edi, dword ptr ds:[unk_969a3c]
loc_43b967:
mov eax, dword ptr [esp + 014h]
inc eax
cmp eax, 8
mov dword ptr [esp + 014h], eax
db 0Fh,08Ch,05Bh,0F8h,0FFh,0FFh ; jl 0x43b1d4
db 0E9h,072h,07h,00h,00h ; jmp 0x43c0f0
loc_43b97e:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 0FCh
loc_43b98d:
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
mov byte ptr ds:[unk_9691b1], 1
loc_43b99b:
push offset unk_9691c0
mov ecx, esi
mov dword ptr ds:[unk_969a20], 1
mov dword ptr ds:[unk_9691c0], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push ebx
mov ecx, esi
mov dword ptr ds:[unk_9691b4], eax
mov dword ptr ds:[unk_9691b8], eax
call near ptr _ZN4CPed16DisablePedSpeechEs
push ebx
push 8
push 01F4h
push 03E800000h
push ebx
push ebx
push 5
push 0186A0h
push ebp
push esi
push offset taskName
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
push ebx
push 8
push 01F4h
push 03E800000h
push ebx
push ebx
push 5
push 0186A0h
push esi
push ebp
push offset aPed2pl_conve_0
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
db 0E9h,0CFh,06h,00h,00h ; jmp 0x43c0f0
loc_43ba21:
push ebx
push ebx
push ebx
push 03F800000h
push ebx
push 058h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
db 0E9h,0B8h,06h,00h,00h ; jmp 0x43c0f0
loc_43ba38:
cmp dword ptr ds:[unk_9691c0], ebx
jne short loc_43ba73
loc_43ba40:
mov dword ptr ds:[unk_969a20], ebx
call near ptr sub_4e3960
push ebp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
db 0Fh,084h,092h,06h,00h,00h ; je 0x43c0f0
push 0FAh
push ebp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
db 0E9h,07Dh,06h,00h,00h ; jmp 0x43c0f0
loc_43ba73:
mov ecx, dword ptr ds:[unk_9691b8]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 0FA0h
cmp eax, ecx
jbe near ptr loc_43bb16
mov dword ptr ds:[unk_969a20], ebx
call near ptr sub_4e3960
mov ecx, dword ptr ds:[unk_9691c0]
call near ptr _ZN4CPed15EnablePedSpeechEv
push ebp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_43bac1
push 0FAh
push ebp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_43bac1:
mov edx, dword ptr ds:[unk_9691c0]
push edx
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
db 0Fh,084h,016h,06h,00h,00h ; je 0x43c0f0
mov eax, dword ptr ds:[unk_9691c0]
push 0FAh
push eax
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
cmp byte ptr ds:[unk_9691b1], bl
db 0Fh,084h,0F5h,05h,00h,00h ; je 0x43c0f0
mov ecx, dword ptr ds:[unk_9691c0]
push ebx
push ebx
push ebx
push 03F800000h
push ebx
push 038h
call near ptr _ZN4CPed3SayEtjfhhh
db 0E9h,0DAh,05h,00h,00h ; jmp 0x43c0f0
loc_43bb16:
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad23ConversationYesJustDownEv
test al, al
db 0Fh,084h,038h,03h,00h,00h ; je 0x43be66
cmp byte ptr ds:[unk_9691b1], bl
db 0Fh,084h,0DFh,02h,00h,00h ; je 0x43be19
mov eax, dword ptr ds:[unk_9691bc]
cmp eax, 9
db 0Fh,087h,07h,03h,00h,00h ; ja 0x43be4f
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x43c15c]
dd offset jpt_43BB48
loc_43bb4f:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 081h
jmp near ptr loc_43be48
loc_43bb63:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 082h
jmp near ptr loc_43be48
loc_43bb77:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 086h
jmp near ptr loc_43be48
loc_43bb8b:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 089h
jmp near ptr loc_43be48
loc_43bb9f:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 08Ah
jmp near ptr loc_43be48
loc_43bbb3:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 08Bh
jmp near ptr loc_43be48
loc_43bbc7:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 08Ch
jmp near ptr loc_43be48
loc_43bbdb:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 0EAh
jmp near ptr loc_43be48
loc_43bbef:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 0ECh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
push 064h
push ebx
call near ptr random
add esp, 8
cmp eax, 04Bh
jge near ptr loc_43c0eb
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], ebx
je short loc_43bc3d
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov esi, eax
jmp short loc_43bc3f
loc_43bc3d:
xor esi, esi
loc_43bc3f:
or edi, 0FFFFFFFFh
push 020h
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 1
je short loc_43bc7b
push 041000000h
push ebx
push ebx
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_43bc7d
loc_43bc7b:
xor eax, eax
loc_43bc7d:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 2
je short loc_43bcb8
push ebx
push ebx
push ebx
push ebx
push edi
push ebp
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_43bcba
loc_43bcb8:
xor eax, eax
loc_43bcba:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push ebx
push esi
push 3
lea ecx, [esp + 028h]
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov ecx, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [ecx + 047Ch]
push ebx
lea edx, [esp + 020h]
mov dword ptr [esp + 0ACh], 3
push edx
jmp near ptr loc_43bdfc
loc_43bcf8:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 06Bh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
push 064h
push ebx
call near ptr random
add esp, 8
cmp eax, 04Bh
jge near ptr loc_43c0eb
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 4
je short loc_43bd47
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov esi, eax
jmp short loc_43bd49
loc_43bd47:
xor esi, esi
loc_43bd49:
or edi, 0FFFFFFFFh
push 020h
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 5
je short loc_43bd85
push 041000000h
push ebx
push ebx
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_43bd87
loc_43bd85:
xor eax, eax
loc_43bd87:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 6
je short loc_43bdc2
push ebx
push ebx
push ebx
push ebx
push edi
push ebp
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_43bdc4
loc_43bdc2:
xor eax, eax
loc_43bdc4:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push ebx
push esi
push 3
lea ecx, [esp + 028h]
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [eax + 047Ch]
push ebx
lea ecx, [esp + 020h]
mov dword ptr [esp + 0ACh], 7
push ecx
loc_43bdfc:
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 0A8h], edi
call near ptr _ZN19CEventScriptCommandD2Ev
jmp near ptr loc_43c0eb
loc_43be19:
mov edx, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [edx + 0598h]
push eax
call near ptr _ZN8CPedType12IsFemaleTypeEi
add esp, 4
test al, al
push ebx
push ebx
push 1
push 03F800000h
push ebx
je short loc_43be43
push 083h
jmp short loc_43be48
loc_43be43:
push 084h
loc_43be48:
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
def_43BB48:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_969a20], esi
mov dword ptr ds:[unk_9691b8], ecx
jmp near ptr loc_43c0f0
loc_43be66:
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad22ConversationNoJustDownEv
test al, al
je near ptr loc_43c0f0
cmp byte ptr ds:[unk_9691b1], bl
je near ptr loc_43bf1b
mov eax, dword ptr ds:[unk_9691bc]
sub eax, 8
je short loc_43bf00
dec eax
je short loc_43bee8
mov edx, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [edx + 0598h]
push eax
call near ptr _ZN8CPedType12IsFemaleTypeEi
add esp, 4
test al, al
push ebx
push ebx
push 1
push 03F800000h
mov ecx, ebp
push ebx
je short loc_43bec3
push 083h
jmp short loc_43bec8
loc_43bec3:
push 084h
loc_43bec8:
call near ptr _ZN4CPed3SayEtjfhhh
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_969a20], 2
mov dword ptr ds:[unk_9691b8], ecx
jmp near ptr loc_43c0f0
loc_43bee8:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 06Ah
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43c0eb
loc_43bf00:
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 0EBh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_43c0eb
loc_43bf1b:
mov edx, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [edx + 0598h]
push eax
call near ptr _ZN8CPedType12IsFemaleTypeEi
add esp, 4
test al, al
push ebx
push ebx
push 1
push 03F800000h
mov ecx, ebp
push ebx
je short loc_43bf47
push 087h
jmp short loc_43bf4c
loc_43bf47:
push 088h
loc_43bf4c:
call near ptr _ZN4CPed3SayEtjfhhh
mov eax, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [eax + 0598h]
cmp eax, 8
je near ptr loc_43c074
push 064h
push ebx
call near ptr random
add esp, 8
cmp eax, 028h
jge near ptr loc_43c074
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 8
je short loc_43bfa1
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov esi, eax
jmp short loc_43bfa3
loc_43bfa1:
xor esi, esi
loc_43bfa3:
or edi, 0FFFFFFFFh
push 020h
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 9
je short loc_43bfdf
push 041000000h
push ebx
push ebx
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_43bfe1
loc_43bfdf:
xor eax, eax
loc_43bfe1:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0A8h], 0Ah
je short loc_43c01c
push ebx
push ebx
push ebx
push ebx
push edi
push ebp
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_43c01e
loc_43c01c:
xor eax, eax
loc_43c01e:
push eax
mov ecx, esi
mov dword ptr [esp + 0ACh], edi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push ebx
push esi
push 3
lea ecx, [esp + 040h]
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov ecx, dword ptr ds:[unk_9691c0]
mov eax, dword ptr [ecx + 047Ch]
push ebx
lea edx, [esp + 038h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0B0h], 0Bh
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 034h]
mov dword ptr [esp + 0A8h], edi
call near ptr _ZN19CEventScriptCommandD2Ev
mov esi, 3
loc_43c074:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_969a20], esi
mov dword ptr ds:[unk_9691b8], eax
jmp short loc_43c0f0
loc_43c086:
mov ecx, dword ptr ds:[unk_9691c0]
cmp ecx, ebx
db 0Fh,084h,0ACh,0F9h,0FFh,0FFh ; je 0x43ba40
mov edx, dword ptr ds:[unk_9691b8]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 0BB8h
cmp eax, edx
jbe short loc_43c0f0
call near ptr dummy_5EFF50
test al, al
jne short loc_43c0f0
mov ecx, dword ptr ds:[unk_9691c0]
push ebx
push ebx
push 1
push 03F800000h
push ebx
push 085h
call near ptr _ZN4CPed3SayEtjfhhh
jmp short loc_43c074
loc_43c0ce:
mov ecx, dword ptr ds:[unk_9691b8]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 09C4h
cmp eax, ecx
ja short loc_43c0eb
cmp dword ptr ds:[unk_9691c0], ebx
jne short loc_43c0f0
loc_43c0eb:
call near ptr sub_43ab10
loc_43c0f0:
pop edi
def_43B157:
mov ecx, dword ptr [esp + 09Ch]
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 09Ch
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_43B157:
dd offset loc_43b15e
dd offset loc_43ba38
dd offset loc_43c086
dd offset loc_43c0ce
jpt_43B379:
dd offset loc_43b380
dd offset loc_43b47c
dd offset loc_43b516
dd offset loc_43b5e9
dd offset loc_43b6be
dd offset loc_43b758
dd offset loc_43b7f1
dd offset loc_43b890
dd offset loc_43b923
dd offset loc_43b941
jpt_43B3FF:
dd offset loc_43b44d
dd offset loc_43b406
dd offset def_43B379
loc_43c150:
db 00h,01h,01h,00h,00h,00h,02h,02h,01h,08Dh,049h,00h
jpt_43BB48:
dd offset loc_43bb4f
dd offset loc_43bb63
dd offset loc_43bb77
dd offset loc_43bb8b
dd offset loc_43bb9f
dd offset loc_43bbb3
dd offset loc_43bbc7
dd offset loc_43bbdb
dd offset loc_43bbef
dd offset loc_43bcf8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
