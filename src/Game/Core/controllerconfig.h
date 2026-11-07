// Partial: declarations are added as decompiled units need them.
#pragma once

#include "dma.h"
#include <rwcore.h>

// the classic controls' actions, as the controller setup screen lists them
enum
{
    CONT_FIRE,
    CONT_FIRE_ALT,
    CONT_NEXT_WEP,
    CONT_PREV_WEP,
    CONT_FORWARD,
    CONT_BACKWARD,
    CONT_LEFT,
    CONT_RIGHT,
    CONT_UP,
    CONT_DOWN,
    CONT_CONVERSATION_YES,
    CONT_CONVERSATION_NO,
    CONT_GROUP_CONTROL_FWD,
    CONT_GROUP_CONTROL_BWD,
    CONT_ZOOM_IN,
    CONT_ZOOM_OUT,
    CONT_VEHICLE_ENTER_EXIT,
    CONT_CHANGE_RADIO_STATION_UP,
    CONT_CHANGE_RADIO_STATION_DN,
    CONT_RADIO_TRACK_SKIP,
    CONT_HORN,
    CONT_SUBMISSIONS,
    CONT_CAMERA,
    CONT_JUMPING,
    CONT_SPRINT,
    CONT_HANDBRAKE,
    CONT_TARGET,
    CONT_DUCK,
    CONT_ANSWER_PHONE,
    CONT_WALK,
    CONT_TURRETLEFT,
    CONT_TURRETRIGHT,
    CONT_TURRETUP,
    CONT_TURRETDOWN,
    CONT_LOOKBEHIND,
    CONT_MOUSELOOK,
    CONT_LOOKLEFT,
    CONT_LOOKRIGHT,
    CONT_1RST_PERSON_LOOK_UP,
    CONT_1RST_PERSON_LOOK_DN,
    CONT_NEXT_TARGET,
    CONT_PREV_TARGET,
    CONT_CAM_CENTRE,
    NUM_OF_CLASSIC_ACTIONS,
};

enum e_ControllerAction
{
    PED_FIREWEAPON,
    PED_FIREWEAPON_ALT,
    PED_CYCLE_WEAPON_RIGHT,
    PED_CYCLE_WEAPON_LEFT,
    GO_FORWARD,
    GO_BACK,
    GO_LEFT,
    GO_RIGHT,
    PED_SNIPER_ZOOM_IN,
    PED_SNIPER_ZOOM_OUT,
    VEHICLE_ENTER_EXIT,
    CAMERA_CHANGE_VIEW_ALL_SITUATIONS,
    PED_JUMPING,
    PED_SPRINT,
    PED_LOOKBEHIND,
    PED_DUCK,
    PED_ANSWER_PHONE,
    PED_WALK,
    VEHICLE_FIREWEAPON,
    VEHICLE_FIREWEAPON_ALT,
    VEHICLE_STEER_LEFT,
    VEHICLE_STEER_RIGHT,
    VEHICLE_STEER_UP,
    VEHICLE_STEER_DOWN,
    VEHICLE_ACCELERATE,
    VEHICLE_BRAKE,
    VEHICLE_RADIO_STATION_UP,
    VEHICLE_RADIO_STATION_DOWN,
    VEHICLE_RADIO_TRACK_SKIP,
    VEHICLE_HORN,
    TOGGLE_SUBMISSIONS,
    VEHICLE_HANDBRAKE,
    PED_1RST_PERSON_LOOK_LEFT,
    PED_1RST_PERSON_LOOK_RIGHT,
    VEHICLE_LOOKLEFT,
    VEHICLE_LOOKRIGHT,
    VEHICLE_LOOKBEHIND,
    VEHICLE_MOUSELOOK,
    VEHICLE_TURRETLEFT,
    VEHICLE_TURRETRIGHT,
    VEHICLE_TURRETUP,
    VEHICLE_TURRETDOWN,
    PED_CYCLE_TARGET_LEFT,
    PED_CYCLE_TARGET_RIGHT,
    PED_CENTER_CAMERA_BEHIND_PLAYER,
    PED_LOCK_TARGET,
    NETWORK_TALK,
    CONVERSATION_YES,
    CONVERSATION_NO,
    GROUP_CONTROL_FWD,
    GROUP_CONTROL_BWD,
    PED_1RST_PERSON_LOOK_UP,
    PED_1RST_PERSON_LOOK_DOWN,
};

enum eMouseButtons
{
    NO_BUTTON,
    LEFT_MS_BUTTON,
    MIDDLE_MS_BUTTON,
    RIGHT_MS_BUTTON,
    WHEEL_MS_UP,
    WHEEL_MS_DOWN,
    FIRST_MS_X_BUTTON,
    SECOND_MS_X_BUTTON,
};

enum eControllerType
{
    KEYBOARD,
    OPTIONAL_EXTRA_KEY,
    MOUSE,
    JOY_STICK,
};

enum eContSetOrder
{
    NO_ORDER_SET,
    FIRST,
    SECOND,
    THIRD,
    FOURTH,
};

const int NUM_OR_ORDER_STATES = 5;
const int MAX_WAYS_OF_CONTROL = 4;

enum eJOY_BUTTONS
{
    NO_JOYBUTTONS,
    JOYBUTTON_ONE,
    JOYBUTTON_TWO,
    JOYBUTTON_THREE,
    JOYBUTTON_FOUR,
    JOYBUTTON_FIVE,
    JOYBUTTON_SIX,
    JOYBUTTON_SEVEN,
    JOYBUTTON_EIGHT,
    JOYBUTTON_NINE,
    JOYBUTTON_TEN,
    JOYBUTTON_ELEVEN,
    JOYBUTTON_TWELVE,
    JOYBUTTON_THIRTEEN,
    JOYBUTTON_FOURTEEN,
    JOYBUTTON_FIFTHTEEN,
    JOYBUTTON_SIXTEEN,
};

class CControllerConfigManager
{
public:
    eJOY_BUTTONS GetJoyButtonJustDown();
    void ClearSettingsAssociatedWithAction(e_ControllerAction Action, eControllerType ArrayToEnter);
    void ReinitControls();
    bool GetIsActionAButtonCombo(e_ControllerAction Action);
    char *GetButtonComboText(e_ControllerAction Action);
    char *GetControllerSettingTextWithOrderNumber(e_ControllerAction Action, eContSetOrder OrderSet);
    void SetControllerKeyAssociatedWithAction(e_ControllerAction Action, Int32 RwKeyCode,
                                              eControllerType ControllerArraytoEnter);
    Int32 GetControllerKeyAssociatedWithAction(e_ControllerAction Action, eControllerType ControllerArraytoEnter);
    void DeleteMatchingActionInitiators(e_ControllerAction Action, RwInt32 KeyToBeChecked,
                                        eControllerType ControllerArraytoEnter);
    void SaveSettings(int FileHandle);
    bool LoadSettings(int FileHandle);
};

extern CControllerConfigManager ControlsManager;
