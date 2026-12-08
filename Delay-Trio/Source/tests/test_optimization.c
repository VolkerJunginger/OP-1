/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "delay_dsp.h"
#include "pitch_dsp.h"
#include "bubbler_dsp.h"

void baseline_dl_init(struct dl_state *);
void baseline_dl_set_smooth(int);
void baseline_dl_render_at(struct dl_state *,short *,short *,short *,int,const short *,int,int,int);
void baseline_pd_init(struct pd_state *);
void baseline_pd_render_at(struct pd_state *,short *,short *,short *,const short *,int,int,int);

enum { BLOCKS=3200 };
static short old_ring[DL_SAMPLES],new_ring[DL_SAMPLES];
static short input[BLOCKS][64],right_in[BLOCKS][64];

static void make_input(void)
{
 unsigned random=0x65ce3d41u;
 for(unsigned block=0;block<BLOCKS;++block)for(unsigned i=0;i<64;++i) {
  random=random*1664525u+1013904223u;
  input[block][i]=(short)(random>>16);
  random=random*1664525u+1013904223u;
  right_in[block][i]=(short)(random>>16);
 }
}

static void compare_delayed(void)
{
 for(int test=0;test<9;++test) {
  struct dl_state old_state={0},new_state={0};
  memset(old_ring,0,sizeof old_ring);memset(new_ring,0,sizeof new_ring);
  baseline_dl_init(&old_state);dl_init(&new_state);
  int smooth=test&1;
  int stereo=test==7;
  baseline_dl_set_smooth(smooth);dl_set_smooth(smooth);
  for(unsigned block=0;block<BLOCKS;++block) {
   short p[8]={0,20480,32767,16384,28000,32767,(short)(test%6),12345};
   short a[64],b[64],ar[64],br[64];
   memcpy(a,input[block],sizeof a);memcpy(b,a,sizeof a);
   memcpy(ar,right_in[block],sizeof ar);memcpy(br,ar,sizeof ar);
   int freeze=(test==6 && block<1200)||(test==7 && block>=1200 && block<2600);
   int time=test<6?(test<2?32749:44100):block<2000?44100:11025;
   if(test>=6 && block>=2100) {p[3]=32767;p[5]=2048;p[2]=14000;}
   if(test==8) {p[3]=10000;p[1]=32767;p[5]=0;}
   baseline_dl_render_at(&old_state,old_ring,a,stereo?ar:0,64,p,31,freeze,time);
   dl_render_at(&new_state,new_ring,b,stereo?br:0,64,p,31,freeze,time);
   if(memcmp(a,b,sizeof a)||memcmp(ar,br,sizeof ar)||memcmp(&old_state,&new_state,sizeof old_state)) {
    fprintf(stderr,"Delayed mismatch: case %d, block %u\n",test,block);
    assert(0);
   }
  }
  assert(!memcmp(old_ring,new_ring,sizeof old_ring));
 }
 puts("Delayed: PCM, state and rings match across 9 long-delay, freeze/thaw, stereo and control-change cases");
}

static void compare_pitch(void)
{
 for(int test=0;test<8;++test) {
  struct pd_state old_state={0},new_state={0};
  memset(old_ring,0,sizeof old_ring);memset(new_ring,0,sizeof new_ring);
  baseline_pd_init(&old_state);pd_init(&new_state);
  int stereo=test==7;
  for(unsigned block=0;block<BLOCKS;++block) {
   short p[8]={0,test&1?32767:8192,PD_PITCH_STEP*(test?test*4:0),test&1?32767:16384};
   short a[64],b[64],ar[64],br[64];
   memcpy(a,input[block],sizeof a);memcpy(b,a,sizeof a);
   memcpy(ar,right_in[block],sizeof ar);memcpy(br,ar,sizeof ar);
   int time=test==1?32749:test>=5 && block>=1800?22050:44100;
   int depth=test>=4 && block>=1700?23:100;
   int octave=test>=2?(test&1?3:-3):0;
   baseline_pd_render_at(&old_state,old_ring,a,stereo?ar:0,p,octave,depth,time);
   pd_render_at(&new_state,new_ring,b,stereo?br:0,p,octave,depth,time);
   if(memcmp(a,b,sizeof a)||memcmp(ar,br,sizeof ar)||memcmp(&old_state,&new_state,sizeof old_state)) {
    fprintf(stderr,"Pitch Delay mismatch: case %d, block %u\n",test,block);
    assert(0);
   }
  }
  assert(!memcmp(old_ring,new_ring,sizeof old_ring));
 }
 puts("Pitch Delay: PCM, state and rings match across 8 long-delay, pitch, stereo and control-change cases");
}

