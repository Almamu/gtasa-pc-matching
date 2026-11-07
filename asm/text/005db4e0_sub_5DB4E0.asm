.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public _sub_5DB4E0
public loc_5db522
public loc_5db528
.text segment byte public use32 'CODE'
_sub_5DB4E0:
push ecx
mov ecx, dword ptr [eax + 030h]
push esi
push edi
push offset unk_b6fa74
mov edi, ecx
lea esi, [eax + 024h]
push edi
mov dword ptr [esp + 010h], ecx
push esi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_5db522
mov al, byte ptr ds:[unk_b6f998]
test al, al
je short loc_5db528
push offset unk_b6fabc
push edi
push esi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je short loc_5db528
loc_5db522:
pop edi
mov al, 1
pop esi
pop ecx
ret
loc_5db528:
pop edi
xor al, al
pop esi
pop ecx
ret
db 090h,090h
.text ends
end
