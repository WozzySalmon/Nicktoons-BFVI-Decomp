# game/Unk7F0C50AC: the entity system (`TUnk7F0C54F4`)

32 of 33 functions match.

- `fn_7F0C538C` (take an entity out): 4 instructions. The original keeps a zero
  in `r11` for the loop's first test and for the stored 0, next to `i` in `r10`.
  Its twin `fn_7F0C52E8` matches with the inline test `IsValidFlags(i)`.
