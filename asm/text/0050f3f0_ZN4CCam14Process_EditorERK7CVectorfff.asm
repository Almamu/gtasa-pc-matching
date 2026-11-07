.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern _Z17FindPlayerVehicleib:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN4CHud19m_Wants_To_Draw_HudE:byte
extern _ZN4CPad6GetPadEi:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern gpShadowExplosionTex:byte
extern aCamx0_3fCamy0_:byte
extern aFrontx0_3fFron:byte
extern aLookat0_3fLook:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern gbBigWhiteDebugLightSwitchedOn:byte
extern sprintf:near
extern sub_509ce0:near
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_858c80:byte
extern unk_8595ec:byte
extern unk_8630f4:byte
extern unk_863194:byte
extern unk_863198:byte
extern unk_86319c:byte
extern unk_8631a0:byte
extern unk_8631a4:byte
extern unk_8631a8:byte
extern unk_b6ffe4:byte
public _ZN4CCam14Process_EditorERK7CVectorfff
public loc_50f44d
public loc_50f453
public loc_50f4f0
public loc_50f502
public loc_50f518
public loc_50f53d
public loc_50f55c
public loc_50f579
public loc_50f57f
public loc_50f59e
public loc_50f5bd
public loc_50f5c9
public loc_50f5e6
public loc_50f680
public loc_50f6de
public loc_50f717
public loc_50f720
public loc_50f740
public loc_50f763
public loc_50f780
public loc_50f7a3
public loc_50f7d0
public loc_50f7f7
public loc_50f820
public loc_50f847
public loc_50f866
public loc_50f8b2
public loc_50f957
.text segment byte public use32 'CODE'
_ZN4CCam14Process_EditorERK7CVectorfff:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 0120h
push ebx
push ebp
push esi
mov esi, ecx
mov al, byte ptr [esi + 0Ah]
test al, al
push edi
je short loc_50f453
mov dword ptr [esp + 014h], 044470000h
mov ecx, dword ptr [esp + 014h]
lea eax, [esi + 019Ch]
mov dword ptr [eax], ecx
mov dword ptr [esp + 018h], 0C46A4000h
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 042200000h
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], edx
lea edi, [esi + 021Ch]
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [edi]
test ecx, ecx
je short loc_50f44d
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_50f44d:
mov dword ptr [edi], 0
loc_50f453:
mov byte ptr [esi + 0Ah], 0
mov edx, dword ptr ds:[Camera]
push 03E99999Ah
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
push 1
mov dword ptr [esi + 0B4h], 0428C0000h
call near ptr _ZN4CPad6GetPadEi
mov di, word ptr [eax]
push 1
call near ptr _ZN4CPad6GetPadEi
movsx eax, word ptr [eax + 2]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr [esi + 021Ch]
movsx ecx, di
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], ecx
fmul dword ptr ds:[unk_8595ec]
add esp, 010h
test eax, eax
fmul dword ptr ds:[unk_858b38]
fadd dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8631a8]
fmul dword ptr ds:[unk_8631a4]
fadd dword ptr [esi + 0BCh]
fstp dword ptr [esi + 0BCh]
je short loc_50f502
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_50f4f0
mov edx, dword ptr [ecx + 030h]
lea eax, [ecx + 030h]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 8]
jmp short loc_50f518
loc_50f4f0:
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax + 8]
add eax, 4
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 8]
jmp short loc_50f518
loc_50f502:
mov eax, dword ptr [esi + 019Ch]
mov ecx, dword ptr [esi + 01A0h]
mov edx, dword ptr [esi + 01A4h]
mov dword ptr [esp + 014h], eax
loc_50f518:
fld dword ptr [esi + 0ACh]
mov dword ptr [esp + 018h], ecx
fcomp dword ptr ds:[unk_8631a0]
mov dword ptr [esp + 01Ch], edx
fnstsw ax
test ah, 041h
jne short loc_50f53d
mov dword ptr [esi + 0ACh], 03FC7F1E7h
loc_50f53d:
fld dword ptr [esi + 0ACh]
fcomp dword ptr ds:[unk_8630f4]
fnstsw ax
test ah, 5
jp short loc_50f55c
mov dword ptr [esi + 0ACh], 0BFC7F1E7h
jmp short loc_50f57f
loc_50f55c:
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 01Ch], 0
je short loc_50f59e
fld dword ptr ds:[unk_b6ffe4]
fadd dword ptr ds:[unk_858b1c]
loc_50f579:
fstp dword ptr ds:[unk_b6ffe4]
loc_50f57f:
fld dword ptr ds:[unk_b6ffe4]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 041h
jne short loc_50f5c9
mov dword ptr ds:[unk_b6ffe4], 0428C0000h
jmp short loc_50f5e6
loc_50f59e:
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 020h], 0
je short loc_50f5bd
fld dword ptr ds:[unk_b6ffe4]
fsub dword ptr ds:[unk_858b1c]
jmp short loc_50f579
loc_50f5bd:
mov dword ptr ds:[unk_b6ffe4], 0
jmp short loc_50f5e6
loc_50f5c9:
fld dword ptr ds:[unk_b6ffe4]
fcomp dword ptr ds:[unk_86319c]
fnstsw ax
test ah, 5
jp short loc_50f5e6
mov dword ptr ds:[unk_b6ffe4], 0C28C0000h
loc_50f5e6:
fld dword ptr [esp + 014h]
lea edi, [esi + 019Ch]
fsub dword ptr [edi]
lea ebx, [esi + 0190h]
mov eax, ebx
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
fld dword ptr [esp + 018h]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 028h]
fsub dword ptr [edi + 8]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 8], ecx
mov ecx, ebx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_b6ffe4]
fmul dword ptr [ebx]
fld dword ptr ds:[unk_b6ffe4]
fmul dword ptr [ebx + 4]
fld dword ptr ds:[unk_b6ffe4]
fmul dword ptr [ebx + 8]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
fld dword ptr [esi + 01A4h]
fcomp dword ptr ds:[unk_863198]
fnstsw ax
test ah, 5
jp short loc_50f680
mov dword ptr [esi + 01A4h], 0C3E10000h
loc_50f680:
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 0Eh], 0
je near ptr loc_50f720
cmp word ptr [eax + 03Eh], 0
jne near ptr loc_50f720
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_50f6de
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edx, dword ptr [eax]
add esp, 8
push 0
sub esp, 0Ch
mov ecx, edi
mov ebp, dword ptr [ecx]
mov ebx, esp
mov dword ptr [ebx], ebp
mov ebp, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [ebx + 4], ebp
mov dword ptr [ebx + 8], ecx
mov ecx, eax
call dword ptr [edx + 038h]
jmp short loc_50f720
loc_50f6de:
movzx edx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
fld dword ptr [esi + 01A4h]
fld dword ptr [esi + 01A0h]
imul edx, edx, 0190h
fld dword ptr [edi]
mov eax, dword ptr [edx + _ZN6CWorld7PlayersE]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_50f717
fstp dword ptr [ecx + 030h]
mov ecx, dword ptr [eax + 014h]
fstp dword ptr [ecx + 034h]
mov edx, dword ptr [eax + 014h]
fstp dword ptr [edx + 038h]
jmp short loc_50f720
loc_50f717:
fstp dword ptr [eax + 4]
fstp dword ptr [eax + 8]
fstp dword ptr [eax + 0Ch]
loc_50f720:
fld dword ptr [edi]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_863194]
fnstsw ax
test ah, 041h
jne short loc_50f763
fld dword ptr [edi]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_50f740:
fsub dword ptr ds:[fOne]
fld dword ptr ds:[unk_858b38]
fmul st(0), st(1)
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_863194]
fnstsw ax
test ah, 041h
je short loc_50f740
fstp dword ptr [edi]
loc_50f763:
fld dword ptr [edi]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_50f7a3
fld dword ptr [edi]
loc_50f780:
fadd dword ptr ds:[fOne]
fld dword ptr ds:[unk_858b38]
fmul st(0), st(1)
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jnp short loc_50f780
fstp dword ptr [edi]
loc_50f7a3:
fld dword ptr [esi + 01A0h]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_863194]
fnstsw ax
test ah, 041h
jne short loc_50f7f7
fld dword ptr [esi + 01A0h]
jmp short loc_50f7d0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_50f7d0:
fsub dword ptr ds:[fOne]
fld dword ptr ds:[unk_858b38]
fmul st(0), st(1)
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_863194]
fnstsw ax
test ah, 041h
je short loc_50f7d0
fstp dword ptr [esi + 01A0h]
loc_50f7f7:
fld dword ptr [esi + 01A0h]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_50f847
fld dword ptr [esi + 01A0h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_50f820:
fadd dword ptr ds:[fOne]
fld dword ptr ds:[unk_858b38]
fmul st(0), st(1)
fadd dword ptr ds:[unk_858b34]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jnp short loc_50f820
fstp dword ptr [esi + 01A0h]
loc_50f847:
mov ecx, esi
call near ptr sub_509ce0
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 024h], 0
je short loc_50f866
cmp word ptr [eax + 054h], 0
je short loc_50f8b2
loc_50f866:
mov al, byte ptr ds:[gbBigWhiteDebugLightSwitchedOn]
test al, al
je short loc_50f8b2
push 0
push 0
push 03F800000h
mov eax, dword ptr ds:[gpShadowExplosionTex]
push 0
push 0447A0000h
push 080h
push 080h
push 080h
push 080h
push 0C1400000h
push 0
push 0
push 041400000h
push edi
push eax
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
loc_50f8b2:
mov al, byte ptr ds:[_ZN4CHud19m_Wants_To_Draw_HudE]
test al, al
je near ptr loc_50f957
fld dword ptr [esi + 01A4h]
sub esp, 018h
fstp qword ptr [esp + 010h]
lea ecx, [esp + 048h]
fld dword ptr [esi + 01A0h]
fstp qword ptr [esp + 8]
fld dword ptr [edi]
fstp qword ptr [esp]
push offset aCamx0_3fCamy0_
push ecx
call near ptr sprintf
fld dword ptr [esi + 0198h]
add esp, 8
fstp qword ptr [esp + 010h]
lea ebx, [esi + 0190h]
fld dword ptr [esi + 0194h]
lea edx, [esp + 048h]
fstp qword ptr [esp + 8]
fld dword ptr [ebx]
fstp qword ptr [esp]
push offset aFrontx0_3fFron
push edx
call near ptr sprintf
fld dword ptr [esi + 01A4h]
fadd dword ptr [esi + 0198h]
add esp, 8
lea eax, [esp + 048h]
fstp qword ptr [esp + 010h]
fld dword ptr [esi + 01A0h]
fadd dword ptr [esi + 0194h]
fstp qword ptr [esp + 8]
fld dword ptr [ebx]
fadd dword ptr [edi]
fstp qword ptr [esp]
push offset aLookat0_3fLook
push eax
call near ptr sprintf
add esp, 020h
loc_50f957:
pop edi
pop esi
pop ebp
pop ebx
mov esp, ebp
pop ebp
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
