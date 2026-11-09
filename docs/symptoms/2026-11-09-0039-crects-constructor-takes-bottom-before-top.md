# CRect's constructor takes the bottom before the top

Family: game

**Symptom:** a `CRect(...)` temporary passed to `CSprite2d::DrawRect` comes out with its fields stored in another order
and other registers than the original's, though every value is right. `CCamera::DrawBordersForWideScreen` (514860, #26).

**Try:** Rect.h's constructor is `CRect(left, bottom, right, top)`, storing them in that order, and the field at +4
(`top`) is the smaller screen y, as `GetScreenRect` fills it. PC's upper border is `CRect(-5.0f, screenRect.top,
RsGlobal.screenWidth + 5, -5.0f)`, from -5 down to the rect's top; written with the y values the other way round, the
bytes differ.
