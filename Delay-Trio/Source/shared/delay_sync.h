/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ESC_DELAY_SYNC_H
#define ESC_DELAY_SYNC_H
#include "opus_plugin.h"

enum { DELAY_SYNC_MASK=0xfc00, DELAY_SYNC_ON=0x8000, DELAY_SYNC_INDEX=0x7c00,
       DELAY_SYNC_COUNT=19, DELAY_SYNC_DEFAULT=9, DELAY_MAX_SAMPLES=44100 };

/* 96 clock ticks to a beat. This is the same division order as TILT. */
static const unsigned short delay_ticks[DELAY_SYNC_COUNT]={
 768,576,512,384,288,256,192,144,128,96,72,64,48,36,32,24,18,16,12
};
static const char *const delay_divisions[DELAY_SYNC_COUNT]={
 "2/1","1/1d","1/1t","1/1","1/2d","1/2t","1/2","1/4d","1/4t","1/4",
 "1/8d","1/8t","1/8","1/16d","1/16t","1/16","1/32d","1/32t","1/32"
};
static inline unsigned delay_division(unsigned packed)
{
 unsigned index=(packed&DELAY_SYNC_INDEX)>>10;
 return index && index<=DELAY_SYNC_COUNT?index-1:DELAY_SYNC_DEFAULT;
}
static inline short delay_step_division(unsigned packed,int detents)
{
 int index=(int)delay_division(packed)-detents;
 if(index<0)index=0;
 if(index>=DELAY_SYNC_COUNT)index=DELAY_SYNC_COUNT-1;
 return (short)((packed&~DELAY_SYNC_INDEX)|((unsigned)(index+1)<<10));
}
static inline unsigned delay_sync_samples(unsigned packed)
{
 struct opus_tempo tempo={.size=sizeof tempo};
 opus_tempo(&tempo);
 /* Round to 0.01 BPM to keep the 44.1 kHz conversion in 32 bits. */
 unsigned bpm=tempo.mbpm/10u+(tempo.mbpm%10u>=5u);
 if(!bpm)bpm=12000u;
 return (2756250u*delay_ticks[delay_division(packed)]+bpm/2u)/bpm;
}
static inline int delay_effective_time(unsigned packed,int millis_samples)
{
 if(!(packed&DELAY_SYNC_ON))return millis_samples;
 unsigned samples=delay_sync_samples(packed);
 return samples<44u?44:samples>DELAY_MAX_SAMPLES?DELAY_MAX_SAMPLES:(int)samples;
}
#endif
