# Unk7F0BE9A4 (`TUnk7F0BE9A4`, OpenToshi's `AGndMotorComponent`)

Everything matches except `ResolveAABBCollisions` (`fn_7F0C1314`): its frame has
16 bytes at 0x18 that nothing touches. OpenToshi's version declares `TVector4
vNormal;` there; with that unused local the function is `VERIFIED`, and all of
the unit's code and data match. It is left out because of the "no padding
locals" rule, so the unit can't be linked yet.
