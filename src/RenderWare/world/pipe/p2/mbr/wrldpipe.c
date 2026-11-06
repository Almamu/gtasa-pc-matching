#include "wrldpipe.h"

/* defined in the D3D9 driver, still in asm */
extern RwBool _rpD3D9LightPluginAttach(void);
extern RwBool _rpD3D9UsageFlagPluginAttach(void);
extern void D3D9WorldRestoreCallback(void);

/* the restore callback that was set before this one, which D3D9WorldRestoreCallback calls first */
extern rwD3D9DeviceRestoreCallBack unk_c9251c;

RwBool _rxWorldDevicePluginAttach(void)
{
    RwBool result;

    result = (_rpD3D9LightPluginAttach() && _rpD3D9UsageFlagPluginAttach());

    unk_c9251c = _rwD3D9DeviceGetRestoreCallback();
    _rwD3D9DeviceSetRestoreCallback(D3D9WorldRestoreCallback);

    return result;
}
