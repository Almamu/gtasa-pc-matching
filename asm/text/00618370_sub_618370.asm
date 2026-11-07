.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern ClumpOffset:byte
extern fZero:byte
extern sub_617ca0:near
public sub_618370
public loc_618401
public loc_618464
public loc_6184a3
.text segment byte public use32 'CODE'
sub_618370:
mov edx, dword ptr [esp + 0Ch]
push ebx
push ebp
push esi
mov esi, ecx
mov dword ptr [esi + 8], edx
mov eax, dword ptr [edx + 018h]
mov ecx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [eax + ecx*1]
mov ebx, dword ptr [ecx + 010h]
mov cl, byte ptr [ebx]
test cl, 020h
push edi
lea edi, [esi + 8]
jne near ptr loc_6184a3
test cl, cl
jns near ptr loc_6184a3
test dword ptr [edx + 0474h], 020000000h
je near ptr loc_6184a3
push eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov ebp, dword ptr [esp + 024h]
push ebp
push eax
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
lea edx, [eax + eax*2]
mov ecx, dword ptr [ebx + edx*8 + 010h]
fld dword ptr [ecx + 010h]
add esp, 0Ch
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_618401
fld dword ptr [ecx + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_618401
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6184a3
loc_618401:
mov ecx, dword ptr [edi]
push edi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [esp + 030h]
mov edi, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
push ebx
mov ebx, dword ptr [esp + 028h]
push eax
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], ebx
mov dword ptr [ecx + 4], edi
mov dword ptr [ecx + 8], edx
push ebp
mov ecx, esi
mov dword ptr [esi + 010h], 0
call near ptr sub_617ca0
mov ecx, dword ptr [esp + 02Ch]
lea eax, [esi + 020h]
mov dword ptr [eax], ebx
mov dword ptr [eax + 4], edi
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esp + 034h]
test ecx, ecx
lea eax, [esi + 030h]
mov dword ptr [esi + 018h], 0
mov word ptr [esi + 01Ch], bp
mov dword ptr [eax], ecx
je short loc_618464
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_618464:
mov edx, dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esi + 034h], edx
mov edx, dword ptr [esp + 040h]
lea eax, [esi + 038h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [eax + 8], ecx
mov cl, byte ptr [esp + 018h]
mov dword ptr [esi + 044h], edx
mov dl, byte ptr [esp + 04Ch]
mov al, 1
mov byte ptr [esi + 054h], al
mov byte ptr [esi + 055h], cl
mov byte ptr [esi + 056h], dl
pop edi
pop esi
pop ebp
pop ebx
ret 03Ch
loc_6184a3:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
ret 03Ch
db 090h,090h,090h,090h
.text ends
end
