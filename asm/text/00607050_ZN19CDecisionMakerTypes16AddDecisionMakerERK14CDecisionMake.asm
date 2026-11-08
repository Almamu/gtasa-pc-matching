.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CDecision4FromERKS_:near
extern _ZN19CDecisionMakerTypes7m_typesE:byte
extern unk_c0b01c:byte
public _ZN19CDecisionMakerTypes16AddDecisionMakerERK14CDecisionMakerhhi
public loc_60706f
public loc_607076
public loc_607080
public loc_607096
public loc_6070c0
public loc_6070da
.text segment byte public use32 'CODE'
_ZN19CDecisionMakerTypes16AddDecisionMakerERK14CDecisionMakerhhi:
push ecx
mov dl, byte ptr [esp + 010h]
push ebx
push esi
or eax, 0FFFFFFFFh
test dl, dl
push edi
mov dword ptr [esp + 0Ch], ecx
je short loc_60706f
mov edx, 0Fh
mov esi, 014h
jmp short loc_607076
loc_60706f:
xor edx, edx
mov esi, 0Fh
loc_607076:
movzx edi, dx
movzx edx, si
cmp edi, edx
jge short loc_6070da
loc_607080:
mov bl, byte ptr [edi + unk_c0b01c]
test bl, bl
je short loc_607096
inc edi
cmp edi, edx
jl short loc_607080
pop edi
pop esi
pop ebx
pop ecx
ret 0Ch
loc_607096:
mov al, byte ptr [esp + 018h]
mov ebx, dword ptr [esp + 014h]
mov edx, edi
imul edx, edx, 099Ch
lea esi, [edx + ecx*1 + 4]
push ebp
mov byte ptr [edi + unk_c0b01c], 1
mov byte ptr [edi + _ZN19CDecisionMakerTypes7m_typesE], al
sub ebx, esi
mov ebp, 029h
nop
loc_6070c0:
lea eax, [ebx + esi*1]
push eax
mov ecx, esi
call near ptr _ZN9CDecision4FromERKS_
add esi, 03Ch
dec ebp
jne short loc_6070c0
mov eax, dword ptr [esp + 010h]
inc dword ptr [eax]
mov eax, edi
pop ebp
loc_6070da:
pop edi
pop esi
pop ebx
pop ecx
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