static void bench_delayed(int freeze)
{
 short p[8]={0,20480,32767,16384,28000,32767,5,12345};
 for(int candidate=0;candidate<2;++candidate) {
  struct dl_state s={0};
  memset(new_ring,0,sizeof new_ring);
  dl_init(&s);dl_set_smooth(1);baseline_dl_set_smooth(1);
  for(unsigned block=0;block<1200;++block) {
   short b[64];
   memcpy(b,input[block],sizeof b);
   if(candidate)dl_render_at(&s,new_ring,b,0,64,p,0,0,44100);
   else baseline_dl_render_at(&s,new_ring,b,0,64,p,0,0,44100);
  }
  clock_t start=clock();
  for(unsigned run=0;run<16;++run)for(unsigned block=0;block<BLOCKS;++block) {
   short b[64];
   memcpy(b,input[block],sizeof b);
   if(candidate)dl_render_at(&s,new_ring,b,0,64,p,0,freeze,44100);
   else baseline_dl_render_at(&s,new_ring,b,0,64,p,0,freeze,44100);
  }
  printf("Host Delayed %s %s: %.2f us/block\n",freeze?"freeze":"1s LFO",candidate?"new":"base",
         (clock()-start)*1e6/(CLOCKS_PER_SEC*16.0*BLOCKS));
 }
}

static void bench_pitch(int moving)
{
 short p[8]={0,8192,PD_PITCH_STEP*30,16384};
 for(int candidate=0;candidate<2;++candidate) {
  struct pd_state s={0};
  memset(new_ring,0,sizeof new_ring);
  pd_init(&s);
  clock_t start=clock();
  for(unsigned run=0;run<16;++run)for(unsigned block=0;block<BLOCKS;++block) {
   short b[64];
   memcpy(b,input[block],sizeof b);
   int change=moving && (block/32&1);
   if(candidate)pd_render_at(&s,new_ring,b,0,p,0,change?30:100,change?22050:44100);
   else baseline_pd_render_at(&s,new_ring,b,0,p,0,change?30:100,change?22050:44100);
  }
  printf("Host Pitch Delay %s %s: %.2f us/block\n",moving?"moving":"1s pitch",candidate?"new":"base",
         (clock()-start)*1e6/(CLOCKS_PER_SEC*16.0*BLOCKS));
 }
}

static void bench_bubbler(int busy)
{
 static short ring[BB_STORAGE];
 struct bb_state s={0};
 short par[8]={20480,12000,26214,16384,29984,0,4108,-16352};
 struct bb_params controls;
 bb_decode(par,&controls);
 if(busy) {
  controls.density=100;controls.reverse=32767;controls.pitch_var=100;
  bb_encode(par,&controls);
 }
 memset(ring,0,sizeof ring);
 bb_init(&s);
 s.pitch_mode=busy?1:0;
 bb_note(67);
 unsigned peak=0;
 clock_t start=clock();
 for(unsigned run=0;run<16;++run)for(unsigned block=0;block<BLOCKS;++block) {
  short b[64];
  memcpy(b,input[block],sizeof b);
  bb_render(&s,ring,b,0,64,par);
  unsigned active=0;
  for(unsigned i=0;i<BB_GRAINS;++i)active+=s.grain[i].active!=0;
  if(active>peak)peak=active;
 }
 printf("Host Bubbler %s: %.2f us/block, peak %u grains at block boundary\n",
        busy?"density / reverse / pitch":"default",(clock()-start)*1e6/(CLOCKS_PER_SEC*16.0*BLOCKS),peak);
}

int main(int argc,char **argv)
{
 (void)argv;
 make_input();
 if(argc==1) {
  compare_delayed();
  compare_pitch();
 } else {
  bench_delayed(0);bench_delayed(1);
  bench_pitch(0);bench_pitch(1);
  bench_bubbler(0);bench_bubbler(1);
 }
 return 0;
}
