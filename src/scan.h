#ifndef EP_SCAN_H
#define EP_SCAN_H
/* Going through letters, which is most of the work of breaking lines. On DOS this is assembly language, which
   goes through a word about one and a half times as fast as compiled C on a slow 386. The C here is for other systems, and says exactly what the assembly does. */
#include <stdint.h>

/* How many bytes from the first on are above a space: the rest of a word. At most `count`. */
unsigned scan_word(const uint8_t *bytes, unsigned count);
/* How many bytes come before the first one that can end a paragraph, a line feed or a break; `count` if there is none. */
unsigned scan_to_mark(const uint8_t *bytes, unsigned count);

/* Counts printable bytes, including spaces, before a control byte. */
unsigned scan_printable(const uint8_t *bytes, unsigned count);

/* Last space's offset plus one in ordinary bytes, or zero if there is none. */
unsigned scan_last_space(const uint8_t *bytes, unsigned count);

/* The same backwards: how many bytes are left up to and with the last line feed or break, or 0 if there is none. */
unsigned scan_back_to_mark(const uint8_t *bytes, unsigned count);
/* How many of the bytes are spaces. */
unsigned scan_count_spaces(const uint8_t *bytes, unsigned count); /* There must be no control bytes among them. */

/* How many bytes from the first on are from 20h to 7Eh: those that printer_ready_widths() has widths for. */
unsigned scan_ascii(const uint8_t *bytes, unsigned count);

/* Fits ASCII widths within room; low word is count, high word is width used.
   Room is at most 32767. Subtract before adding, so even a 65535-unit
   letter cannot wrap the 16-bit sum; accepted sums never exceed room. */
uint32_t scan_widths(const uint8_t *bytes, const uint16_t *table, unsigned count, unsigned room);

/* Goes through byte strings that stand one behind the other, each after a byte with its length, to the first one with this length.
   The low word is how many bytes it went on, the high word how many strings are left, with the one found; 0 if there is none. */
uint32_t scan_lengths(const uint8_t *strings, unsigned count, unsigned length);

/* How many bytes from the first on are of the kind `first` or the next one, by a table with the kind of each of the 256 bytes. */
unsigned scan_kinds(const uint8_t *bytes, const uint8_t *kinds, unsigned count, uint8_t first);

/* How many bytes come before the first one that is `letter`; `count` if there is none. */
unsigned scan_for(const uint8_t *bytes, unsigned count, uint8_t letter);

/* How many bytes from the first on are `least` or above, but not 7Fh. */
unsigned scan_plain(const uint8_t *bytes, unsigned count, uint8_t least);

/* How many numbers come before the first one that is `wanted`; `count` if there is none. */
unsigned scan_numbers(const uint16_t *numbers, unsigned count, uint16_t wanted);

#ifdef __WATCOMC__
/* ES:DI points at text; CX is bytes left; DX keeps the original count, then the result.
   Taking 20h away makes control bytes large too, so one compare is enough. */
#pragma aux scan_ascii = \
    "mov dx, cx" \
    "jcxz finished" \
    "next: mov al, es:[di]" \
    "sub al, 20h" \
    "cmp al, 5Eh" \
    "ja found" \
    "inc di" \
    "loop next" \
    "found: sub dx, cx" \
    "finished:" \
    __parm [__es __di] [__cx] __value [__dx] __modify __exact [__ax __cx __dx __di];

/* ES:DI is text, DS:SI the alphabet, CX remaining bytes, BX remaining room.
   BP is saved on the stack and holds the original count; DX accumulates width; AX indexes a letter.
   Reject non-ASCII bytes, compare a width before subtracting room, then
   advance text. Return consumed count in AX and width in DX (8088 only). */
