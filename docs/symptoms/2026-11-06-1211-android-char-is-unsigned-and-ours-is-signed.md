# Android's char is unsigned and ours is signed

Family: locals

**Symptom:** code taken from Android matches except for `movsx` where the original has `movzx`, on a `char` that's widened,
like the argument of `toupper(*pString++)` in `CKeyGen::GetUppercaseKey`. `char` is unsigned on Android's ARM build, so its
source doesn't show that the value has to be unsigned here. Where only the low byte is used, as in `(crc ^ *data++) & 0xff`, it
makes no difference: the other three functions of `CKeyGen` matched as they were.

**Try:** make the value unsigned. In `GetUppercaseKey` a cast alone changed the registers, and it needed `pString++` as a
statement of its own too. A `uint8` local matched as well, so which of these the original had is unconfirmed (#386), and it's
marked as a FAKEMATCH until then.
