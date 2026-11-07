.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _sub_61ADF0:near
public CTask_86D594__m1C
public loc_61bcbf
public loc_61bcf9
public loc_61bd34
public loc_61bd6a
.text segment byte public use32 'CODE'
CTask_86D594__m1C:
push esi
mov esi, ecx
test byte ptr [esi + 0Ch], 1
je short loc_61bcbf
mov al, 1
pop esi
ret 4
loc_61bcbf:
mov eax, dword ptr [esi + 8]
test eax, eax
push edi
mov edi, dword ptr [esp + 0Ch]
je short loc_61bd34
mov edx, dword ptr [esi + 014h]
mov ecx, dword ptr [edi + 018h]
xor eax, eax
test edx, edx
sete al
push eax
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
jne short loc_61bd34
mov al, byte ptr [esi + 068h]
test al, al
je short loc_61bcf9
lea ecx, [esi + 060h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
jne short loc_61bd6a
loc_61bcf9:
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je short loc_61bd6a
fld dword ptr [ecx + 020h]
fcomp dword ptr [esi + 058h]
fnstsw ax
test ah, 041h
jne short loc_61bd6a
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp dword ptr [esi + 058h]
fnstsw ax
test ah, 041h
jp short loc_61bd6a
mov edx, dword ptr [esi + 054h]
push edx
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
mov esi, dword ptr [esi + 8]
or byte ptr [esi + 02Eh], 1
pop edi
xor al, al
pop esi
ret 4
loc_61bd34:
push edi
mov ecx, esi
call near ptr _sub_61ADF0
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [eax + 014h]
fld dword ptr [ecx + 010h]
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 054h]
mov edx, dword ptr [eax + 014h]
fld dword ptr [edx + 010h]
mov eax, dword ptr [esi + 05Ch]
fmul dword ptr [esi + 050h]
fstp dword ptr [esi + 058h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 060h], ecx
mov dword ptr [esi + 064h], eax
mov byte ptr [esi + 068h], 1
loc_61bd6a:
pop edi
xor al, al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
