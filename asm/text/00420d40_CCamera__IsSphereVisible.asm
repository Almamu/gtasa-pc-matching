.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
public CCamera__IsSphereVisible
public loc_420d67
public loc_420d87
.text segment byte public use32 'CODE'
CCamera__IsSphereVisible:
push ebx
mov ebx, dword ptr [esp + 8]
push esi
push edi
mov edi, dword ptr [esp + 014h]
mov esi, ecx
lea eax, [esi + 0A4Ch]
push eax
push edi
push ebx
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je short loc_420d67
pop edi
pop esi
mov al, 1
pop ebx
ret 8
loc_420d67:
mov al, byte ptr [esi + 0970h]
test al, al
je short loc_420d87
lea ecx, [esi + 0A94h]
push ecx
push edi
push ebx
mov ecx, esi
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
pop edi
pop esi
pop ebx
ret 8
loc_420d87:
pop edi
pop esi
xor al, al
pop ebx
ret 8
db 090h
.text ends
end
