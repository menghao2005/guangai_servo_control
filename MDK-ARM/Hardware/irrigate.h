#ifndef __IRRIGATE_H_
#define __IRRIGATE_H_

#include "servo.h"
#include "main.h"
#include "tim.h"


void A_irrigate(uint32_t time);
void A_i_irrigate(uint32_t time);
void A_r_irrigate(uint32_t time);
void B_i_irrigate (uint32_t time);
void B_r_irrigate(uint32_t time);
void B_irrigate(uint32_t time);
void C_l_irrigate(uint32_t time);
void C_r_irrigate(uint32_t time);
void ABC_region(void);


#endif
