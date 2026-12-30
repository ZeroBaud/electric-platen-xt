#ifndef EP_SMALL_MATH_H
#define EP_SMALL_MATH_H
/* Products and quotients of numbers with 16 bits, and what else compiled C does slowly on an 8088. A 386 does each with one instruction, but compiled C for 16-bit DOS calls a
   function with a few dozen. The C here is for other systems, and says exactly what the assembly does. */
#include <stdint.h>

#ifdef __WATCOMC__
/* first * second, with all 32 bits. */
int32_t product_of(int first, int second);
#pragma aux product_of = "imul dx" parm [ax] [dx] value [dx ax];
/* The quotient must fit in 16 bits. */
int quotient_of(int32_t number, int divisor);
#pragma aux quotient_of = "idiv bx" parm [dx ax] [bx] value [ax] modify [dx];
/* first * second / divisor for numbers without a sign; the quotient must fit as well. */
unsigned part_of_product(unsigned first, unsigned second, unsigned divisor);
#pragma aux part_of_product = "mul dx" "div bx" parm [ax] [dx] [bx] value [ax] modify [dx];
unsigned rest_of_product(unsigned first, unsigned second, unsigned divisor);
#pragma aux rest_of_product = "mul dx" "div bx" parm [ax] [dx] [bx] value [dx] modify [ax];

/* An 8088 shifts by one bit at a time, and for 32 bits the compiler makes that a loop. Whole bytes are moved here instead. */
/* place / 512: the page of a file that holds a place. */
uint32_t page_of_place(uint32_t place);
#pragma aux page_of_place = "mov al, ah" "mov ah, dl" "mov dl, dh" "xor dh, dh" "shr dx, 1" "rcr ax, 1" parm [dx ax] value [dx ax];
/* page * 512: where a page begins. */
uint32_t place_of_page(uint32_t page);
#pragma aux place_of_page = "mov dh, dl" "mov dl, ah" "mov ah, al" "xor al, al" "shl ax, 1" "rcl dx, 1" parm [dx ax] value [dx ax];
/* page * 128, for the pages of formats in a Word file, of which there are fewer than 2^24. */
uint32_t place_of_format_page(uint32_t page);
#pragma aux place_of_format_page = "mov dh, dl" "mov dl, ah" "mov ah, al" "xor al, al" "shr dx, 1" "rcr ax, 1" parm [dx ax] value [dx ax];
/* Numbers as Word stores them, the lowest byte first. That is how the processor reads them, at any address. */
#define number16(bytes) (*(const uint16_t *)(bytes))
#define number32(bytes) (*(const uint32_t *)(bytes))
#else
static inline int32_t product_of(int first, int second) { return (int32_t)first * second; }
static inline int quotient_of(int32_t number, int divisor) { return (int)(number / divisor); }
static inline unsigned part_of_product(unsigned first, unsigned second, unsigned divisor) { return first * second / divisor; }
static inline unsigned rest_of_product(unsigned first, unsigned second, unsigned divisor) { return first * second % divisor; }
static inline uint32_t page_of_place(uint32_t place) { return place / 512; }
static inline uint32_t place_of_page(uint32_t page) { return page * 512; }
static inline uint32_t place_of_format_page(uint32_t page) { return page * 128; }
static inline unsigned number16(const uint8_t *bytes) { return bytes[0] | (unsigned)bytes[1] << 8; }
static inline uint32_t number32(const uint8_t *bytes) { return number16(bytes) | (uint32_t)number16(bytes + 2) << 16; }
#endif
#endif
