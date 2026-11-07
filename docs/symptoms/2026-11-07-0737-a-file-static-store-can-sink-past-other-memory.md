# A store to a file static moves later than one to a class static

Family: data

**Symptom:** everything's right but one store to a global, which ours does straight after the load and the original
does a few instructions later, after an unrelated `inc [reg + n]`.

**Try:** make the global a file `static` rather than a class member or an extern. `cl` knows nothing else can reach a
static whose address isn't taken, so its store isn't ordered against writes through pointers and the scheduler moves it.

Seen in `CAutomobile::CustomCarPlate_BeforeRenderingStart` (`6a2f00`): as `CAutomobile::pOldMatTexture` the store comes
before `RwTextureAddRef`'s `inc`, and six rewrites of the source didn't move it. As `static RwTexture *pOldMatTexture;`,
which is what Android's file has, it matched at once with Android's own two lines.
