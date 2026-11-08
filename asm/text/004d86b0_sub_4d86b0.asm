.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CAEAudioChannel__UpdateEnvironmentWithSoundType:near
extern _GetUnkAudioBankSlotPointer:near
extern _ZN6CMaths5FloorEf:near
extern __ftol2:near
extern sub_4e0380:near
extern sub_4f0c40:near
extern unk_858c58:byte
public sub_4d86b0
public loc_4d8761
public loc_4d87a6
public loc_4d87af
public loc_4d87d0
public loc_4d87dc
public loc_4d8800
public loc_4d8802
.text segment byte public use32 'CODE'
sub_4d86b0:
push ecx
push esi
push edi
mov edi, dword ptr [esp + 010h]
test di, di
mov esi, ecx
jl near ptr loc_4d8802
mov cx, word ptr [esp + 014h]
movsx eax, di
cmp cx, word ptr [esi + eax*2 + 090h]
mov dword ptr [esp + 8], eax
jae near ptr loc_4d8802
mov ecx, dword ptr [esi + 0D98h]
push ebx
mov ebx, dword ptr [esp + 020h]
push ebp
mov ebp, dword ptr [esp + 020h]
lea edx, [esp + 024h]
push edx
lea eax, [esp + 024h]
push eax
push ebx
push ebp
call near ptr _GetUnkAudioBankSlotPointer
test eax, eax
mov dword ptr [esp + 018h], eax
je near ptr loc_4d8800
mov ecx, dword ptr [esi + 0D98h]
push ebx
push ebp
call near ptr sub_4e0380
mov ecx, dword ptr [esp + 01Ch]
add ecx, edi
cmp cx, 040h
ja near ptr loc_4d8800
movzx edx, cx
mov ecx, dword ptr [esp + 024h]
push ecx
mov ecx, dword ptr [esi + edx*4 + 0E64h]
push eax
mov eax, dword ptr [esp + 020h]
push ebx
lea edi, [esi + edx*4 + 0E64h]
mov edx, dword ptr [esp + 02Ch]
push ebp
push edx
push eax
call near ptr sub_4f0c40
test al, al
je near ptr loc_4d8800
mov ebp, dword ptr [esp + 028h]
test bp, bp
jge short loc_4d8761
xor ebp, ebp
loc_4d8761:
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
mov ebx, dword ptr [esp + 02Ch]
test bl, 8
mov dword ptr [esp + 018h], eax
je short loc_4d87a6
test bp, bp
jle short loc_4d87a6
movsx eax, bp
mov dword ptr [esp + 028h], eax
push ecx
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858c58]
fimul dword ptr [esp + 01Ch]
fstp dword ptr [esp]
call near ptr _ZN6CMaths5FloorEf
add esp, 4
call near ptr __ftol2
mov ebp, eax
mov eax, dword ptr [esp + 018h]
loc_4d87a6:
movsx ecx, bp
cmp ecx, eax
jle short loc_4d87af
mov ebp, eax
loc_4d87af:
mov al, byte ptr [esi + 0DA8h]
test al, al
je short loc_4d87dc
mov edx, ebx
and edx, 0200h
test dx, dx
mov byte ptr [esp + 018h], 1
je short loc_4d87d0
mov byte ptr [esp + 018h], 0
loc_4d87d0:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [edi]
push eax
call near ptr CAEAudioChannel__UpdateEnvironmentWithSoundType
loc_4d87dc:
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx]
push eax
push ebx
push ebp
call dword ptr [edx + 014h]
movzx ecx, word ptr [esp + 01Ch]
add ecx, dword ptr [esp + 010h]
mov word ptr [esi + ecx*2 + 6], bx
mov eax, dword ptr [edi]
movsx edx, bx
mov dword ptr [eax + 028h], edx
loc_4d8800:
pop ebp
pop ebx
loc_4d8802:
pop edi
pop esi
pop ecx
ret 01Ch
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
