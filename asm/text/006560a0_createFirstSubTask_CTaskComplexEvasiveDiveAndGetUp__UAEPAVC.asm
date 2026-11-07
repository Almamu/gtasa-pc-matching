.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi:near
public _ZN31CTaskComplexEvasiveDiveAndGetUp18CreateFirstSubTaskEP4CPed
public loc_6560b7
.text segment byte public use32 'CODE'
_ZN31CTaskComplexEvasiveDiveAndGetUp18CreateFirstSubTaskEP4CPed:
mov al, byte ptr [ecx + 020h]
test al, al
mov dword ptr [esp + 4], 0386h
jne short loc_6560b7
mov dword ptr [esp + 4], 01F7h
loc_6560b7:
jmp near ptr _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi
db 090h,090h,090h,090h
.text ends
end
