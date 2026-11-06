.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CPhysical15SetCentreOfMassEfff:near
extern CVector__Scale:near
extern CVector__Sub:near
extern _Z13RpAtomicCloneP8RpAtomic:near
extern _Z13RwFrameCreatev:near
extern _Z13RwFrameGetLTMP7RwFrame:near
extern _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame:near
extern _Z20RwFrameForAllObjectsP7RwFramePFP8RwObjectS2_PvES3_:near
extern _Z24GetCurrentAtomicObjectCBP8RwObjectPv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN18CVisibilityPlugins23SetAtomicRenderCallbackEP8RpAtomicPFS1_S1_E:near
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity16AttachToRwObjectEP8RwObjectb:near
extern _ZN7CEntity9IsVisibleEv:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CObject12RefModelInfoEi:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CObject15SetRemapTextureEP9RwTexturePKc:near
extern _ZN7CObjectC2Ev:near
extern _ZN7CObjectnwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern __ftol2:near
extern _eh_handler_6a8580:near
extern dotProduct:near
extern dummy_46AE00:near
extern fZero:byte
extern sub_4185c0:near
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858c84:byte
extern unk_858ce8:byte
extern unk_858cec:byte
extern unk_858f34:byte
extern unk_858f40:byte
extern unk_859aa4:byte
extern unk_859ef8:byte
extern unk_871020:byte
extern unk_871240:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b9acd0:byte
public _ZN11CAutomobile20SpawnFlyingComponentEij
public loc_6a860d
public loc_6a860f
public loc_6a8627
public loc_6a862e
public loc_6a8657
public loc_6a866e
public loc_6a8678
public loc_6a869a
public loc_6a86bc
public loc_6a86e2
public loc_6a8708
public def_6A8667
public loc_6a8745
public loc_6a874d
public loc_6a8863
public loc_6a8876
public loc_6a8891
public loc_6a88a4
public loc_6a88b6
public loc_6a88f0
public loc_6a8917
public loc_6a8928
public loc_6a8931
public loc_6a898b
public loc_6a8997
public loc_6a899a
public loc_6a89d3
public loc_6a8a3b
public loc_6a8a7a
public loc_6a8aa5
public loc_6a8ab7
public loc_6a8af5
public loc_6a8b01
public loc_6a8b6a
public loc_6a8bae
public loc_6a8bbd
public loc_6a8bc8
public jpt_6A8667
.text segment byte public use32 'CODE'
_ZN11CAutomobile20SpawnFlyingComponentEij:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_6a8580
push eax
mov dword ptr fs:[0], esp
sub esp, 074h
cmp word ptr ds:[_ZN7CObject14nNoTempObjectsE], 096h
push ebx
push ebp
push esi
push edi
mov ebx, ecx
jae short loc_6a8627
mov edi, dword ptr [esp + 094h]
mov eax, dword ptr [ebx + edi*4 + 0648h]
xor esi, esi
cmp eax, esi
je short loc_6a8627
lea ecx, [esp + 010h]
push ecx
push offset _Z24GetCurrentAtomicObjectCBP8RwObjectPv
push eax
mov dword ptr [esp + 01Ch], esi
call near ptr _Z20RwFrameForAllObjectsP7RwFramePFP8RwObjectS2_PvES3_
mov eax, dword ptr [esp + 01Ch]
add esp, 0Ch
cmp eax, esi
je short loc_6a8627
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
push 017Ch
mov byte ptr [edx + 011h], 1
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 014h], eax
cmp eax, esi
mov dword ptr [esp + 08Ch], esi
je short loc_6a860d
mov ecx, eax
call near ptr _ZN7CObjectC2Ev
mov ebp, eax
jmp short loc_6a860f
loc_6a860d:
xor ebp, ebp
loc_6a860f:
cmp ebp, esi
mov eax, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov dword ptr [esp + 08Ch], 0FFFFFFFFh
mov byte ptr [eax + 011h], 0
jne short loc_6a862e
loc_6a8627:
xor eax, eax
db 0E9h,09Ah,05h,00h,00h ; jmp 0x6a8bc8
loc_6a862e:
mov ecx, dword ptr [ebx + edi*4 + 0648h]
push ecx
call near ptr _Z13RwFrameGetLTMP7RwFrame
add esp, 4
cmp edi, 012h
mov esi, eax
jne short loc_6a8657
mov edx, dword ptr [ebp]
push 0179h
mov ecx, ebp
call dword ptr [edx + 018h]
db 0E9h,0F6h,00h,00h,00h ; jmp 0x6a874d
loc_6a8657:
mov eax, dword ptr [esp + 098h]
cmp eax, 4
db 0Fh,087h,0D9h,00h,00h,00h ; ja 0x6a8740
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6a8be4]
dd offset jpt_6A8667
loc_6a866e:
push 017Bh
jmp near ptr loc_6a8745
loc_6a8678:
mov edx, dword ptr [ebp]
push 0179h
mov ecx, ebp
call dword ptr [edx + 018h]
push 0
push 03ECCCCCDh
push 0
mov ecx, ebp
call near ptr _ZN9CPhysical15SetCentreOfMassEfff
jmp near ptr loc_6a874d
loc_6a869a:
mov eax, dword ptr [ebp]
push 017Ah
mov ecx, ebp
call dword ptr [eax + 018h]
push 0
push 0BE99999Ah
push 0
mov ecx, ebp
call near ptr _ZN9CPhysical15SetCentreOfMassEfff
jmp near ptr loc_6a874d
loc_6a86bc:
mov edx, dword ptr [ebp]
push 0176h
mov ecx, ebp
call dword ptr [edx + 018h]
push 0
push 0BF000000h
push 0
mov ecx, ebp
call near ptr _ZN9CPhysical15SetCentreOfMassEfff
or dword ptr [ebp + 01Ch], 04000h
jmp short loc_6a874d
loc_6a86e2:
mov eax, dword ptr [ebp]
push 0177h
mov ecx, ebp
call dword ptr [eax + 018h]
push 0
push esi
lea ecx, [esp + 044h]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6a8708
lea ecx, [ebx + 4]
loc_6a8708:
push 0
push 0
push eax
push ecx
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 038h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push eax
call near ptr dotProduct
fchs
add esp, 4
mov ecx, ebp
fstp dword ptr [esp]
call near ptr _ZN9CPhysical15SetCentreOfMassEfff
lea ecx, [esp + 03Ch]
call near ptr _ZN7CMatrixD2Ev
jmp short loc_6a874d
def_6A8667:
push 0178h
loc_6a8745:
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 018h]
loc_6a874d:
movsx ecx, word ptr [ebx + 022h]
push ecx
mov ecx, ebp
call near ptr _ZN7CObject12RefModelInfoEi
call near ptr _Z13RwFrameCreatev
mov edx, dword ptr [esp + 010h]
mov edi, eax
push edx
mov dword ptr [esp + 018h], edi
call near ptr _Z13RpAtomicCloneP8RpAtomic
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 018h]
add edi, 010h
mov ecx, 010h
rep movsd
mov ecx, dword ptr [esp + 014h]
push eax
push ecx
call near ptr _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame
mov edx, dword ptr [esp + 01Ch]
push 0
push edx
call near ptr _ZN18CVisibilityPlugins23SetAtomicRenderCallbackEP8RpAtomicPFS1_S1_E
mov eax, dword ptr [esp + 024h]
add esp, 014h
push 1
push eax
mov ecx, ebp
call near ptr _ZN7CEntity16AttachToRwObjectEP8RwObjectb
mov edi, dword ptr [ebp + 01Ch]
mov edx, dword ptr [ebp]
or edi, 080000h
push 0
mov ecx, ebp
mov dword ptr [ebp + 01Ch], edi
mov dword ptr [ebp + 08Ch], 041200000h
mov dword ptr [ebp + 090h], 041C80000h
mov dword ptr [ebp + 098h], 03F7851ECh
mov dword ptr [ebp + 09Ch], 03DCCCCCDh
mov dword ptr [ebp + 0A0h], 03DDA740Fh
mov byte ptr [ebp + 013Ch], 3
call dword ptr [edx + 010h]
mov eax, dword ptr [ebp + 0140h]
and eax, 0FFFFFFFEh
or eax, 080h
mov dword ptr [ebp + 0140h], eax
mov cl, byte ptr [ebx + 0434h]
mov byte ptr [ebp + 014Ch], cl
mov dl, byte ptr [ebx + 0435h]
mov byte ptr [ebp + 014Dh], dl
movsx eax, word ptr [ebx + 0598h]
mov ecx, dword ptr [ebx + 059Ch]
push eax
push ecx
mov ecx, ebp
call near ptr _ZN7CObject15SetRemapTextureEP9RwTexturePKc
mov ax, word ptr ds:[_ZN7CObject14nNoTempObjectsE]
inc ax
db 066h,03Dh,014h,00h ; cmp ax, 0x14
mov word ptr ds:[_ZN7CObject14nNoTempObjectsE], ax
jbe short loc_6a8876
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test edx, edx
jge short loc_6a8863
fadd dword ptr ds:[unk_858c54]
loc_6a8863:
fadd dword ptr ds:[unk_871240]
call near ptr __ftol2
mov dword ptr [ebp + 0150h], eax
jmp short loc_6a88b6
loc_6a8876:
db 066h,03Dh,0Ah,00h ; cmp ax, 0xa
jbe short loc_6a88a4
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_6a8891
fadd dword ptr ds:[unk_858c54]
loc_6a8891:
fadd dword ptr ds:[unk_859aa4]
call near ptr __ftol2
mov dword ptr [ebp + 0150h], eax
jmp short loc_6a88b6
loc_6a88a4:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 04E20h
mov dword ptr [ebp + 0150h], ecx
loc_6a88b6:
mov edi, dword ptr [esp + 098h]
lea eax, [ebx + 044h]
mov esi, dword ptr [eax]
lea ecx, [ebp + 044h]
mov edx, ecx
mov dword ptr [edx], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [edx + 4], esi
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
fld dword ptr [ebp + 04Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6a88f0
fld dword ptr [ebp + 04Ch]
fmul dword ptr ds:[unk_858ce8]
jmp short loc_6a8931
loc_6a88f0:
mov edx, dword ptr [ebx + 014h]
fld dword ptr [edx + 028h]
fcomp qword ptr ds:[unk_859ef8]
fnstsw ax
test ah, 041h
jne short loc_6a8928
cmp edi, 3
je short loc_6a8917
cmp edi, 4
je short loc_6a8917
cmp dword ptr [esp + 094h], 012h
jne short loc_6a8928
loc_6a8917:
fld dword ptr [ebp + 04Ch]
fmul dword ptr ds:[unk_858ce8]
fsubr dword ptr ds:[unk_858cec]
jmp short loc_6a8931
loc_6a8928:
fld dword ptr [ebp + 04Ch]
fmul dword ptr ds:[unk_858c84]
loc_6a8931:
fstp dword ptr [ebp + 04Ch]
lea esi, [ebp + 050h]
fld dword ptr [ecx]
mov eax, esi
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [ecx]
fld dword ptr [ebp + 048h]
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [ebp + 048h]
fld dword ptr [ebx + 050h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
fld dword ptr [ebx + 054h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 028h]
fld dword ptr [ebx + 058h]
mov edx, dword ptr [esp + 028h]
db 0DCh,0C0h ; fadd st(0), st(0)
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6a898b
lea ecx, [ebx + 4]
loc_6a898b:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_6a8997
add eax, 030h
jmp short loc_6a899a
loc_6a8997:
lea eax, [ebp + 4]
loc_6a899a:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 018h]
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
cmp edi, 3
je short loc_6a89d3
cmp edi, 4
je short loc_6a89d3
cmp dword ptr [esp + 094h], 012h
jne short loc_6a8a3b
loc_6a89d3:
mov eax, dword ptr [ebx + 014h]
fld dword ptr [esp + 018h]
fadd dword ptr [eax + 020h]
lea ecx, [eax + 020h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fadd dword ptr [ecx + 8]
fstp dword ptr [esp + 020h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6a8a3b
fld dword ptr [ebx + 048h]
push ecx
fld dword ptr [ebx + 044h]
push ecx
fld st(0)
lea edx, [esp + 02Ch]
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp]
push edx
call near ptr CVector__Scale
mov ecx, dword ptr [ebp + 014h]
add esp, 0Ch
push eax
call near ptr dummy_46AE00
loc_6a8a3b:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 01Ch]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, ebp
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
cmp edi, 1
jne short loc_6a8a7a
mov dword ptr [ebp + 090h], 040A00000h
mov dword ptr [esi], 03F000000h
mov dword ptr [ebp + 098h], 03F7D70A4h
loc_6a8a7a:
mov dl, byte ptr [ebx + 036h]
and dl, 0F8h
cmp dl, 028h
jne near ptr loc_6a8b6a
mov ecx, ebx
call near ptr _ZN7CEntity9IsVisibleEv
test al, al
je near ptr loc_6a8b6a
mov esi, dword ptr [ebx + 014h]
test esi, esi
lea ecx, [esi + 030h]
jne short loc_6a8aa5
lea ecx, [ebx + 4]
loc_6a8aa5:
mov edi, dword ptr ds:[unk_b6f03c]
test edi, edi
lea eax, [edi + 030h]
jne short loc_6a8ab7
mov eax, offset unk_b6f02c
loc_6a8ab7:
push ecx
push eax
lea eax, [esp + 02Ch]
push eax
call near ptr CVector__Sub
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [esp + 020h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 041h
jne short loc_6a8b6a
test esi, esi
lea ecx, [esi + 030h]
jne short loc_6a8af5
lea ecx, [ebx + 4]
loc_6a8af5:
test edi, edi
lea eax, [edi + 030h]
jne short loc_6a8b01
mov eax, offset unk_b6f02c
loc_6a8b01:
push ecx
push eax
lea ecx, [esp + 02Ch]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
mov ecx, dword ptr ds:[unk_871020]
fadd dword ptr ds:[unk_858c24]
lea eax, [esp + 018h]
push eax
push ecx
fstp dword ptr [esp + 028h]
lea edx, [esp + 038h]
push edx
call near ptr CVector__Scale
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, ebp
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
loc_6a8b6a:
movsx ecx, word ptr [ebp + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ebp + 014h]
mov esi, dword ptr [ebx + 014h]
mov edi, dword ptr [edx + 014h]
push 0
push 0
push 0
push offset unk_b9acd0
mov ecx, ebx
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, dword ptr [esp + 024h]
push eax
push esi
push edi
push ecx
call near ptr sub_4185c0
add esp, 020h
test eax, eax
jle short loc_6a8bae
mov dword ptr [ebp + 0128h], ebx
loc_6a8bae:
mov ecx, dword ptr [ebx + 040h]
mov eax, 020000000h
db 085h,0C8h ; test eax, ecx
je short loc_6a8bbd
or dword ptr [ebp + 040h], eax
loc_6a8bbd:
push ebp
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
mov eax, ebp
loc_6a8bc8:
mov ecx, dword ptr [esp + 084h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 080h
ret 8
nop
jpt_6A8667:
dd offset loc_6a86e2
dd offset loc_6a866e
dd offset loc_6a86bc
dd offset loc_6a8678
dd offset loc_6a869a
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