#pragma aux scan_widths = \
    "push bp" \
    "mov bp, cx" \
    "xor dx, dx" \
    "jcxz finished" \
    "next: xor ax, ax" \
    "mov al, es:[di]" \
    "sub ax, 32" \
    "cmp ax, 94" \
    "ja finished" \
    "shl ax, 1" \
    "push bx" \
    "mov bx, ax" \
    "mov ax, [bx+si]" \
    "pop bx" \
    "cmp ax, bx" \
    "ja finished" \
    "sub bx, ax" \
    "add dx, ax" \
    "inc di" \
    "loop next" \
    "finished: mov ax, bp" \
    "sub ax, cx" \
    "pop bp" \
    __parm [__es __di] [__ds __si] [__cx] [__bx] __value [__dx __ax] __modify __exact [__ax __bx __cx __dx __di];

/* ES:DI points at text; CX is bytes left, and at the end the result. BX goes from the last byte down.
   0Ah is the line feed and 0Ch the break; most bytes are above both, so one compare is enough for them. */
#pragma aux scan_back_to_mark = \
    "jcxz finished" \
    "lea bx, [di-1]" \
    "add bx, cx" \
    "next: mov al, es:[bx]" \
    "cmp al, 0Ch" \
    "ja other" \
    "je finished" \
    "cmp al, 0Ah" \
    "je finished" \
    "other: dec bx" \
    "loop next" \
    "finished:" \
    __parm [__es __di] [__cx] __value [__cx] __modify __exact [__ax __bx __cx];

/* ES:DI points at text; CX is bytes left; AX counts. A compare sets the carry for a byte below 21h, and none here is below a space
   but control bytes, which callers leave out. So the carry is added without a jump. */
#pragma aux scan_count_spaces = \
    "xor ax, ax" \
    "jcxz finished" \
    "next: cmp byte ptr es:[di], 21h" \
    "adc ax, 0" \
    "inc di" \
    "loop next" \
    "finished:" \
    __parm [__es __di] [__cx] __value [__ax] __modify __exact [__ax __cx __di];

/* ES:DI points at text and CX is its length. A space is mostly near the end, so it looks from there: the string instruction
   goes backwards until it finds one, and leaves in CX how many bytes are before it. MOV and CLD keep the flag that says so. */
#pragma aux scan_last_space = \
    "mov ax, cx" \
    "jcxz finished" \
    "add di, cx" \
    "dec di" \
    "mov al, 20h" \
    "std" \
    "repne scasb" \
    "cld" \
    "mov ax, 0" \
    "jne finished" \
    "mov ax, cx" \
    "inc ax" \
    "finished:" \
    __parm [__es __di] [__cx] __value [__ax] __modify __exact [__ax __cx __di];

/* ES:SI goes through the text, four bytes to a turn; DX is its start, BX the one to three bytes that are left then. */
#pragma aux scan_printable = \
    "mov dx, si" \
    "mov bx, cx" \
    "and bx, 3" \
    "shr cx, 1" \
    "shr cx, 1" \
    "jcxz rest" \
    "next:" \
    "lods byte ptr es:[si]" \
    "cmp al, 20h" \
    "jb low" \
    "lods byte ptr es:[si]" \
    "cmp al, 20h" \
    "jb low" \
    "lods byte ptr es:[si]" \
    "cmp al, 20h" \
    "jb low" \
    "lods byte ptr es:[si]" \
    "cmp al, 20h" \
    "jb low" \
    "loop next" \
    "rest: mov cx, bx" \
    "jcxz finished" \
    "more: lods byte ptr es:[si]" \
    "cmp al, 20h" \
    "jb low" \
    "loop more" \
    "inc si" \
    "low: dec si" \
    "finished: sub si, dx" \
    __parm [__es __si] [__cx] __value [__si] __modify __exact [__ax __bx __cx __dx __si];

/* ES:DI points at text; CX is bytes left; AX keeps the original count, then the result. */
#pragma aux scan_word = \
    "mov ax, cx" \
    "jcxz finished" \
    "next: cmp byte ptr es:[di], 20h" \
    "jbe found" \
    "inc di" \
    "dec cx" \
    "jnz next" \
    "found: sub ax, cx" \
    "finished:" \
    __parm [__es __di] [__cx] __value [__ax] __modify __exact [__ax __cx __di];
