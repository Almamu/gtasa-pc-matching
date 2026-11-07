.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CCamera__GetZoomFactor:near
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN6CRadar18ClearBlipForEntityE9eBlipTypei:near
extern _ZN6CStats12GetStatValueEt:near
extern _ZN6CStats13IncrementStatEtf:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld6RemoveEP7CEntity:near
extern _ZN8CGarages14TriggerMessageEPcsts:near
extern _ZN8CPickups8aPickUpsE:byte
extern __ftol2:near
extern aSn_all:byte
extern aSn_one:byte
extern g_blendDist_:byte
extern unk_858c48:byte
extern unk_85991c:byte
extern unk_9788d2:byte
extern unk_9788da:byte
extern unk_97d652:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
extern unk_b7ce50:byte
public _ZN8CPickups12PictureTakenEv
public loc_456a90
public loc_456aa8
public loc_456aad
public loc_456bbf
public loc_456bd8
public loc_456c3e
public loc_456c45
public loc_456ce6
public loc_456d1e
.text segment byte public use32 'CODE'
_ZN8CPickups12PictureTakenEv:
sub esp, 030h
push ebp
push esi
push edi
or edi, 0FFFFFFFFh
mov dword ptr [esp + 010h], 0497423FEh
xor ebp, ebp
mov esi, offset unk_9788d2
jmp short loc_456a90
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_456a90:
cmp byte ptr [esi + 0Ah], 014h
jne near ptr loc_456bd8
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_456aa8
add eax, 030h
jmp short loc_456aad
loc_456aa8:
mov eax, offset unk_b6f02c
loc_456aad:
movsx ecx, word ptr [esi - 2]
movsx edx, word ptr [esi]
mov dword ptr [esp + 0Ch], ecx
movsx ecx, word ptr [esi + 2]
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 0Ch]
mov dword ptr [esp + 0Ch], ecx
mov ecx, offset TheCamera
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 038h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 024h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 038h]
fsub dword ptr [eax + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 0Ch]
call near ptr CCamera__GetZoomFactor
fdivr dword ptr ds:[unk_85991c]
fmul dword ptr ds:[g_blendDist_]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_456bd8
movsx edx, word ptr [esi - 2]
movsx eax, word ptr [esi]
movsx ecx, word ptr [esi + 2]
mov dword ptr [esp + 014h], edx
push offset unk_b6fa74
push 03E4CCCCDh
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], eax
lea edx, [esp + 020h]
push edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 024h]
fild dword ptr [esp + 020h]
mov dword ptr [esp + 020h], ecx
mov ecx, offset TheCamera
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 028h]
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 02Ch]
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_456bbf
mov al, byte ptr ds:[unk_b6f998]
test al, al
je short loc_456bd8
push offset unk_b6fabc
push 03E4CCCCDh
lea eax, [esp + 020h]
push eax
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je short loc_456bd8
loc_456bbf:
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_456bd8
mov ecx, dword ptr [esp + 0Ch]
mov edi, ebp
mov dword ptr [esp + 010h], ecx
loc_456bd8:
add esi, 020h
inc ebp
cmp esi, offset unk_97d652
jl near ptr loc_456a90
test edi, edi
jl near ptr loc_456d1e
shl edi, 5
add edi, offset _ZN8CPickups8aPickUpsE
mov esi, edi
mov eax, esi
sub eax, offset _ZN8CPickups8aPickUpsE
sar eax, 5
mov edx, eax
shl edx, 5
movzx ecx, word ptr [edx + unk_9788da]
shl ecx, 010h
or ecx, eax
push ecx
push 7
call near ptr _ZN6CRadar18ClearBlipForEntityE9eBlipTypei
mov eax, dword ptr [esi + 4]
add esp, 8
test eax, eax
je short loc_456c45
push eax
call near ptr _ZN6CWorld6RemoveEP7CEntity
mov ecx, dword ptr [esi + 4]
add esp, 4
test ecx, ecx
je short loc_456c3e
mov edx, dword ptr [ecx]
push 1
call dword ptr [edx]
loc_456c3e:
mov dword ptr [esi + 4], 0
loc_456c45:
mov al, byte ptr [esi + 01Dh]
mov edi, dword ptr ds:[unk_b7ce50]
push 03F800000h
push 0
or al, 1
add edi, 064h
push 0Dh
mov ecx, offset AudioEngine
mov byte ptr [esi + 01Ch], 0
mov byte ptr [esi + 01Dh], al
mov dword ptr ds:[unk_b7ce50], edi
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
push 03F800000h
push 0E7h
call near ptr _ZN6CStats13IncrementStatEtf
push 0E7h
call near ptr _ZN6CStats12GetStatValueEt
fstp dword ptr [esp + 020h]
push 0E8h
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr [esp + 024h]
add esp, 010h
fnstsw ax
test ah, 044h
jp short loc_456ce6
push -1
push 01388h
push -1
push offset aSn_all
call near ptr _ZN8CGarages14TriggerMessageEPcsts
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
mov ecx, dword ptr [eax + unk_b7ce50]
add esp, 010h
lea eax, [eax + unk_b7ce50]
pop edi
add ecx, 0186A0h
pop esi
mov dword ptr [eax], ecx
pop ebp
add esp, 030h
ret
loc_456ce6:
push 0E8h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
push eax
push 01388h
push 0E7h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
push eax
push offset aSn_one
call near ptr _ZN8CGarages14TriggerMessageEPcsts
add esp, 010h
loc_456d1e:
pop edi
pop esi
pop ebp
add esp, 030h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
