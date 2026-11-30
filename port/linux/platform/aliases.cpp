// Functions the matching build gives another function's code (config/aliases/: a name of the game's, linked to the
// label of a function it shares an address with). The port has no labels, so each is a call to the function whose
// code it is. The ones the port's link asks for:
//  - CPed::GetWantedLevel is CPlayerPed::GetWantedLevel (41be60, config/aliases/Game/Core/Crime.csv);
//  - CMessages::AddMessage's GxtChar overload is the char one (69f0b0, config/aliases/Game/Control/phones.csv): PC's
//    text is 8-bit, phones.cpp's strings are only typed GxtChar;
//  - CAEMP3BankLoader's constructor and destructor are CAEBankLoader's (4dfb10, 4dfb20,
//    config/aliases/Game/Audio/AEAudioHardwarePC.csv), which AEAudioHardwarePC.cpp's Initialise and Terminate call:
//    empty bodies, whose base calls are that code.
#include "Audio/AEMP3BankLoader.h"
#include "Peds/PlayerPed.h"
#include "Text/messages.h"

Int32 CPed::GetWantedLevel() { return static_cast<CPlayerPed *>(this)->GetWantedLevel(); }

void CMessages::AddMessage(GxtChar *pText, UInt32 Duration, UInt16 Colour, bool bAddToPrevBriefs)
{
    AddMessage((char *)pText, Duration, Colour, bAddToPrevBriefs);
}

CAEMP3BankLoader::CAEMP3BankLoader() {}
CAEMP3BankLoader::~CAEMP3BankLoader() {}
