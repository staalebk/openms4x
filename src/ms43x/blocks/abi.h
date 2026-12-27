/* C166 entry contract for edits inside an existing C function. The caller
 * already owns the register bank, stack, data pages and condition codes.
 * A closing brace falls through to the next linked instruction. Explicit
 * returns restore the far caller. Tail transfers keep the current frame.
 *
 * The host compiler checks the C types. The fixed-register backend sees
 * the same preprocessed bodies with the target primitives left intact. */
#ifndef MS43X_LOWER
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef union {
    u16 word;
    u8 low;
    struct {
        u16 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1;
        u16 b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, b15:1;
    };
} reg16;
extern volatile reg16 bank[16];
extern volatile reg16 *data_word(u16 address);
extern volatile u8 *data_byte(u16 address);
#define MEM16(a) (data_word(a)->word)
#define MEM8(a) (*data_byte(a))
#define BIT(a, n) (data_word(a)->b##n)
#define BLOCK(address, name) void block_##name(void)
#define ROUTINE(address, name) void name(void)
extern void prefer_next(u16);
#define r0 bank[0].word
#define rl0 bank[0].low
#define r1 bank[1].word
#define rl1 bank[1].low
#define r2 bank[2].word
#define rl2 bank[2].low
#define r3 bank[3].word
#define rl3 bank[3].low
#define r4 bank[4].word
#define rl4 bank[4].low
#define r5 bank[5].word
#define rl5 bank[5].low
#define r6 bank[6].word
#define rl6 bank[6].low
#define r7 bank[7].word
#define rl7 bank[7].low
#define r8 bank[8].word
#define r9 bank[9].word
#define r10 bank[10].word
#define r11 bank[11].word
#define r12 bank[12].word
#define r13 bank[13].word
#define r14 bank[14].word
#define r15 bank[15].word
extern volatile struct {
    _Bool equal, unequal, below, above, at_most, at_least, negative, nonnegative, overflow;
} flags;
extern volatile u32 product;
extern const u16 ZEROS, ONES;
extern volatile u16 P7, P8, CC6IC, CC23IC, CC29IC, CCM7, BUSCON4;
extern volatile reg16 port7, port8, cc6ic;
extern u8 lookup8(u32, u16, u16), interpolate(u32, u8, u8, s8);
extern void invoke(u32, u16, u16, ...);
extern void call(u32), resume(u32), resume_long(u32), resume_far(u32);
extern void save(u16), save_context(u16), restore_context(void);
extern u16 restore(void);
extern void interrupt_return(void), idle_slots(u16);
extern void compare8(u8, u8), compare16(u16, u16);
extern void update_low(volatile u16 *, u8, u8), update_high(volatile u16 *, u8, u8);
#else
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;
typedef signed int s16;
typedef unsigned long u32;
typedef signed long s32;
#define BLOCK(address, name) void block_##name##_##address(void)
typedef unsigned int reg16;
#define ROUTINE(address, name) void routine_##name##_##address(void)
#endif
