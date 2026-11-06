.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CHandShaker7ProcessEf:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern gHandShaker:byte
extern unk_b6ed40:byte
extern unk_b6ed44:byte
extern unk_b6ed48:byte
extern unk_b6ed4c:byte
extern unk_b6ed50:byte
extern unk_b6ed54:byte
extern unk_b6ed64:byte
extern unk_b6ed68:byte
extern unk_b6ed6c:byte
extern unk_b6edb8:byte
extern unk_b6edbc:byte
extern unk_b6edc0:byte
extern unk_b6edc4:byte
extern unk_b6edd4:byte
extern unk_b6edd8:byte
extern unk_b6eddc:byte
extern unk_b6ede0:byte
extern unk_b6ede4:byte
extern unk_b6ede8:byte
extern unk_b6edf8:byte
extern unk_b6edfc:byte
extern unk_b6ee00:byte
extern unk_b6ee4c:byte
extern unk_b6ee50:byte
extern unk_b6ee54:byte
extern unk_b6ee58:byte
extern unk_b6ee68:byte
extern unk_b6ee6c:byte
extern unk_b6ee70:byte
extern unk_b6ee74:byte
extern unk_b6ee78:byte
extern unk_b6ee7c:byte
extern unk_b6ee8c:byte
extern unk_b6ee90:byte
extern unk_b6ee94:byte
extern unk_b6eee0:byte
extern unk_b6eee4:byte
extern unk_b6eee8:byte
extern unk_b6eeec:byte
extern unk_b6eefc:byte
extern unk_b6ef00:byte
extern unk_b6ef04:byte
extern unk_b6ef08:byte
extern unk_b6ef0c:byte
extern unk_b6ef10:byte
extern unk_b6ef20:byte
extern unk_b6ef24:byte
extern unk_b6ef28:byte
extern unk_b6ef74:byte
extern unk_b6ef78:byte
extern unk_b6ef7c:byte
extern unk_b6ef80:byte
extern unk_b6ef90:byte
extern unk_b6ef94:byte
extern unk_b6ef98:byte
extern unk_b6ef9c:byte
extern unk_b6efa0:byte
extern unk_b6efa4:byte
extern unk_b6efb4:byte
extern unk_b6efb8:byte
extern unk_b6efbc:byte
extern unk_b6f008:byte
extern unk_b6f00c:byte
extern unk_b6f010:byte
extern unk_b6f014:byte
extern unk_b70048:byte
public sub_516560
public loc_516971
public loc_516a7a
.text segment byte public use32 'CODE'
sub_516560:
sub esp, 028h
push ebx
push esi
mov esi, ecx
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
lea ebx, [eax + esi*1 + 0174h]
mov al, byte ptr ds:[unk_b70048]
test al, al
push edi
jne near ptr loc_516971
mov dword ptr [esp + 010h], 03CA3D70Ah
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ed40], ecx
mov dword ptr [esp + 014h], 03CA3D70Ah
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ed44], edx
mov dword ptr [esp + 010h], 03951B717h
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ed4c], ecx
mov dword ptr [esp + 018h], 03C23D70Ah
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ed48], eax
mov dword ptr [esp + 014h], 03951B717h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ed50], edx
mov dword ptr [esp + 010h], 03FA66666h
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ed64], ecx
mov dword ptr [esp + 018h], 038D1B717h
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ed54], eax
mov dword ptr [esp + 014h], 03FA66666h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ed68], edx
mov dword ptr [esp + 010h], 03CA3D70Ah
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6edd4], ecx
mov dword ptr [esp + 018h], 03FB33333h
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ed6c], eax
mov dword ptr [esp + 014h], 03CA3D70Ah
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6edd8], edx
mov dword ptr [esp + 010h], 03951B717h
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 03D23D70Ah
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ede0], ecx
mov dword ptr [esp + 014h], 03951B717h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6eddc], eax
mov dword ptr ds:[unk_b6ede4], edx
mov dword ptr [esp + 010h], 03FA66666h
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 038D1B717h
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 014h], 03FA66666h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6edf8], ecx
mov dword ptr [esp + 010h], 03CA3D70Ah
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ede8], eax
mov dword ptr [esp + 018h], 03FB33333h
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6edfc], edx
mov dword ptr [esp + 014h], 03CA3D70Ah
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03C23D70Ah
mov dword ptr ds:[unk_b6ee68], ecx
mov ecx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ee6c], edx
mov dword ptr [esp + 010h], 03951B717h
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ee00], eax
mov dword ptr ds:[unk_b6ee70], ecx
mov dword ptr [esp + 014h], 03951B717h
mov ecx, dword ptr [esp + 014h]
mov eax, 014h
mov dword ptr [esp + 018h], 038D1B717h
mov dword ptr ds:[unk_b6ee74], edx
mov edx, dword ptr [esp + 018h]
mov byte ptr ds:[unk_b70048], 1
mov dword ptr ds:[unk_b6edb8], 03E99999Ah
mov dword ptr ds:[unk_b6edbc], 03F800000h
mov dword ptr ds:[unk_b6edc0], 0Fh
mov dword ptr ds:[unk_b6edc4], 03A83126Fh
mov dword ptr ds:[unk_b6ee4c], 03E99999Ah
mov dword ptr ds:[unk_b6ee50], 03F800000h
mov dword ptr ds:[unk_b6ee54], eax
mov dword ptr ds:[unk_b6ee58], 03A83126Fh
mov dword ptr ds:[unk_b6ee78], ecx
mov dword ptr ds:[unk_b6ee7c], edx
mov dword ptr [esp + 010h], 03FA66666h
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ee8c], ecx
mov dword ptr [esp + 014h], 03FA66666h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ee90], edx
mov dword ptr [esp + 018h], 03FB33333h
mov ecx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ee94], ecx
mov dword ptr [esp + 010h], 03CA3D70Ah
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6eefc], edx
mov dword ptr [esp + 014h], 03CA3D70Ah
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ef00], ecx
mov dword ptr [esp + 018h], 03C23D70Ah
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ef04], edx
mov dword ptr [esp + 010h], 03951B717h
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 03951B717h
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6ef08], ecx
mov dword ptr ds:[unk_b6ef0c], edx
mov dword ptr [esp + 018h], 038D1B717h
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 010h], 03FA66666h
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6ef10], ecx
mov dword ptr ds:[unk_b6ef20], edx
mov dword ptr [esp + 014h], 03FA66666h
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03FB33333h
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ef24], ecx
mov dword ptr ds:[unk_b6ef28], edx
mov dword ptr ds:[unk_b6ef7c], eax
mov dword ptr [esp + 010h], 03CA3D70Ah
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 03CA3D70Ah
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03C23D70Ah
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ef90], eax
mov dword ptr ds:[unk_b6ef94], ecx
mov dword ptr ds:[unk_b6ef98], edx
mov dword ptr [esp + 010h], 03951B717h
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 03951B717h
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 038D1B717h
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6ef9c], eax
mov dword ptr ds:[unk_b6efa0], ecx
mov dword ptr ds:[unk_b6efa4], edx
mov dword ptr [esp + 010h], 03FA66666h
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 03FA66666h
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03FB33333h
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_b6eee0], 03E99999Ah
mov dword ptr ds:[unk_b6eee4], 03F800000h
mov dword ptr ds:[unk_b6eee8], 0Ah
mov dword ptr ds:[unk_b6eeec], 03A03126Fh
mov dword ptr ds:[unk_b6ef74], 03E99999Ah
mov dword ptr ds:[unk_b6ef78], 03F800000h
mov dword ptr ds:[unk_b6ef80], 03B03126Fh
mov dword ptr ds:[unk_b6efb4], eax
mov dword ptr ds:[unk_b6efb8], ecx
mov dword ptr ds:[unk_b6efbc], edx
mov dword ptr ds:[unk_b6f008], 03E99999Ah
mov dword ptr ds:[unk_b6f00c], 03F800000h
mov dword ptr ds:[unk_b6f010], 2
mov dword ptr ds:[unk_b6f014], 03B449BA6h
loc_516971:
mov edi, dword ptr [esi + 0CA0h]
mov eax, dword ptr [esi + 0C90h]
imul edi, edi, 094h
add edi, offset gHandShaker
push eax
mov ecx, edi
call near ptr _ZN11CHandShaker7ProcessEf
add edi, 03Ch
fld dword ptr [edi - 034h]
push edi
fmul dword ptr [esi + 0C90h]
lea esi, [ebx + 0190h]
lea ecx, [esp + 02Ch]
push esi
push ecx
fstp dword ptr [esp + 018h]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov eax, dword ptr [esp + 034h]
mov edx, esi
mov dword ptr [edx], eax
mov ecx, dword ptr [esp + 038h]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [esp + 03Ch]
add esp, 0Ch
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
fsin
lea edi, [ebx + 01B4h]
mov ecx, edi
mov dword ptr [esp + 020h], 0
mov eax, dword ptr [esp + 020h]
push edi
push esi
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 014h]
mov edx, dword ptr [esp + 024h]
fcos
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
lea eax, [esp + 018h]
push eax
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
push esi
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 024h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esi]
mov edx, dword ptr [eax]
fcomp dword ptr ds:[fZero]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
fnstsw ax
add esp, 0Ch
test ah, 044h
jp short loc_516a7a
fld dword ptr [ebx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_516a7a
mov dword ptr [esi], 038D1B717h
mov dword ptr [ebx + 0194h], 038D1B717h
loc_516a7a:
push edi
lea ecx, [esp + 020h]
push esi
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [edi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edi + 4], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edi + 8], edx
pop edi
pop esi
pop ebx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