/* ES:SI goes through the text, four bytes to a turn, which halves the time on an 8088; BX is the end of it, DX its start.
   0Ah is the line feed and 0Ch the break; most bytes are above both, so one compare is enough for them. After another low byte,
   such as a tab, it begins anew behind it. */
#pragma aux scan_to_mark = \
    "mov dx, si" \
    "mov bx, si" \
    "add bx, cx" \
    "again: mov cx, bx" \
    "sub cx, si" \
    "shr cx, 1" \
    "shr cx, 1" \
    "jcxz rest" \
    "next:" \
    "lods byte ptr es:[si]" \
    "cmp al, 0Ch" \
    "jbe low" \
    "lods byte ptr es:[si]" \
    "cmp al, 0Ch" \
    "jbe low" \
    "lods byte ptr es:[si]" \
    "cmp al, 0Ch" \
    "jbe low" \
    "lods byte ptr es:[si]" \
    "cmp al, 0Ch" \
    "jbe low" \
    "loop next" \
    "rest: cmp si, bx" \
    "je finished" \
    "lods byte ptr es:[si]" \
    "cmp al, 0Ch" \
    "ja rest" \
    "low: cmp al, 0Ch" \
    "je found" \
    "cmp al, 0Ah" \
    "jne again" \
    "found: dec si" \
    "finished: sub si, dx" \
    __parm [__es __si] [__cx] __value [__si] __modify __exact [__ax __bx __cx __dx __si];

/* ES:DI goes through the formats, CX counts those left, AL is the length that is looked for. BH stays 0. */
#pragma aux scan_lengths = \
    "mov dx, di" \
    "xor bx, bx" \
    "jcxz finished" \
    "next: mov bl, es:[di]" \
    "cmp bl, al" \
    "je finished" \
    "inc di" \
    "add di, bx" \
    "loop next" \
    "finished: sub di, dx" \
    __parm [__es __di] [__cx] [__ax] __value [__cx __di] __modify __exact [__bx __cx __dx __di];

/* ES:SI goes through the text, DS:BX is the table, CX counts the bytes left, AH is the first kind, DX keeps the original count. */
#pragma aux scan_kinds = \
    "mov dx, cx" \
    "jcxz finished" \
    "next: lods byte ptr es:[si]" \
    "xlat" \
    "sub al, ah" \
    "cmp al, 1" \
    "ja finished" \
    "loop next" \
    "finished: sub dx, cx" \
    __parm [__es __si] [__ds __bx] [__cx] [__ah] __value [__dx] __modify __exact [__ax __cx __dx __si];

/* DX keeps the original count, then the result. After a hit CX counts the bytes behind it. */
#pragma aux scan_for = \
    "mov dx, cx" \
    "jcxz finished" \
    "cld" \
    "repne scasb" \
    "jne finished" \
    "inc cx" \
    "sub dx, cx" \
    "finished:" \
    __parm [__es __di] [__cx] [__al] __value [__dx] __modify __exact [__cx __dx __di];

/* AH is the lowest byte that counts. */
#pragma aux scan_plain = \
    "mov dx, cx" \
    "jcxz finished" \
    "next: lods byte ptr es:[si]" \
    "cmp al, ah" \
    "jb finished" \
    "cmp al, 7Fh" \
    "je finished" \
    "loop next" \
    "finished: sub dx, cx" \
    __parm [__es __si] [__cx] [__ah] __value [__dx] __modify __exact [__ax __cx __dx __si];

/* The same as scan_for, with words. */
#pragma aux scan_numbers = \
    "mov dx, cx" \
    "jcxz finished" \
    "cld" \
    "repne scasw" \
    "jne finished" \
    "inc cx" \
    "sub dx, cx" \
    "finished:" \
    __parm [__es __di] [__cx] [__ax] __value [__dx] __modify __exact [__cx __dx __di];
#endif
#endif
