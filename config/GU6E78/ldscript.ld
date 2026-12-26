/*
 * Linker script for ngcld (SN Systems ProDG linker, GNU ld syntax).
 *
 * .vmtext is the code the game keeps in files/vmtext.bin and maps at
 * 0x7F004000 with Nintendo's VM library. tools/vmdol.py splits it back out of
 * the linked DOL.
 *
 * The rest reproduces the retail main.dol. .bss sits before the small-data
 * sections. The startup code sets r13 = _SDA_BASE_ (.sdata + 0x8000) and
 * r2 = r13 + 0x10000; .sdata2 is reached through r13 too.
 */
ENTRY(__start)

SECTIONS
{
	. = 0x7F004000;
	_vmtext_start = .; /* game/initvm loads the code from here */
	.vmtext : { *(.vmtext) }
	/* GCC constructor/destructor lists: -1, pointers in link order, 0. */
	. = ALIGN(32);
	.ctors : { *(.ctors) }
	. = ALIGN(32);
	.dtors : { *(.dtors) }
	_vmtext_end = ALIGN(32); /* to here */

	. = 0x80003100;
	.init : { *(.init) }
	/* The startup files' code comes last, in an order of its own: game/initvm is
	 * in .text, game/DiscErrorText and toshi/TGFX_GC in .text2, although
	 * DiscErrorText's data comes before initvm's (splits.txt, `rename:`). */
	.text : { *(.text) *(.text2) . = ALIGN(32); }
	.rodata : { *(.rodata) }
	.data : { *(.data) }
	.bss : { *(.bss) }
	. = ALIGN(32);
	.sdata : { *(.sdata) }
	.sbss : { *(.sbss) *(.sbss2) }
	. = ALIGN(32);
	.sdata2 : { *(.sdata2) }

	/* Names dtk gives the list starts (Metrowerks' linker defines them itself) */
	_ctors = ADDR(.ctors);
	_dtors = ADDR(.dtors);
	_SDA_BASE_ = ADDR(.sdata) + 0x8000;
	/* The SDK's low-memory globals that the code reads through symbols
	 * (ABS entries in symbols.txt, relocations in config.yml). */
	__OSBusClock = 0x800000F8;
	_SDA2_BASE_ = _SDA_BASE_ + 0x10000;
	/* What __start clears, and the memory after the last section */
	_bss_start = ADDR(.bss);
	_bss_end = ADDR(.bss) + SIZEOF(.bss);
	_sbss_start = ADDR(.sbss);
	_sbss_end = ADDR(.sbss) + SIZEOF(.sbss);
	_stack_end = ALIGN(32);
	_stack_addr = _stack_end + 0x10000;
	__ArenaLo = _stack_addr + 0x20;
}
