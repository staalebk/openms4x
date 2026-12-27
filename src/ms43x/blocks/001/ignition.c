/* Timing selection, correction and state transitions. */
#include "../abi.h"

#define maf_high MEM8(0xE33B)

BLOCK(0x2FF6C, ignition_2ff6c)
{
    compare8(rl4, maf_high);
}
