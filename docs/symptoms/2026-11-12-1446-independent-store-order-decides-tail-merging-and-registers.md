# The order of two independent stores decides tail merging and register choice

Family: order

**Symptom:** a draft whose code is right statement for statement still differs throughout. Each case of a switch keeps
its own copy of a shared bank request, or a value takes a different callee-saved register for the whole function,
although every statement is there and in a sensible order.

**Try:** swap adjacent statements that don't depend on each other, and move each simple statement to the other
positions in its block, even member stores of plain values. In `CAEVehicleAudioEntity::Initialise` (4f7670), setting
`m_DummyEngineBank` before `m_PlayerEngineBank` in every case of the audio-type switch gave the original's merged tails,
as its aircraft cases already had it: 72 differing instructions to a match. In `CAEDoorAudioEntity::PlayDoorSound`
(4dc6d0), `vSoundPosition = CVector(0, 1, 0);` written before `bFrontend = true;` gave the original's four saved
registers: 40 to a match. Swapping one pair took `CAEBankLoader::readAudioStreams` from 117 to 25. Batch-compiling every
swap and move of a draft (helpers/gp3b/gen.py, `swap` and `move` generators) found all three in minutes. Read each
variant before keeping it: the generators also produce moves that change what the code means.
