#ifndef EP_PC_SPEED_H
#define EP_PC_SPEED_H
/* How fast this PC is, found out once at the start. Only for telling how long a slow job takes: every PC has the same features. */
#include <stdint.h>
enum { PC_IS_FAST, PC_IS_286, PC_IS_8088 };
extern uint8_t pc_speed;
#endif
