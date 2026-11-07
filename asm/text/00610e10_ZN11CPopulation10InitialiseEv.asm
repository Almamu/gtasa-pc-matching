.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CPopulation30m_bOnlyCreateRandomGangMembersE:byte
extern _ZN11CPopulation20MaxNumberOfPedsInUseE:byte
extern _ZN11CPopulation10ms_nNumCopE:byte
extern _ZN11CPopulation11ms_nNumGangE:byte
extern _ZN11CPopulation13LoadCarGroupsEv:near
extern _ZN11CPopulation13LoadPedGroupsEv:near
extern _ZN11CPopulation13m_bIsHospitalE:byte
extern _ZN11CPopulation13ms_nTotalPedsE:byte
extern _ZN11CPopulation14ms_nNumCivMaleE:byte
extern _ZN11CPopulation16bInPoliceStationE:byte
extern _ZN11CPopulation16ms_nNumCivFemaleE:byte
extern _ZN11CPopulation16ms_nNumEmergencyE:byte
extern _ZN11CPopulation16ms_nTotalCivPedsE:byte
extern _ZN11CPopulation17ms_nTotalGangPedsE:byte
extern _ZN11CPopulation20PedDensityMultiplierE:byte
extern _ZN11CPopulation20ms_nTotalMissionPedsE:byte
extern _ZN11CPopulation23m_AllRandomPedsThisTypeE:byte
extern _ZN11CPopulation23m_bDontCreateRandomCopsE:byte
extern _ZN11CPopulation24m_CountDownToPedsAtStartE:byte
extern _ZN11CPopulation25NumberOfPedsInUseInteriorE:byte
extern _ZN11CPopulation25ms_nTotalCarPassengerPedsE:byte
extern _ZN11CPopulation30m_bDontCreateRandomGangMembersE:byte
extern unk_c0fcb5:byte
public _ZN11CPopulation10InitialiseEv
.text segment byte public use32 'CODE'
_ZN11CPopulation10InitialiseEv:
xor edx, edx
push edi
xor eax, eax
mov ecx, 0Ah
mov edi, offset _ZN11CPopulation11ms_nNumGangE
mov dword ptr ds:[_ZN11CPopulation14ms_nNumCivMaleE], edx
mov dword ptr ds:[_ZN11CPopulation16ms_nNumCivFemaleE], edx
mov dword ptr ds:[_ZN11CPopulation10ms_nNumCopE], edx
mov dword ptr ds:[_ZN11CPopulation16ms_nNumEmergencyE], edx
rep stosd
mov dword ptr ds:[_ZN11CPopulation25ms_nTotalCarPassengerPedsE], edx
mov dword ptr ds:[_ZN11CPopulation16ms_nTotalCivPedsE], edx
mov dword ptr ds:[_ZN11CPopulation17ms_nTotalGangPedsE], edx
mov dword ptr ds:[_ZN11CPopulation13ms_nTotalPedsE], edx
mov dword ptr ds:[_ZN11CPopulation20ms_nTotalMissionPedsE], edx
mov byte ptr ds:[_ZN11CPopulation24m_CountDownToPedsAtStartE], 5
mov byte ptr ds:[_ZN11CPopulation13m_bIsHospitalE], dl
mov dword ptr ds:[_ZN11CPopulation20PedDensityMultiplierE], 03F800000h
mov dword ptr ds:[_ZN11CPopulation23m_AllRandomPedsThisTypeE], 0FFFFFFFFh
mov dword ptr ds:[_ZN11CPopulation20MaxNumberOfPedsInUseE], 019h
mov dword ptr ds:[_ZN11CPopulation25NumberOfPedsInUseInteriorE], 028h
mov byte ptr ds:[_ZN11CPopulation16bInPoliceStationE], dl
mov byte ptr ds:[_ZN11CPopulation30m_bDontCreateRandomGangMembersE], dl
mov byte ptr ds:[_ZN11CPopulation30m_bOnlyCreateRandomGangMembersE], dl
mov byte ptr ds:[_ZN11CPopulation23m_bDontCreateRandomCopsE], dl
mov byte ptr ds:[unk_c0fcb5], dl
call near ptr _ZN11CPopulation13LoadPedGroupsEv
pop edi
jmp near ptr _ZN11CPopulation13LoadCarGroupsEv
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
