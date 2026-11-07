.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CColSphere3SetEfRK7CVectorhhh:near
extern _ZN14CTempColModels15ms_colModelBBoxE:byte
extern _ZN14CTempColModels15ms_colModelPed1E:byte
extern _ZN14CTempColModels17ms_colModelWeaponE:byte
extern _ZN4CBox3SetERK7CVectorS2_:near
extern _ZN7CSphere3SetEfRK7CVector:near
extern _ZN8CColLine3SetERK7CVectorS2_:near
extern _ZN9CColModel12AllocateDataEiiiiib:near
extern _ZN14CTempColModels17ms_colModelCutObjE:byte
extern _ZN14CTempColModels16ms_colModelDoor1E:byte
extern unk_968a18:byte
extern unk_968a28:byte
extern unk_968a48:byte
extern unk_968a58:byte
extern unk_968a60:byte
extern unk_968a78:byte
extern unk_968a88:byte
extern unk_968a90:byte
extern unk_968aa8:byte
extern unk_968ab8:byte
extern unk_968ac0:byte
extern unk_968ad8:byte
extern unk_968ae8:byte
extern unk_968af0:byte
extern unk_968b08:byte
extern unk_968b18:byte
extern unk_968e08:byte
extern unk_968e18:byte
extern unk_968e1c:byte
extern unk_968e20:byte
extern unk_968e38:byte
extern unk_968e48:byte
extern unk_968e4c:byte
extern unk_968e68:byte
extern unk_968e78:byte
extern unk_968e7c:byte
extern unk_968e80:byte
extern unk_968e98:byte
extern unk_968ea8:byte
extern unk_968eac:byte
extern unk_968eb0:byte
extern unk_968ec8:byte
extern unk_968ed8:byte
extern unk_968edc:byte
extern unk_968ee0:byte
extern unk_968ef8:byte
extern unk_968f08:byte
extern unk_968f0c:byte
extern unk_968f10:byte
extern unk_968f28:byte
extern unk_968f38:byte
extern unk_968f3c:byte
extern unk_968f40:byte
extern unk_968f58:byte
extern unk_968f68:byte
extern unk_968f6c:byte
extern unk_968f70:byte
extern unk_968f88:byte
extern unk_968f98:byte
extern unk_968f9c:byte
extern unk_968fa0:byte
extern unk_968fb8:byte
extern unk_968fc8:byte
extern unk_968fcc:byte
extern unk_968fd4:byte
extern unk_968fd8:byte
extern unk_968fdc:byte
extern unk_968fe0:byte
extern unk_968fe4:byte
extern unk_968ff4:byte
public _ZN14CTempColModels10InitialiseEv
.text segment byte public use32 'CODE'
_ZN14CTempColModels10InitialiseEv:
sub esp, 018h
push ebx
push esi
lea eax, [esp + 8]
push eax
push 040000000h
mov ecx, offset unk_968a18
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 0
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 8]
push ecx
lea edx, [esp + 018h]
push edx
mov ecx, offset _ZN14CTempColModels15ms_colModelBBoxE
mov dword ptr [esp + 010h], 040000000h
mov dword ptr [esp + 014h], 040000000h
mov dword ptr [esp + 018h], 040000000h
mov dword ptr [esp + 01Ch], 0C0000000h
mov dword ptr [esp + 020h], 0C0000000h
mov dword ptr [esp + 024h], 0C0000000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
lea eax, [esp + 014h]
xor ebx, ebx
push eax
push 040000000h
mov ecx, offset unk_968a48
mov byte ptr ds:[unk_968a28], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset _ZN14CTempColModels17ms_colModelCutObjE
mov dword ptr [esp + 01Ch], 040000000h
mov dword ptr [esp + 020h], 040000000h
mov dword ptr [esp + 024h], 040000000h
mov dword ptr [esp + 010h], 0C0000000h
mov dword ptr [esp + 014h], 0C0000000h
mov dword ptr [esp + 018h], 0C0000000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
lea eax, [esp + 014h]
push eax
push 040000000h
mov ecx, offset unk_968a78
mov byte ptr ds:[unk_968a58], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968a60
mov dword ptr [esp + 01Ch], 040000000h
mov dword ptr [esp + 020h], 040000000h
mov dword ptr [esp + 024h], 040000000h
mov dword ptr [esp + 010h], 0C0000000h
mov dword ptr [esp + 014h], 0C0000000h
mov dword ptr [esp + 018h], 0C0000000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
lea eax, [esp + 014h]
push eax
push 040000000h
mov ecx, offset unk_968aa8
mov byte ptr ds:[unk_968a88], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
mov dword ptr [esp + 014h], 040000000h
mov dword ptr [esp + 018h], 040000000h
mov dword ptr [esp + 01Ch], 040000000h
mov dword ptr [esp + 8], 0C0000000h
mov dword ptr [esp + 0Ch], 0C0000000h
mov dword ptr [esp + 010h], 0C0000000h
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968a90
call near ptr _ZN4CBox3SetERK7CVectorS2_
lea eax, [esp + 014h]
push eax
push 040000000h
mov ecx, offset unk_968ad8
mov byte ptr ds:[unk_968ab8], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968ac0
mov dword ptr [esp + 01Ch], 040000000h
mov dword ptr [esp + 020h], 040000000h
mov dword ptr [esp + 024h], 040000000h
mov dword ptr [esp + 010h], 0C0000000h
mov dword ptr [esp + 014h], 0C0000000h
mov dword ptr [esp + 018h], 0C0000000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
lea eax, [esp + 014h]
push eax
push 040000000h
mov ecx, offset unk_968b08
mov byte ptr ds:[unk_968ae8], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968af0
mov dword ptr [esp + 01Ch], 040000000h
mov dword ptr [esp + 020h], 040000000h
mov dword ptr [esp + 024h], 040000000h
mov dword ptr [esp + 010h], 0C0000000h
mov dword ptr [esp + 014h], 0C0000000h
mov dword ptr [esp + 018h], 0C0000000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push 2
push ebx
push 3
mov ecx, offset _ZN14CTempColModels15ms_colModelPed1E
mov byte ptr ds:[unk_968b18], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968e1c]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 03Eh
lea eax, [esp + 020h]
push eax
push 03EB33333h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], 0BE4CCCCCh
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push 1
push 03Eh
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03EB33333h
add ecx, 014h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], 03E4CCCD0h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov dword ptr [esp + 014h], ebx
mov ecx, dword ptr [esi + 8]
push 0FFh
push 2
push 03Eh
lea edx, [esp + 020h]
push edx
push 03EB33333h
add ecx, 028h
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], 03F19999Ah
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, dword ptr [esi + 010h]
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], 0BF800000h
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
call near ptr _ZN8CColLine3SetERK7CVectorS2_
mov ecx, dword ptr [esi + 010h]
lea edx, [esp + 014h]
push edx
lea eax, [esp + 0Ch]
push eax
add ecx, 020h
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], 03F800000h
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
call near ptr _ZN8CColLine3SetERK7CVectorS2_
lea ecx, [esp + 014h]
push ecx
push 03F800000h
mov ecx, offset unk_968e08
mov byte ptr [esi + 6], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea edx, [esp + 014h]
push edx
lea eax, [esp + 0Ch]
push eax
mov ecx, offset _ZN14CTempColModels15ms_colModelPed1E
mov dword ptr [esp + 01Ch], 03EB33333h
mov dword ptr [esp + 020h], 03EB33333h
mov dword ptr [esp + 024h], 03F733333h
mov dword ptr [esp + 010h], 0BEB33333h
mov dword ptr [esp + 014h], 0BEB33333h
mov dword ptr [esp + 018h], 0BF800000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push 2
push ebx
push 9
mov ecx, offset unk_968e20
mov byte ptr ds:[unk_968e18], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968e4c]
push 0FFh
push ebx
push 03Eh
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03EB33333h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], 0BE4CCCCCh
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
mov dword ptr [esp + 01Ch], 03E4CCCD0h
mov ecx, dword ptr [esi + 8]
push 0FFh
push 1
push 03Eh
lea edx, [esp + 020h]
push edx
push 03EB33333h
add ecx, 014h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push 2
push 03Eh
lea eax, [esp + 020h]
push eax
push 03EB33333h
add ecx, 028h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], 03F19999Ah
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push 6
push 03Eh
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E051EB8h
add ecx, 03Ch
mov dword ptr [esp + 028h], 03E3851ECh
mov dword ptr [esp + 02Ch], 03EB33333h
mov dword ptr [esp + 030h], 03F400000h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push 6
push 03Eh
lea edx, [esp + 020h]
push edx
push 03E051EB8h
add ecx, 050h
mov dword ptr [esp + 028h], 03E3851ECh
mov dword ptr [esp + 02Ch], 03F000000h
mov dword ptr [esp + 030h], 03F400000h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push 5
push 03Eh
lea eax, [esp + 020h]
push eax
push 03E051EB8h
add ecx, 064h
mov dword ptr [esp + 028h], 0BE3851ECh
mov dword ptr [esp + 02Ch], 03EB33333h
mov dword ptr [esp + 030h], 03F400000h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push 5
push 03Eh
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E051EB8h
add ecx, 078h
mov dword ptr [esp + 028h], 0BE3851ECh
mov dword ptr [esp + 02Ch], 03F000000h
mov dword ptr [esp + 030h], 03F400000h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push 8
push 03Eh
lea edx, [esp + 020h]
push edx
push 03E4CCCCDh
add ecx, 08Ch
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], 03F000000h
mov dword ptr [esp + 030h], 03EE66668h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push 4
push 03Eh
lea eax, [esp + 020h]
push eax
push 03EB33333h
add ecx, 0A0h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], 03F0CCCCDh
mov dword ptr [esp + 030h], 03E4CCCD0h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea ecx, [esp + 014h]
push ecx
mov ecx, dword ptr [esi + 010h]
lea edx, [esp + 0Ch]
push edx
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], 0BF800000h
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
call near ptr _ZN8CColLine3SetERK7CVectorS2_
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, dword ptr [esi + 010h]
add ecx, 020h
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], 03F800000h
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
call near ptr _ZN8CColLine3SetERK7CVectorS2_
lea edx, [esp + 014h]
push edx
push 03F800000h
mov ecx, offset unk_968e38
mov byte ptr [esi + 6], bl
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, offset unk_968e20
mov dword ptr [esp + 01Ch], 03EB33333h
mov dword ptr [esp + 020h], 03F666666h
mov dword ptr [esp + 024h], 03F733333h
mov dword ptr [esp + 010h], 0BEB33333h
mov dword ptr [esp + 014h], 0BEB33333h
mov dword ptr [esp + 018h], 0BF800000h
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 3
mov ecx, offset _ZN14CTempColModels16ms_colModelDoor1E
mov byte ptr ds:[unk_968e48], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968e7c]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
push 03E19999Ah
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], 0BE800000h
mov dword ptr [esp + 030h], 0BEB33333h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], 0BF733333h
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E19999Ah
add ecx, 014h
mov dword ptr [esp + 030h], 0BEB33333h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E800000h
add ecx, 028h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], 0BF19999Ah
mov dword ptr [esp + 030h], 03E800000h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea edx, [esp + 014h]
push edx
push 03FC00000h
mov ecx, offset unk_968e68
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], 0BF19999Ah
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, offset _ZN14CTempColModels16ms_colModelDoor1E
mov dword ptr [esp + 01Ch], 03E99999Ah
mov dword ptr [esp + 020h], 0BF99999Ah
mov dword ptr [esp + 024h], 03F19999Ah
mov dword ptr [esp + 010h], 0BE99999Ah
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], 0BF19999Ah
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 4
mov ecx, offset unk_968e80
mov byte ptr ds:[unk_968e78], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968eac]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
push 03E19999Ah
mov dword ptr [esp + 028h], 03F59999Ah
mov dword ptr [esp + 02Ch], 0BD4CCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E19999Ah
add ecx, 014h
mov dword ptr [esp + 028h], 03ECCCCCDh
mov dword ptr [esp + 02Ch], 03D4CCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
mov dword ptr [esp + 01Ch], 0BECCCCCDh
mov dword ptr [esp + 020h], 03D4CCCCDh
mov dword ptr [esp + 024h], ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E19999Ah
add ecx, 028h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
push 03E19999Ah
add ecx, 03Ch
mov dword ptr [esp + 028h], 0BF59999Ah
mov dword ptr [esp + 02Ch], 0BD4CCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea eax, [esp + 014h]
push eax
push 0400CCCCDh
mov ecx, offset unk_968e98
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968e80
mov dword ptr [esp + 01Ch], 03F99999Ah
mov dword ptr [esp + 020h], 03E99999Ah
mov dword ptr [esp + 024h], 03E4CCCCDh
mov dword ptr [esp + 010h], 0BF99999Ah
mov dword ptr [esp + 014h], 0BE99999Ah
mov dword ptr [esp + 018h], 0BE4CCCCDh
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 4
mov ecx, offset unk_968eb0
mov byte ptr ds:[unk_968ea8], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968edc]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E19999Ah
mov dword ptr [esp + 028h], 03E19999Ah
mov dword ptr [esp + 02Ch], 03EE66666h
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E19999Ah
add ecx, 014h
mov dword ptr [esp + 028h], 03E19999Ah
mov dword ptr [esp + 02Ch], 0BEE66666h
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
mov dword ptr [esp + 024h], 0BE19999Ah
mov dword ptr [esp + 028h], 0BEE66666h
mov dword ptr [esp + 02Ch], ebx
push 03E19999Ah
add ecx, 028h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E19999Ah
add ecx, 03Ch
mov dword ptr [esp + 028h], 0BE19999Ah
mov dword ptr [esp + 02Ch], 03EE66666h
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea ecx, [esp + 014h]
push ecx
push 03FB33333h
mov ecx, offset unk_968ec8
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea edx, [esp + 014h]
push edx
lea eax, [esp + 0Ch]
push eax
mov ecx, offset unk_968eb0
mov dword ptr [esp + 01Ch], 03E99999Ah
mov dword ptr [esp + 020h], 03F19999Ah
mov dword ptr [esp + 024h], 03E19999Ah
mov dword ptr [esp + 010h], 0BE99999Ah
mov dword ptr [esp + 014h], 0BF19999Ah
mov dword ptr [esp + 018h], 0BE19999Ah
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 4
mov ecx, offset unk_968ee0
mov byte ptr ds:[unk_968ed8], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968f0c]
push 0FFh
push ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E4CCCCDh
mov dword ptr [esp + 028h], 0BECCCCCDh
mov dword ptr [esp + 02Ch], 03DCCCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
push 03E4CCCCDh
add ecx, 014h
mov dword ptr [esp + 028h], 0BECCCCCDh
mov dword ptr [esp + 02Ch], 03F666666h
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E4CCCCDh
add ecx, 028h
mov dword ptr [esp + 028h], 03ECCCCCDh
mov dword ptr [esp + 02Ch], 03DCCCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov dword ptr [esp + 014h], 03ECCCCCDh
mov dword ptr [esp + 018h], 03F666666h
push 0FFh
push ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E4CCCCDh
add ecx, 03Ch
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea edx, [esp + 014h]
push edx
push 03FD9999Ah
mov ecx, offset unk_968ef8
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], 03F000000h
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, offset unk_968ee0
mov dword ptr [esp + 01Ch], 03F333333h
mov dword ptr [esp + 020h], 03F99999Ah
mov dword ptr [esp + 024h], 03E99999Ah
mov dword ptr [esp + 010h], 0BF333333h
mov dword ptr [esp + 014h], 0BE4CCCCDh
mov dword ptr [esp + 018h], 0BE99999Ah
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 4
mov ecx, offset unk_968f10
mov byte ptr ds:[unk_968f08], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968f3c]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea edx, [esp + 020h]
push edx
push 03E4CCCCDh
mov dword ptr [esp + 028h], 0BECCCCCDh
mov dword ptr [esp + 02Ch], 0BDCCCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 040h
lea eax, [esp + 020h]
push eax
push 03E4CCCCDh
add ecx, 014h
mov dword ptr [esp + 028h], 0BECCCCCDh
mov dword ptr [esp + 02Ch], 0BF19999Ah
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
push 040h
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E4CCCCDh
add ecx, 028h
mov dword ptr [esp + 028h], 03ECCCCCDh
mov dword ptr [esp + 02Ch], 0BDCCCCCDh
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
mov dword ptr [esp + 01Ch], 03ECCCCCDh
mov dword ptr [esp + 020h], 0BF19999Ah
mov dword ptr [esp + 024h], ebx
push 040h
mov ecx, dword ptr [esi + 8]
lea edx, [esp + 020h]
push edx
push 03E4CCCCDh
add ecx, 03Ch
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea eax, [esp + 014h]
push eax
push 03FB33333h
mov ecx, offset unk_968f28
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], 0BECCCCCDh
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968f10
mov dword ptr [esp + 01Ch], 03F333333h
mov dword ptr [esp + 020h], 03E4CCCCDh
mov dword ptr [esp + 024h], 03E99999Ah
mov dword ptr [esp + 010h], 0BF333333h
mov dword ptr [esp + 014h], 0BF666666h
mov dword ptr [esp + 018h], 0BE99999Ah
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 2
mov ecx, offset unk_968f40
mov byte ptr ds:[unk_968f38], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968f6c]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 03Ch
lea eax, [esp + 020h]
push eax
push 03EB33333h
mov dword ptr [esp + 028h], 0BE99999Ah
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
push 03Ch
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03EB33333h
add ecx, 014h
mov dword ptr [esp + 028h], 03E99999Ah
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea edx, [esp + 014h]
push edx
push 03FB33333h
mov ecx, offset unk_968f58
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, offset unk_968f40
mov dword ptr [esp + 01Ch], 03F333333h
mov dword ptr [esp + 020h], 03ECCCCCDh
mov dword ptr [esp + 024h], 03ECCCCCDh
mov dword ptr [esp + 010h], 0BF333333h
mov dword ptr [esp + 014h], 0BECCCCCDh
mov dword ptr [esp + 018h], 0BECCCCCDh
call near ptr _ZN4CBox3SetERK7CVectorS2_
mov byte ptr ds:[unk_968f68], bl
push ebx
push ebx
push ebx
push ebx
push ebx
push 2
mov ecx, offset unk_968f70
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968f9c]
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 03Eh
lea edx, [esp + 020h]
push edx
push 03E4CCCCDh
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
mov ecx, dword ptr [esi + 8]
push 0FFh
push ebx
push 03Eh
lea eax, [esp + 020h]
push eax
push 03E4CCCCDh
add ecx, 014h
mov dword ptr [esp + 028h], 03F4CCCCDh
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea ecx, [esp + 014h]
push ecx
push 03F333333h
mov ecx, offset unk_968f88
mov dword ptr [esp + 01Ch], 03ECCCCCDh
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea edx, [esp + 014h]
push edx
lea eax, [esp + 0Ch]
push eax
mov ecx, offset unk_968f70
mov dword ptr [esp + 01Ch], 03F8CCCCDh
mov dword ptr [esp + 020h], 03E99999Ah
mov dword ptr [esp + 024h], 03E99999Ah
mov dword ptr [esp + 010h], 0BE99999Ah
mov dword ptr [esp + 014h], 0BE99999Ah
mov dword ptr [esp + 018h], 0BE99999Ah
call near ptr _ZN4CBox3SetERK7CVectorS2_
push ebx
push ebx
push ebx
push ebx
push ebx
push 2
mov ecx, offset unk_968fa0
mov byte ptr ds:[unk_968f98], bl
call near ptr _ZN9CColModel12AllocateDataEiiiiib
mov esi, dword ptr ds:[unk_968fcc]
push 0FFh
push ebx
push 03Eh
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esi + 8]
push 03E19999Ah
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
push 0FFh
push ebx
push 03Eh
lea edx, [esp + 020h]
push edx
mov dword ptr [esp + 024h], 03F000000h
mov dword ptr [esp + 028h], ebx
mov dword ptr [esp + 02Ch], ebx
push 03E19999Ah
mov ecx, dword ptr [esi + 8]
add ecx, 014h
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
lea eax, [esp + 014h]
push eax
push 03F000000h
mov ecx, offset unk_968fb8
mov dword ptr [esp + 01Ch], 03E800000h
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZN7CSphere3SetEfRK7CVector
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 0Ch]
push edx
mov ecx, offset unk_968fa0
mov dword ptr [esp + 01Ch], 03F333333h
mov dword ptr [esp + 020h], 03E4CCCCDh
mov dword ptr [esp + 024h], 03E4CCCCDh
mov dword ptr [esp + 010h], 0BE4CCCCDh
mov dword ptr [esp + 014h], 0BE4CCCCDh
mov dword ptr [esp + 018h], 0BE4CCCCDh
call near ptr _ZN4CBox3SetERK7CVectorS2_
mov dword ptr [esp + 8], 0BE800000h
mov eax, dword ptr [esp + 8]
mov dword ptr [esp + 0Ch], 0BE800000h
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [esp + 010h], 0BE800000h
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[_ZN14CTempColModels17ms_colModelWeaponE], eax
mov dword ptr ds:[unk_968fd4], ecx
mov dword ptr ds:[unk_968fd8], edx
mov dword ptr [esp + 8], 03E800000h
mov eax, dword ptr [esp + 8]
mov dword ptr [esp + 0Ch], 03E800000h
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [esp + 010h], 03E800000h
mov edx, dword ptr [esp + 010h]
pop esi
mov byte ptr ds:[unk_968fc8], bl
mov dword ptr ds:[unk_968ff4], 03E800000h
mov dword ptr ds:[unk_968fdc], eax
mov dword ptr ds:[unk_968fe0], ecx
mov dword ptr ds:[unk_968fe4], edx
pop ebx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
