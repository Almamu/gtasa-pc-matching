.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_668fe0:near
extern sub_669090:near
extern sub_66e150:near
public _ZN28CTaskComplexFollowPointRoute17CreateNextSubTaskEP4CPed
public loc_671642
public loc_671648
public loc_671672
public loc_671696
public loc_6716ba
public loc_6716f1
public loc_671713
.text segment byte public use32 'CODE'
_ZN28CTaskComplexFollowPointRoute17CreateNextSubTaskEP4CPed:
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0516h
jne short loc_671648
loc_671642:
xor eax, eax
pop esi
ret 4
loc_671648:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 02C0h
jne short loc_671672
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
jne short loc_671642
mov edx, dword ptr [esi]
push eax
mov ecx, esi
call dword ptr [edx + 024h]
pop esi
ret 4
loc_671672:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0C8h
jne short loc_671696
mov ecx, dword ptr [esp + 8]
push ecx
push 0516h
mov ecx, esi
call near ptr sub_669090
pop esi
ret 4
loc_671696:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
jne short loc_6716ba
mov eax, dword ptr [esp + 8]
push eax
push 0516h
mov ecx, esi
call near ptr sub_669090
pop esi
ret 4
loc_6716ba:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0384h
jne short loc_6716f1
mov eax, dword ptr [esi + 024h]
mov ecx, dword ptr [esi + 020h]
mov edx, dword ptr [ecx]
inc eax
cmp eax, edx
jne short loc_6716f1
test byte ptr [esi + 028h], 4
jne short loc_6716f1
mov edx, dword ptr [esp + 8]
push edx
push 0516h
mov ecx, esi
call near ptr sub_669090
pop esi
ret 4
loc_6716f1:
mov edx, dword ptr [esi + 024h]
inc edx
push edi
mov ecx, esi
mov dword ptr [esi + 024h], edx
call near ptr sub_668fe0
test byte ptr [esi + 028h], 8
mov edi, dword ptr [esp + 0Ch]
je short loc_671713
push eax
push edi
mov ecx, esi
call near ptr sub_66e150
loc_671713:
push edi
push eax
mov ecx, esi
call near ptr sub_669090
pop edi
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
