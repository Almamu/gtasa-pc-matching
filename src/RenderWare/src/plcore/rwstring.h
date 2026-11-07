#pragma once

#include <rwcore.h>

/* Partial: what rwstring.c's users need that the SDK headers don't declare */

/* functions (defined in rwstring.c) */
RwBool _rwStringOpen(void);
void _rwStringClose(void);
RwBool _rwStringDestroy(RwChar *string);
RwUInt32 _rwStringStreamGetSize(const RwChar *string);
const RwChar *_rwStringStreamWrite(const RwChar *string, RwStream *stream);
RwChar *_rwStringStreamFindAndRead(RwChar *string, RwStream *stream);
