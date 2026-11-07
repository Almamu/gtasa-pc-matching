.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN18CPtrListSingleLink3AddEPv:near
extern _ZN6CWorld11ms_aSectorsE:byte
extern _ZN6CWorld15ms_aLodPtrListsE:byte
extern _ZN6CWorld17ms_aRepeatSectorsE:byte
extern __ftol2:near
extern _floor:near
extern sub_533670:near
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_858b48:byte
extern unk_858b4c:byte
extern unk_859a90:byte
extern unk_859a94:byte
extern unk_b7d0bc:byte
extern unk_b992bc:byte
extern unk_b992c0:byte
public _ZN7CEntity3AddERK5CRect
public loc_534815
public loc_53482e
public loc_534847
public loc_534860
public loc_5348e5
public loc_5348f4
public loc_534906
public loc_53491e
public loc_5349b0
public loc_5349c2
public loc_5349db
public loc_5349ef
public loc_534a03
public loc_534a1a
public loc_534a35
public loc_534a50
public loc_534a6b
public loc_534a7f
public loc_534a93
public loc_534a9f
public loc_534aa7
public loc_534ab8
public loc_534ac1
public loc_534acc
.text segment byte public use32 'CODE'
_ZN7CEntity3AddERK5CRect:
sub esp, 018h
mov eax, dword ptr [esp + 01Ch]
push ebx
push ebp
mov ebp, ecx
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
mov ecx, dword ptr [eax + 8]
fcomp dword ptr ds:[unk_859a90]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 0Ch]
push esi
fnstsw ax
push edi
mov dword ptr [esp + 014h], ebp
test ah, 5
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jp short loc_534815
mov dword ptr [esp + 018h], 0C53B8000h
loc_534815:
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_859a94]
fnstsw ax
test ah, 1
jne short loc_53482e
mov dword ptr [esp + 020h], 0453B7000h
loc_53482e:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[unk_859a90]
fnstsw ax
test ah, 5
jp short loc_534847
mov dword ptr [esp + 024h], 0C53B8000h
loc_534847:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[unk_859a94]
fnstsw ax
test ah, 041h
jne short loc_534860
mov dword ptr [esp + 01Ch], 0453B7000h
loc_534860:
mov eax, dword ptr [ebp + 01Ch]
fld dword ptr [esp + 018h]
test ah, 1
je near ptr loc_53491e
fmul dword ptr ds:[unk_858b4c]
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b4c]
mov ebx, eax
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b4c]
mov dword ptr [esp + 02Ch], eax
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b4c]
mov esi, eax
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
cmp eax, esi
db 0Fh,08Fh,0F1h,01h,00h,00h ; jg 0x534ac1
mov ecx, eax
imul ecx, ecx, 01Eh
add ecx, ebx
sub esi, eax
inc esi
lea ebp, [ecx*4 + _ZN6CWorld15ms_aLodPtrListsE]
mov dword ptr [esp + 010h], esi
loc_5348e5:
mov eax, dword ptr [esp + 02Ch]
cmp ebx, eax
jg short loc_534906
mov esi, eax
sub esi, ebx
mov edi, ebp
inc esi
loc_5348f4:
mov edx, dword ptr [esp + 014h]
push edx
mov ecx, edi
call near ptr _ZN18CPtrListSingleLink3AddEPv
add edi, 4
dec esi
jne short loc_5348f4
loc_534906:
mov eax, dword ptr [esp + 010h]
add ebp, 078h
dec eax
mov dword ptr [esp + 010h], eax
jne short loc_5348e5
pop edi
pop esi
pop ebp
pop ebx
add esp, 018h
ret 4
loc_53491e:
fmul dword ptr ds:[unk_858b38]
sub esp, 8
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
call near ptr __ftol2
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b38]
mov dword ptr [esp + 034h], eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
call near ptr __ftol2
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b38]
mov edi, eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b38]
mov dword ptr [esp + 018h], eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
cmp edi, eax
mov dword ptr [esp + 014h], eax
db 0Fh,08Fh,017h,01h,00h,00h ; jg 0x534ac1
mov ebx, dword ptr [esp + 02Ch]
mov edi, edi
loc_5349b0:
mov esi, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 010h]
mov edx, esi
cmp edx, ecx
db 0Fh,08Fh,0F6h,00h,00h,00h ; jg 0x534ab8
loc_5349c2:
xor eax, eax
mov al, byte ptr [ebp + 036h]
and eax, 7
dec eax
cmp eax, 4
db 0Fh,087h,0CBh,00h,00h,00h ; ja 0x534a9f
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x534acc]
dd offset loc_534acc
loc_5349db:
xor ecx, ecx
test esi, esi
setle cl
dec ecx
and ecx, esi
cmp ecx, 077h
jl short loc_5349ef
mov ecx, 077h
loc_5349ef:
xor eax, eax
test edi, edi
setle al
dec eax
and eax, edi
cmp eax, 077h
jl short loc_534a03
mov eax, 077h
loc_534a03:
imul eax, eax, 078h
add eax, ecx
push ebp
lea ecx, [eax*8 + _ZN6CWorld11ms_aSectorsE]
call near ptr _ZN18CPtrListSingleLink3AddEPv
jmp near ptr loc_534aa7
loc_534a1a:
mov eax, edi
and eax, 0Fh
mov edx, esi
shl eax, 4
and edx, 0Fh
add eax, edx
lea ebx, [eax + eax*2]
lea ebx, [ebx*4 + _ZN6CWorld17ms_aRepeatSectorsE]
jmp short loc_534a9f
loc_534a35:
mov eax, edi
and eax, 0Fh
mov ecx, esi
shl eax, 4
and ecx, 0Fh
add eax, ecx
lea ebx, [eax + eax*2]
lea ebx, [ebx*4 + unk_b992bc]
jmp short loc_534a9f
loc_534a50:
mov eax, edi
and eax, 0Fh
mov edx, esi
shl eax, 4
and edx, 0Fh
add eax, edx
lea ebx, [eax + eax*2]
lea ebx, [ebx*4 + unk_b992c0]
jmp short loc_534a9f
loc_534a6b:
xor ecx, ecx
test esi, esi
setle cl
dec ecx
and ecx, esi
cmp ecx, 077h
jl short loc_534a7f
mov ecx, 077h
loc_534a7f:
xor eax, eax
test edi, edi
setle al
dec eax
and eax, edi
cmp eax, 077h
jl short loc_534a93
mov eax, 077h
loc_534a93:
imul eax, eax, 078h
add eax, ecx
lea ebx, [eax*8 + unk_b7d0bc]
loc_534a9f:
push ebp
mov ecx, ebx
call near ptr sub_533670
loc_534aa7:
mov eax, dword ptr [esp + 010h]
inc esi
cmp esi, eax
db 0Fh,08Eh,0Eh,0FFh,0FFh,0FFh ; jle 0x5349c2
mov eax, dword ptr [esp + 014h]
loc_534ab8:
inc edi
cmp edi, eax
db 0Fh,08Eh,0EFh,0FEh,0FFh,0FFh ; jle 0x5349b0
loc_534ac1:
pop edi
pop esi
pop ebp
pop ebx
add esp, 018h
ret 4
nop
loc_534acc:
dd offset loc_5349db
dd offset loc_534a1a
dd offset loc_534a35
dd offset loc_534a50
dd offset loc_534a6b
.text ends
end
