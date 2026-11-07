.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z17FindPlayerVehicleib:near
extern _ZN12CCutsceneMgr10ms_runningE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern __ftol2:near
extern gpShadowBikeTex:byte
extern gpShadowHeliTex:byte
extern gpShadowBaronTex:byte
extern fOne:byte
extern fZero:byte
extern gpShadowCarTex:byte
extern sub_70f9b0:near
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c20:byte
extern unk_858c84:byte
extern unk_858cc8:byte
extern unk_858ce8:byte
extern unk_858ee8:byte
extern unk_858f08:byte
extern unk_858f34:byte
extern unk_859008:byte
extern unk_859994:byte
extern unk_86c824:byte
extern unk_8722d8:byte
extern unk_872728:byte
extern unk_87272c:byte
extern unk_872730:byte
extern unk_872734:byte
extern unk_872738:byte
extern unk_87273c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f118:byte
extern unk_b7c4e8:byte
public _ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE
public loc_70bde1
public loc_70bde4
public loc_70be06
public loc_70be0b
public loc_70be62
public loc_70be77
public loc_70be86
public loc_70be8e
public loc_70be9d
public loc_70bea5
public loc_70beb4
public loc_70beba
public loc_70bee1
public loc_70bf09
public loc_70bf5c
public loc_70bf8d
public loc_70bfb2
public loc_70bfd4
public loc_70bfe8
public loc_70c01f
public loc_70c031
public loc_70c035
public loc_70c075
public loc_70c0c1
public loc_70c0c3
public loc_70c0d3
public loc_70c0f3
public loc_70c119
public loc_70c13d
public loc_70c143
public loc_70c1d9
public loc_70c1db
public loc_70c202
public loc_70c22a
public loc_70c24c
public loc_70c26c
public loc_70c27a
public loc_70c28b
public loc_70c34f
public loc_70c38b
public loc_70c408
public loc_70c44f
public loc_70c451
public loc_70c454
public loc_70c45c
public loc_70c46c
public loc_70c480
public loc_70c4b8
public loc_70c4c8
public loc_70c4e0
.text segment byte public use32 'CODE'
_ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE:
sub esp, 044h
push ebx
call near ptr sub_70f9b0
test al, al
db 0Fh,085h,0A3h,06h,00h,00h ; jne 0x70c454
push ebp
mov ebp, dword ptr ds:[gpShadowCarTex]
push esi
mov esi, dword ptr ds:[unk_b7c4e8]
test si, si
push edi
db 0Fh,084h,088h,06h,00h,00h ; je 0x70c451
mov edi, dword ptr [esp + 058h]
mov eax, dword ptr [edi + 014h]
test eax, eax
mov dword ptr [esp + 01Ch], 040900000h
je short loc_70bde1
add eax, 030h
jmp short loc_70bde4
loc_70bde1:
lea eax, [edi + 4]
loc_70bde4:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
je short loc_70be06
add eax, 030h
jmp short loc_70be0b
loc_70be06:
mov eax, offset unk_b6f02c
loc_70be0b:
mov edx, dword ptr [eax + 4]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 040h], edx
fsub dword ptr [esp + 040h]
fld dword ptr [esp + 030h]
mov dword ptr [esp + 03Ch], ecx
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 044h], eax
mov al, byte ptr ds:[_ZN12CCutsceneMgr10ms_runningE]
test al, al
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fst dword ptr [esp + 018h]
fstp st(2)
fstp st(0)
je short loc_70be62
fld dword ptr ds:[unk_b6f118]
fmul dword ptr ds:[unk_b6f118]
fmul dword ptr ds:[unk_858b90]
fdivp st(1), st(0)
fst dword ptr [esp + 018h]
loc_70be62:
mov eax, dword ptr [esp + 05Ch]
add eax, -2
xor cl, cl
cmp eax, 3
db 077h,035h ; ja 0x70bea5
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x70c45c]
dd offset loc_70c45c
loc_70be77:
fcomp dword ptr ds:[unk_87273c]
fnstsw ax
test ah, 5
jp short loc_70be86
mov cl, 1
loc_70be86:
fld dword ptr ds:[unk_86c824]
jmp short loc_70beba
loc_70be8e:
fcomp dword ptr ds:[unk_872738]
fnstsw ax
test ah, 5
jp short loc_70be9d
mov cl, 1
loc_70be9d:
fld dword ptr ds:[unk_872734]
jmp short loc_70beba
loc_70bea5:
fcomp dword ptr ds:[unk_872730]
fnstsw ax
test ah, 5
jp short loc_70beb4
mov cl, 1
loc_70beb4:
fld dword ptr ds:[unk_859008]
loc_70beba:
test cl, cl
db 0Fh,084h,08Dh,05h,00h,00h ; je 0x70c44f
fld dword ptr [esp + 018h]
fsqrt
fld st(1)
fmul dword ptr ds:[unk_858f34]
fld st(1)
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_70bee1
fstp st(0)
fstp st(0)
jmp short loc_70bf09
loc_70bee1:
fxch st(1)
movsx ecx, si
fsub st(0), st(1)
mov dword ptr [esp + 018h], ecx
fxch st(2)
fmul dword ptr ds:[unk_858c84]
fdivp st(2), st(0)
fxch st(1)
fsubr dword ptr ds:[fOne]
fimul dword ptr [esp + 018h]
call near ptr __ftol2
mov esi, eax
loc_70bf09:
movsx ebx, word ptr [edi + 022h]
fstp st(0)
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
cmp ebx, 01E1h
fld dword ptr [eax + 010h]
mov dword ptr [esp + 018h], 03F800000h
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 0Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 014h]
db 077h,023h ; ja 0x70bf5c
db 0Fh,084h,095h,00h,00h,00h ; je 0x70bfd4
add ebx, 0FFFFFE5Fh
cmp ebx, 034h
db 0Fh,087h,0E7h,00h,00h,00h ; ja 0x70c035
db 0Fh,0B6h,093h ; movzx edx, byte ptr [ebx + 0x70c480]
dd offset loc_70c480
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x70c46c]
dd offset loc_70c46c
loc_70bf5c:
cmp ebx, 020Ah
db 0Fh,087h,080h,00h,00h,00h ; ja 0x70bfe8
cmp ebx, 0209h
db 073h,064h ; jae 0x70bfd4
add ebx, 0FFFFFE19h
cmp ebx, 017h
db 0Fh,087h,0B6h,00h,00h,00h ; ja 0x70c035
db 0Fh,0B6h,08Bh ; movzx ecx, byte ptr [ebx + 0x70c4c8]
dd offset loc_70c4c8
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x70c4b8]
dd offset loc_70c4b8
loc_70bf8d:
fld dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 03E4CCCCDh
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 014h]
jmp near ptr loc_70c035
loc_70bfb2:
fld dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03F000000h
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859994]
jmp short loc_70c031
loc_70bfd4:
fld dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 03D4CCCCDh
fmul dword ptr ds:[unk_858f08]
jmp short loc_70c031
loc_70bfe8:
cmp ebx, 020Bh
je short loc_70c01f
cmp ebx, 021Bh
db 0Fh,084h,055h,04h,00h,00h ; je 0x70c451
cmp ebx, -2
jne short loc_70c035
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 014h]
jmp short loc_70c035
loc_70c01f:
fld dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 03CF5C28Fh
fmul dword ptr ds:[unk_858ce8]
loc_70c031:
fstp dword ptr [esp + 010h]
loc_70c035:
fld dword ptr [esp + 010h]
mov ebx, dword ptr [esp + 05Ch]
cmp ebx, 5
fmul dword ptr ds:[unk_858b8c]
fsub dword ptr [eax + 010h]
mov eax, dword ptr [edi + 014h]
fmul dword ptr [esp + 018h]
fld st(0)
fmul dword ptr [eax + 010h]
fsubr dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fmul dword ptr [eax + 014h]
fsubr dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
db 0Fh,087h,0D5h,00h,00h,00h ; ja 0x70c143
db 0FFh,024h,09Dh ; jmp dword ptr [ebx*4 + 0x70c4e0]
dd offset loc_70c4e0
loc_70c075:
fld dword ptr [edi + 0648h]
mov dl, byte ptr [edi + 036h]
fabs
fmul dword ptr ds:[unk_8722d8]
and dl, 0F8h
cmp dl, 020h
fadd dword ptr ds:[fOne]
jne short loc_70c0c3
fld dword ptr [eax + 8]
fabs
fcom dword ptr ds:[unk_858cc8]
fnstsw ax
test ah, 041h
jne short loc_70c0c1
fmul dword ptr ds:[unk_858b90]
mov ebp, dword ptr ds:[gpShadowBikeTex]
faddp st(1), st(0)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
jmp near ptr loc_70c143
loc_70c0c1:
fstp st(0)
loc_70c0c3:
fmul dword ptr [esp + 014h]
mov ebp, dword ptr ds:[gpShadowBikeTex]
fstp dword ptr [esp + 014h]
jmp short loc_70c143
loc_70c0d3:
mov ebp, dword ptr ds:[gpShadowHeliTex]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne short loc_70c143
mov dword ptr [esp + 01Ch], 042480000h
jmp short loc_70c143
loc_70c0f3:
mov ebp, dword ptr ds:[gpShadowBaronTex]
mov esi, dword ptr ds:[unk_b7c4e8]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne short loc_70c143
mov dword ptr [esp + 01Ch], 042480000h
jmp short loc_70c143
loc_70c119:
fld dword ptr [esp + 010h]
mov ebp, dword ptr ds:[gpShadowBaronTex]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_87272c]
fstp dword ptr [esp + 014h]
jmp short loc_70c143
loc_70c13d:
mov ebp, dword ptr ds:[gpShadowCarTex]
loc_70c143:
mov eax, dword ptr [edi + 014h]
mov edx, dword ptr [eax + 010h]
lea ecx, [eax + 010h]
mov eax, dword ptr [eax + 014h]
mov dword ptr [esp + 028h], edx
lea edx, [esp + 048h]
push edx
mov dword ptr [esp + 030h], eax
push ecx
lea eax, [esp + 044h]
push eax
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 048h]
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 04Ch]
fmul dword ptr [esp + 048h]
add esp, 0Ch
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jp short loc_70c1d9
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
jmp short loc_70c1db
loc_70c1d9:
fstp st(0)
loc_70c1db:
mov ecx, dword ptr [edi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70c202
fld dword ptr [esp + 020h]
fchs
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fchs
fstp dword ptr [esp + 024h]
loc_70c202:
mov eax, ebx
dec eax
je short loc_70c24c
dec eax
jne short loc_70c26c
fld dword ptr [ecx + 8]
fabs
fcomp dword ptr ds:[unk_872728]
fnstsw ax
test ah, 041h
jne short loc_70c22a
mov eax, dword ptr [ecx + 020h]
mov edx, dword ptr [ecx + 024h]
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], edx
loc_70c22a:
fld dword ptr [ecx + 018h]
fabs
fcomp dword ptr ds:[unk_872728]
fnstsw ax
test ah, 041h
jne short loc_70c26c
mov eax, dword ptr [ecx + 020h]
mov ecx, dword ptr [ecx + 024h]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
jmp short loc_70c26c
loc_70c24c:
fld dword ptr [ecx + 8]
fabs
fcomp dword ptr ds:[unk_858cc8]
fnstsw ax
test ah, 041h
jne short loc_70c26c
mov edx, dword ptr [ecx + 020h]
mov eax, dword ptr [ecx + 024h]
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
loc_70c26c:
mov al, byte ptr [edi + 042Ch]
test al, al
jns short loc_70c27a
mov cl, 1
jmp short loc_70c28b
loc_70c27a:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
sete cl
loc_70c28b:
fld dword ptr [edi + 04Ch]
mov byte ptr [esp + 018h], cl
fld dword ptr [edi + 048h]
fld dword ptr [edi + 044h]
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
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
je near ptr loc_70c38b
test cl, cl
jne near ptr loc_70c38b
mov ecx, dword ptr [edi + 014h]
fld dword ptr [ecx + 028h]
push 03DCCCCCDh
fcomp dword ptr ds:[fZero]
push 0
fld dword ptr [esp + 01Ch]
push 0
fmul dword ptr ds:[unk_858b8c]
push 03F800000h
fld dword ptr [esp + 020h]
push 040900000h
fmul dword ptr ds:[unk_858b8c]
push esi
push esi
fnstsw ax
push esi
fld st(1)
fmul dword ptr [esp + 044h]
push esi
sub esp, 010h
inc edi
test ah, 041h
jne short loc_70c34f
fstp dword ptr [esp + 0Ch]
lea edx, [esp + 064h]
fxch st(1)
fmul dword ptr [esp + 054h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 05Ch]
fstp dword ptr [esp]
push edx
push ebp
push 1
push edi
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
loc_70c34f:
fchs
lea eax, [esp + 064h]
fstp dword ptr [esp + 0Ch]
fxch st(1)
fmul dword ptr [esp + 054h]
fchs
fstp dword ptr [esp + 8]
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 05Ch]
fstp dword ptr [esp]
push eax
push ebp
push 1
push edi
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
loc_70c38b:
mov ecx, dword ptr [edi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fnstsw ax
fld st(1)
fmul dword ptr [esp + 024h]
test ah, 041h
mov eax, dword ptr [esp + 018h]
push eax
push 0
push 03F800000h
push eax
jne short loc_70c408
mov edx, dword ptr [esp + 02Ch]
push edx
push esi
push esi
push esi
push esi
sub esp, 010h
fstp dword ptr [esp + 0Ch]
lea eax, [esp + 064h]
fxch st(1)
fmul dword ptr [esp + 054h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 05Ch]
fstp dword ptr [esp]
push eax
push ebp
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
loc_70c408:
mov ecx, dword ptr [esp + 02Ch]
fchs
push ecx
push esi
push esi
push esi
push esi
sub esp, 010h
fstp dword ptr [esp + 0Ch]
lea edx, [esp + 064h]
fxch st(1)
fmul dword ptr [esp + 054h]
fchs
fstp dword ptr [esp + 8]
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 05Ch]
fstp dword ptr [esp]
push edx
push ebp
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
loc_70c44f:
fstp st(0)
loc_70c451:
pop edi
pop esi
pop ebp
loc_70c454:
pop ebx
add esp, 044h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_70c45c:
dd offset loc_70be77
dd offset loc_70be77
dd offset loc_70be77
dd offset loc_70be8e
loc_70c46c:
dd offset loc_70bfb2
dd offset loc_70bfd4
dd offset loc_70c01f
dd offset loc_70bf8d
dd offset loc_70c035
loc_70c480:
db 00h,04h,04h,04h,04h,04h,04h,04h,00h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,00h,01h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,01h,01h,02h,04h
db 03h,04h,04h,02h,00h,08Dh,049h,00h
loc_70c4b8:
dd offset loc_70bfb2
dd offset loc_70bf8d
dd offset loc_70bfd4
dd offset loc_70c035
loc_70c4c8:
db 00h,03h,03h,03h,03h,03h,03h,03h,03h,03h,00h,03h,03h,03h,01h,03h
db 03h,03h,03h,03h,03h,03h,02h,02h
loc_70c4e0:
dd offset loc_70c13d
dd offset loc_70c075
dd offset loc_70c0d3
dd offset loc_70c0f3
dd offset loc_70c119
dd offset loc_70c0f3
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
