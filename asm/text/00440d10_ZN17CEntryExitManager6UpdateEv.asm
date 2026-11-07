.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern CQuadTreeNode___unkFunc:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN10C3dMarkers15PlaceMarkerConeEjR7CVectorfhhhhtfsh:near
extern _ZN10CEntryExit17TransitionStartedEP4CPed:near
extern _ZN10CEntryExit18TransitionFinishedEP4CPed:near
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN12CCutsceneMgr21ms_cutsceneProcessingE:byte
extern _ZN13CQuadTreeNode14GetAllMatchingERK5CRectR18CPtrListSingleLink:near
extern _ZN17CEntryExitManager11mp_QuadTreeE:byte
extern _ZN17CEntryExitManager12ms_bDisabledE:byte
extern _ZN17CEntryExitManager17ms_exitEnterStateE:byte
extern _ZN18CPtrListSingleLink5FlushEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CClock16GetIsTimeInRangeEhh:near
extern _ZN7CReplay4ModeE:byte
extern _eh_handler_440d10:near
extern fOne:byte
extern sub_43e460:near
extern unk_858b8c:byte
extern unk_858ca4:byte
extern unk_859600:byte
extern unk_96a7d4:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f998:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public _ZN17CEntryExitManager6UpdateEv
public loc_440d68
public loc_440d6d
public loc_440dab
public loc_440db0
public loc_440e10
public loc_440e37
public loc_440e47
public loc_440eb9
public loc_440eeb
public loc_440ef0
public loc_440f56
public loc_440f61
public loc_440f72
public loc_440faf
public loc_440fd8
public loc_440fdd
public loc_440fe9
public loc_440fec
public loc_441027
public loc_441055
public loc_441060
public loc_441077
public loc_441088
public loc_44109b
.text segment byte public use32 'CODE'
_ZN17CEntryExitManager6UpdateEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_440d10
push eax
mov al, byte ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneProcessingE]
mov dword ptr fs:[0], esp
sub esp, 028h
push ebx
push ebp
push esi
xor ebx, ebx
test al, al
push edi
jne short loc_440d68
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 010Eh], bx
jne short loc_440d68
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
jne short loc_440d68
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je short loc_440d68
mov al, byte ptr ds:[_ZN17CEntryExitManager12ms_bDisabledE]
test al, al
mov byte ptr [esp + 013h], bl
je short loc_440d6d
loc_440d68:
mov byte ptr [esp + 013h], 1
loc_440d6d:
cmp dword ptr ds:[_ZN17CEntryExitManager17ms_exitEnterStateE], ebx
jne near ptr loc_440f72
mov dword ptr [esp + 014h], ebx
fld dword ptr ds:[unk_b6f9b0]
fmul dword ptr ds:[unk_858ca4]
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
fld dword ptr ds:[unk_b6f9ac]
fmul dword ptr ds:[unk_858ca4]
mov dword ptr [esp + 040h], ebx
fstp dword ptr [esp + 028h]
je short loc_440dab
add eax, 030h
jmp short loc_440db0
loc_440dab:
mov eax, offset unk_b6f02c
loc_440db0:
fadd dword ptr [eax + 4]
lea ecx, [esp + 028h]
fld dword ptr [esp + 028h]
fadd dword ptr [eax]
lea eax, [esp + 014h]
fld dword ptr ds:[unk_858ca4]
push eax
push ecx
mov ecx, dword ptr ds:[_ZN17CEntryExitManager11mp_QuadTreeE]
fsubr st(0), st(1)
fstp dword ptr [esp + 030h]
fld st(1)
fsub dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 03Ch]
fadd dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 038h]
fadd dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 034h]
call near ptr _ZN13CQuadTreeNode14GetAllMatchingERK5CRectR18CPtrListSingleLink
mov eax, dword ptr [esp + 014h]
cmp eax, ebx
mov edi, eax
je near ptr loc_440f61
jmp short loc_440e10
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_440e10:
mov esi, dword ptr [edi]
test byte ptr [esi + 031h], 040h
je near ptr loc_440f56
mov eax, dword ptr [esi + 038h]
cmp eax, ebx
je short loc_440e37
movzx edx, byte ptr [esi + 032h]
cmp edx, dword ptr ds:[_ZN5CGame8currAreaE]
je short loc_440e47
cmp eax, ebx
jne near ptr loc_440f56
loc_440e37:
movzx eax, byte ptr [esi + 032h]
cmp eax, dword ptr ds:[_ZN5CGame8currAreaE]
je near ptr loc_440f56
loc_440e47:
fld dword ptr [esi + 010h]
mov ecx, dword ptr [esi + 018h]
fadd dword ptr [esi + 8]
push offset unk_b6fa74
push 03F800000h
lea edx, [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 02Ch], ecx
push edx
fstp dword ptr [esp + 028h]
mov ecx, offset TheCamera
fld dword ptr [esi + 014h]
fadd dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 02Ch]
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_440eb9
mov al, byte ptr ds:[unk_b6f998]
test al, al
je near ptr loc_440f56
push offset unk_b6fabc
push 03F800000h
lea eax, [esp + 024h]
push eax
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je near ptr loc_440f56
loc_440eb9:
mov al, byte ptr [esp + 013h]
test al, al
jne near ptr loc_440f56
xor ecx, ecx
mov cl, byte ptr [esi + 035h]
xor edx, edx
mov dl, byte ptr [esi + 034h]
push ecx
push edx
call near ptr _ZN6CClock16GetIsTimeInRangeEhh
add esp, 8
test al, al
je short loc_440f56
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
je short loc_440eeb
add eax, 030h
jmp short loc_440ef0
loc_440eeb:
mov eax, offset unk_b6f02c
loc_440ef0:
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_859600]
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_440f56
fld dword ptr [esp + 024h]
push ebx
fadd dword ptr ds:[fOne]
push 5
push 03F800000h
push 0400h
push 0FFh
fstp dword ptr [esp + 038h]
push ebx
push 0FFh
push 0FFh
push 040000000h
lea eax, [esp + 040h]
push eax
push esi
call near ptr _ZN10C3dMarkers15PlaceMarkerConeEjR7CVectorfhhhhtfsh
add esp, 02Ch
loc_440f56:
mov edi, dword ptr [edi + 4]
cmp edi, ebx
jne near ptr loc_440e10
loc_440f61:
lea ecx, [esp + 014h]
mov dword ptr [esp + 040h], 0FFFFFFFFh
call near ptr _ZN18CPtrListSingleLink5FlushEv
loc_440f72:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr ds:[unk_96a7d4]
add esp, 4
cmp ecx, ebx
mov ebp, eax
je short loc_440faf
push ebp
call near ptr _ZN10CEntryExit18TransitionFinishedEP4CPed
test al, al
je near ptr loc_441088
mov dword ptr ds:[unk_96a7d4], ebx
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 034h
ret
loc_440faf:
mov dword ptr [esp + 018h], ebx
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
mov dword ptr [esp + 040h], 1
je short loc_440fdd
mov eax, dword ptr [ebp + 058Ch]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_440fd8
lea eax, [ecx + 030h]
jmp short loc_440fec
loc_440fd8:
add eax, 4
jmp short loc_440fec
loc_440fdd:
mov eax, dword ptr [ebp + 014h]
cmp eax, ebx
je short loc_440fe9
add eax, 030h
jmp short loc_440fec
loc_440fe9:
lea eax, [ebp + 4]
loc_440fec:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 01Ch], ecx
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr ds:[_ZN17CEntryExitManager11mp_QuadTreeE]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 028h], edx
call near ptr CQuadTreeNode___unkFunc
mov edi, dword ptr [esp + 018h]
xor bl, bl
test edi, edi
je short loc_441060
loc_441027:
mov esi, dword ptr [edi]
lea edx, [esp + 028h]
push edx
mov ecx, esi
call near ptr sub_43e460
test al, al
je short loc_441055
test byte ptr [esi + 031h], 040h
je short loc_441055
mov al, byte ptr [esp + 013h]
test al, al
mov bl, 1
jne short loc_441055
push ebp
mov ecx, esi
call near ptr _ZN10CEntryExit17TransitionStartedEP4CPed
test al, al
jne short loc_44109b
loc_441055:
mov edi, dword ptr [edi + 4]
test edi, edi
jne short loc_441027
test bl, bl
jne short loc_441077
loc_441060:
mov esi, dword ptr ds:[_ZN17CEntryExitManager17ms_exitEnterStateE]
xor eax, eax
cmp esi, 3
setne al
dec eax
and eax, 4
mov dword ptr ds:[_ZN17CEntryExitManager17ms_exitEnterStateE], eax
loc_441077:
lea ecx, [esp + 018h]
mov dword ptr [esp + 040h], 0FFFFFFFFh
call near ptr _ZN18CPtrListSingleLink5FlushEv
loc_441088:
mov ecx, dword ptr [esp + 038h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 034h
ret
loc_44109b:
mov dword ptr ds:[unk_96a7d4], esi
jmp short loc_441077
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
