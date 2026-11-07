.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern aTasksmartfleepo:byte
extern dummy_669D30:near
extern g_ikChainMan:byte
extern random:near
extern sub_65be40:near
extern sub_65be80:near
public _ZN26CTaskComplexSmartFleePoint14ControlSubTaskEP4CPed
public loc_65c21e
public loc_65c251
public loc_65c26c
public loc_65c26f
public loc_65c2c3
public loc_65c2cb
public loc_65c2ec
public loc_65c2f9
public loc_65c346
public loc_65c390
public loc_65c3b3
.text segment byte public use32 'CODE'
_ZN26CTaskComplexSmartFleePoint14ControlSubTaskEP4CPed:
push esi
mov esi, ecx
push edi
mov edi, dword ptr [esi + 8]
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 010h]
cmp eax, 0390h
jne near ptr loc_65c390
mov al, byte ptr [esi + 024h]
test al, al
push ebx
mov ebx, dword ptr [esp + 010h]
je short loc_65c21e
push 0
push 0
push 0
push 03DCCCCCDh
push 0
push 015Bh
mov ecx, ebx
call near ptr _ZN4CPed3SayEtjfhhh
loc_65c21e:
mov ecx, dword ptr [esi + 030h]
push ebp
mov ebp, dword ptr [esi + 8]
mov dword ptr [ebp + 0Ch], ecx
mov al, byte ptr [esi + 041h]
test al, al
mov al, byte ptr [esi + 03Ch]
je near ptr loc_65c2cb
test al, al
mov byte ptr [esi + 041h], 0
je short loc_65c251
mov eax, dword ptr [esi + 028h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], edx
mov dword ptr [esi + 038h], eax
mov byte ptr [esi + 03Ch], 1
loc_65c251:
push ebx
mov ecx, esi
call near ptr sub_65be40
cmp byte ptr [esi + 040h], al
je short loc_65c26c
mov byte ptr [esi + 040h], al
movzx eax, al
push eax
mov ecx, ebp
call near ptr dummy_669D30
loc_65c26c:
mov edi, dword ptr [esi + 8]
loc_65c26f:
cmp dword ptr [esi + 030h], 6
pop ebp
jne short loc_65c2c3
push ebx
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_65c2c3
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 5
jg short loc_65c2c3
push 0
push 3
push 01F4h
push 03E800000h
push 0
add esi, 018h
push esi
push -1
push 07D0h
push 0
push ebx
push offset aTasksmartfleepo
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_65c2c3:
pop ebx
mov eax, edi
pop edi
pop esi
ret 4
loc_65c2cb:
test al, al
je short loc_65c2ec
lea ecx, [esi + 034h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_65c2ec
push ebx
push 0CBh
mov ecx, esi
call near ptr sub_65be80
mov edi, eax
jmp short loc_65c26f
loc_65c2ec:
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_65c2f9
lea eax, [ebx + 4]
loc_65c2f9:
fld dword ptr [esi + 018h]
fsub dword ptr [eax]
fld dword ptr [esi + 01Ch]
fsub dword ptr [eax + 4]
fld dword ptr [esi + 020h]
fsub dword ptr [eax + 8]
fld dword ptr [esi + 02Ch]
fld st(0)
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr [esp + 014h]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_65c26c
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_65c346
lea eax, [ebx + 4]
loc_65c346:
fld dword ptr [esi + 0Ch]
fsub dword ptr [eax]
fld dword ptr [esi + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esi + 014h]
fsub dword ptr [eax + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr [esp + 014h]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_65c26f
push ebx
push 0CBh
mov ecx, esi
call near ptr sub_65be80
mov edi, eax
jmp near ptr loc_65c26f
loc_65c390:
mov edi, dword ptr [esp + 0Ch]
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_65c3b3
push 0FAh
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_65c3b3:
mov eax, dword ptr [esi + 8]
pop edi
pop esi
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
