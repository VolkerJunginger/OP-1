/* SPDX-License-Identifier: GPL-3.0-or-later
 * Opus adapter based on the GPL-3.0 opus.bitcrush example.
 */
#include "opus_plugin.h"
#include "native_screen.h"
#include "op1fw.h"
#include "bubbler_dsp.h"
#include "bubbler_art.h"
#include "instrument_only.h"
struct native_ui { unsigned alternate; };
struct native_bulk { const void *owner; short ring[BB_STORAGE]; };
struct native_instance { struct bb_state dsp; struct native_ui ui; unsigned magic; };
static struct opus_effect native_effect;
static unsigned pitch_mode(const short params[8])
{
    unsigned mode=((unsigned short)params[6]>>15) |
        (((unsigned short)params[4]>>15)<<1) |
        (((unsigned short)params[5]>>15)<<2) |
        ((((unsigned short)params[7]>>14)&1u)<<3);
    return mode<=9?mode:0;
}
static void set_pitch_mode(short params[8],unsigned mode)
{
    params[6]=(short)(((unsigned short)params[6]&0x7fffu)|((mode&1u)<<15));
    params[4]=(short)(((unsigned short)params[4]&0x7fffu)|((mode&2u)<<14));
    params[5]=(short)(((unsigned short)params[5]&0x7fffu)|((mode&4u)<<13));
    params[7]=(short)(((unsigned short)params[7]&0xbfffu)|((mode&8u)<<11));
}
static int clamp(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}
static void need(int stereo,struct opus_need *n) {
 n->state=stereo?0:sizeof(struct native_instance);
 n->bulk=stereo?0:sizeof(struct native_bulk); n->fast=stereo?0:64u*sizeof(int); n->fast_moves=0;
}
static void init(struct opus_fx *fx) {
 if(fx->stereo || !fx->state)return;
 struct native_instance *i=fx->state;
 if(i->magic!=0x45534332u || opus_fx_list_shown()) {
  unsigned char *b=(unsigned char *)&i->ui;
  for(unsigned j=0;j<sizeof i->ui;++j)b[j]=0;
  
 }
 i->magic=0x45534332u;
 bb_init(&i->dsp);
}
static void mono(struct opus_fx *fx,short *buf,const short *input) {
 if(fx->stereo || !fx->state || !fx->bulk)return;
 struct native_instance *i=fx->state;
 short p[8];for(int j=0;j<8;++j)p[j]=input[j];
 struct native_bulk *b=fx->bulk;
 if(b->owner!=&i->dsp){bb_init(&i->dsp);b->owner=&i->dsp;}
 i->dsp.pitch_mode=pitch_mode(p);
 bb_render_work(&i->dsp,b->ring,buf,0,64,p,fx->fast);
}
static void stereo(struct opus_fx *fx, short *l, short *r, const short *par)
{
    (void)fx;(void)l;(void)r;(void)par; /* Master is dry, with no allocated state. */
}
static unsigned alternate_bits(int shift)
{
    return shift?0x03u:0x0du;
}

static void format_values(const short params[8],int shift,unsigned alternate,
                          struct opus_fx_view *view,char primary[4][20],char secondary[4][24])
{
    static const char *const normal[]={"time","feedback","density","reverse"};
    static const char *const shifted[]={"size","pitch","filter freq","filter reso"};
    static const char *const modes[]={"off","key","-12 st","-7 st","+7 st","+12 st","-5 st","-3 st","+3 st","+5 st"};
    const char *mark[4];
    struct bb_params p;
    bb_decode(params,&p);
    for(int i=0;i<4;++i) {
        view->label[i]=shift?shifted[i]:normal[i];
        view->value[i]=primary[i];
        mark[i]=(alternate&(1u<<i))?"> ":"";
        secondary[i][0]=0;
    }
    if(!shift) {
        fw_snprintf(primary[0],20,"%i ms",(bb_time_samples(params[0])*10+220)/441);
        fw_snprintf(primary[1],20,"%i%%",(clamp(params[1],0,32767)*95+16383)/32767);
        fw_snprintf(primary[2],20,"%i%%",p.density);
        fw_snprintf(primary[3],20,"%i%%",p.reverse*100/32767);
        fw_snprintf(secondary[0],24,"%stime var %i%%",mark[0],p.scatter*100/32767);
        fw_snprintf(secondary[2],24,"%sstart var %i%%",mark[2],p.jitter*100/32767);
        fw_snprintf(secondary[3],24,"%smix %i%%",mark[3],(clamp(params[3],0,32767)*100+16383)/32767);
    } else {
        int hz=bb_cutoff(p.tone<<8);
        fw_snprintf(primary[0],20,"%i%%",2+p.size*48/32767);
        fw_snprintf(primary[1],20,"%s",modes[pitch_mode(params)]);
        if(hz>=1000)fw_snprintf(primary[2],20,"%i.%i khz",hz/1000,(hz%1000)/100);
        else fw_snprintf(primary[2],20,"%i hz",hz);
        fw_snprintf(primary[3],20,"%i%%",p.resonance*100/63);
        fw_snprintf(secondary[0],24,"%ssize var %i%%",mark[0],p.size_var*100/32767);
        fw_snprintf(secondary[1],24,"%spitch var %i%%",mark[1],p.pitch_var);
    }
}
static void view(const short *params,struct opus_fx_view *v)
{
 static char primary[4][20];
 char secondary[4][24];
 format_values(params,fw_shift_held(),0,v,primary,secondary);
 for(int i=0;i<3;++i)v->wave[i]=0;
 v->waves=0;
 v->caption=0;
}
static const struct opus_effect BUBBLER = {
    .size = sizeof(struct opus_effect),
    .name = "bubbler",
    .defaults = {
        20480, 12000, 26214, 16384, 29984, 0, 4108, -16352
    } ,
    .limits = {
        {
            0, 32767, 8192
        } , {
            0, 32767, 8192
        } ,
        {
            0, 32767, 8192
        } , {
            0, 32767, 8192
        } ,
        {
            0, 32767, 0
        } , {
            0, 32767, 0
        } ,
        {
            -12, 32767, 0
        } , {
            -32768, 32767, 0
        }
    } ,
    .need = need, .init = init, .mono = mono, .stereo = stereo, .view = view,
};

#include "native_adapter.h"
