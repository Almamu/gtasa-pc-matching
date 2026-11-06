.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern _RwFrameOrthoNormalize:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z14RwMatrixUpdateP11RwMatrixTag:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN7CCamera22CalculateDerivedValuesEbb:near
extern _ZN7CVector9NormaliseEv:near
extern unk_858b48:byte
extern unk_97f670:byte
extern unk_97f674:byte
extern unk_97f678:byte
extern unk_97fb24:byte
extern unk_97fb28:byte
extern unk_97fb2c:byte
extern unk_97fb30:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f930:byte
extern unk_b6f934:byte
extern unk_b6f938:byte
extern unk_b6f97c:byte
extern unk_b6f99c:byte
extern unk_b6f9a0:byte
extern unk_b6f9a4:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6f9b4:byte
extern unk_b6f9bc:byte
extern unk_b6f9c0:byte
extern unk_b6f9c4:byte
extern unk_b6f9cc:byte
extern unk_b6f9d0:byte
extern unk_b6f9d4:byte
public sub_45d060
public loc_45d253
public loc_45d33b
public loc_45d349
public loc_45d34e
.text segment byte public use32 'CODE'
sub_45d060:
mov eax, dword ptr ds:[unk_b6f97c]
sub esp, 048h
push esi
push edi
mov edi, dword ptr [eax + 4]
movzx eax, byte ptr ds:[unk_97fb30]
dec eax
lea esi, [edi + 010h]
je near ptr loc_45d253
dec eax
jne near ptr loc_45d33b
fld dword ptr ds:[unk_97f678]
mov ecx, dword ptr ds:[unk_97fb2c]
fsub dword ptr ds:[unk_97fb2c]
mov edx, dword ptr ds:[unk_97fb28]
mov eax, dword ptr ds:[unk_97fb24]
mov dword ptr ds:[unk_b6f9cc], ecx
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
fld dword ptr ds:[unk_97f674]
mov dword ptr ds:[unk_b6f9d0], edx
fsub dword ptr ds:[unk_97fb28]
mov dword ptr ds:[unk_b6f9d4], eax
mov dword ptr [esp + 014h], ecx
lea ecx, [esp + 014h]
fstp dword ptr [esp + 024h]
fld dword ptr ds:[unk_97f670]
mov edx, dword ptr [esp + 024h]
fsub dword ptr ds:[unk_97fb24]
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 01Ch], eax
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esp + 02Ch], 0
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 030h], 0
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 8], ecx
lea ecx, [esp + 014h]
mov dword ptr [esp + 034h], 03F800000h
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 0Ch], edx
push ecx
lea edx, [esp + 0Ch]
mov dword ptr [esp + 014h], eax
push edx
lea eax, [esp + 040h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 018h]
push edx
lea eax, [esp + 04Ch]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_b6f9ac], ecx
mov ecx, dword ptr [esp + 8]
mov dword ptr ds:[unk_b6f9b0], edx
mov edx, dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_b6f9b4], eax
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_b6f9bc], ecx
mov ecx, dword ptr [esp + 020h]
mov dword ptr ds:[unk_b6f9c0], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr ds:[unk_b6f9c4], eax
mov dword ptr ds:[unk_b6f99c], ecx
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr ds:[unk_b6f9cc]
mov dword ptr ds:[unk_b6f9a0], edx
mov dword ptr ds:[unk_b6f9a4], eax
mov dword ptr [esi + 030h], ecx
mov edx, dword ptr ds:[unk_b6f9d0]
mov dword ptr [esi + 034h], edx
mov eax, dword ptr ds:[unk_b6f9d4]
mov dword ptr [esi + 038h], eax
mov ecx, dword ptr ds:[unk_b6f9ac]
mov dword ptr [esi + 020h], ecx
mov edx, dword ptr ds:[unk_b6f9b0]
mov dword ptr [esi + 024h], edx
mov eax, dword ptr ds:[unk_b6f9b4]
mov dword ptr [esi + 028h], eax
mov ecx, dword ptr ds:[unk_b6f9bc]
mov dword ptr [esi + 010h], ecx
mov edx, dword ptr ds:[unk_b6f9c0]
mov dword ptr [esi + 014h], edx
mov eax, dword ptr ds:[unk_b6f9c4]
mov dword ptr [esi + 018h], eax
mov ecx, dword ptr ds:[unk_b6f99c]
mov dword ptr [esi], ecx
mov edx, dword ptr ds:[unk_b6f9a0]
mov dword ptr [esi + 4], edx
mov eax, dword ptr ds:[unk_b6f9a4]
mov dword ptr [esi + 8], eax
jmp near ptr loc_45d33b
loc_45d253:
fld dword ptr ds:[unk_97f670]
mov ecx, dword ptr ds:[unk_97f678]
mov edx, dword ptr ds:[unk_97f674]
fadd dword ptr ds:[unk_858b48]
mov dword ptr ds:[unk_b6f9d0], edx
mov dword ptr ds:[unk_b6f9cc], ecx
fstp dword ptr ds:[unk_b6f9d4]
mov dword ptr ds:[unk_b6f9ac], 0
mov dword ptr ds:[unk_b6f9b0], 0
mov dword ptr ds:[unk_b6f9b4], 0BF800000h
mov dword ptr ds:[unk_b6f9bc], 0
mov dword ptr ds:[unk_b6f9c0], 03F800000h
mov dword ptr ds:[unk_b6f9c4], 0
mov dword ptr ds:[unk_b6f99c], 03F800000h
mov dword ptr ds:[unk_b6f9a0], 0
mov dword ptr ds:[unk_b6f9a4], 0
mov eax, ecx
mov dword ptr [esi + 030h], eax
mov ecx, dword ptr ds:[unk_b6f9d0]
mov dword ptr [esi + 034h], ecx
mov edx, dword ptr ds:[unk_b6f9d4]
mov dword ptr [esi + 038h], edx
mov eax, dword ptr ds:[unk_b6f9ac]
mov dword ptr [esi + 020h], eax
mov ecx, dword ptr ds:[unk_b6f9b0]
mov dword ptr [esi + 024h], ecx
mov edx, dword ptr ds:[unk_b6f9b4]
mov dword ptr [esi + 028h], edx
mov eax, dword ptr ds:[unk_b6f9bc]
mov dword ptr [esi + 010h], eax
mov ecx, dword ptr ds:[unk_b6f9c0]
mov dword ptr [esi + 014h], ecx
mov edx, dword ptr ds:[unk_b6f9c4]
mov dword ptr [esi + 018h], edx
mov eax, dword ptr ds:[unk_b6f99c]
mov dword ptr [esi], eax
mov ecx, dword ptr ds:[unk_b6f9a0]
mov dword ptr [esi + 4], ecx
mov edx, dword ptr ds:[unk_b6f9a4]
mov dword ptr [esi + 8], edx
loc_45d33b:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_45d349
add eax, 030h
jmp short loc_45d34e
loc_45d349:
mov eax, offset unk_b6f02c
loc_45d34e:
mov ecx, dword ptr [eax]
mov dword ptr ds:[unk_b6f930], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_b6f934], edx
mov eax, dword ptr [eax + 8]
push 1
push 0
mov ecx, offset TheCamera
mov dword ptr ds:[unk_b6f938], eax
call near ptr _ZN7CCamera22CalculateDerivedValuesEbb
push esi
call near ptr _Z14RwMatrixUpdateP11RwMatrixTag
push edi
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
push edi
call near ptr _RwFrameOrthoNormalize
add esp, 0Ch
pop edi
pop esi
add esp, 048h
ret
.text ends
end
