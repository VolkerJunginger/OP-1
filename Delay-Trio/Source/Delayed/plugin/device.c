/* SPDX-License-Identifier: GPL-3.0-or-later
 * Opus adapter, derived from the opus.bitcrush example and ESC_CODE Bubbler.
 */
#include "opus_plugin.h"
#include "native_screen.h"
#include "../../shared/delay_sync.h"
#include "op1fw.h"
#include "delay_dsp.h"
#include "delay_art.h"
#include "instrument_only.h"
struct native_ui { unsigned res_edit; };
struct native_instance { struct dl_state dsp; struct native_ui ui; unsigned magic; };
enum { TIME_MODE_PARAM=6 };
static struct opus_effect native_effect;
static struct native_ui *page_ui(const struct opus_page *pg)
{
 struct opus_fx *fx=pg->inst;
 if(!fx || fx->stereo || !fx->state)return 0;
 struct native_instance *instance=fx->state;
 return instance->magic==0x45534332u?&instance->ui:0;
}
static int clamp(int x,int a,int b){return x<a?a:x>b?b:x;}
static struct opl_self *self;


static short art_par[4];
static char res_text[24],filter_text[24];

static void need(int stereo,struct opus_need *n) {
 n->state=stereo?0:sizeof(struct native_instance);
 n->bulk=stereo?0:sizeof(struct dl_buffer); n->fast=0; n->fast_moves=0;
}
static void init(struct opus_fx *fx) {
 if(fx->stereo || !fx->state)return;
 struct native_instance *i=fx->state;
 if(i->magic!=0x45534332u || opus_fx_list_shown()) {
  i->ui=(struct native_ui){0};
 }
 i->magic=0x45534332u;
 dl_init(&i->dsp);
}
static void mono(struct opus_fx *fx,short *buf,const short *input) {
 if(fx->stereo || !fx->state || !fx->bulk)return;
 struct native_instance *i=fx->state;
 short p[8];for(int j=0;j<8;++j)p[j]=input[j];
 struct dl_buffer *b=fx->bulk;
 if(b->owner!=&i->dsp){dl_init(&i->dsp);b->owner=&i->dsp;}
 unsigned extra=(unsigned short)p[6];p[6]=(short)(extra&7u);
 dl_render_at(&i->dsp,b->ring,buf,0,64,p,(extra>>3)&63u,(extra>>9)&1u,
              delay_effective_time(extra,dl_time(p[0])));
}
static void stereo(struct opus_fx *fx,short *l,short *r,const short *p)
{(void)fx;(void)l;(void)r;(void)p; /* Master is dry, no state or buffers. */}

static void settings(const char *name,int value)
{if(name && name[0]=='s')dl_set_smooth(value!=0);}
static void begin(void){dl_art_begin_frame();}
static void under(unsigned packed)
{
 int shift=!!fw_shift_held();
 dl_art_draw(self,art_par,(unsigned)shift | ((packed&512u)?2u:0u));
 if(!shift) {
  native_page_text_right(self,3,311,TRIO_UPPER_LABEL_Y+TRIO_VALUE_OFFSET,16,OPUS_COLOR_TEXT,filter_text);
  native_page_text_right(self,1,311,TRIO_UPPER_LABEL_Y+TRIO_ALTERNATE_OFFSET,10,OPUS_COLOR_E3,res_text);
  native_page_text_right(self,2,311,78,10,OPUS_COLOR_TEXT,(packed&512u)?"freeze":"");
 }
}
static void format_view(const short *p,struct opus_fx_view *v,unsigned res_edit)
{
 static const char *const labels[2][4]={{"time","feedback","filter freq","mix"},{"lfo freq","lfo depth","lfo shape","lfo phase"}};
 static const char *const shapes[6]={"sine","tri","square","up","down","rand"};
 static char text[4][24];
 int shift=!!fw_shift_held();
 for(int i=0;i<4;++i)art_par[i]=p[i];
 if(!shift) {
  int samples=dl_time(p[0]),hz=dl_freq(p[2]);
  fw_snprintf(text[0],24,"%i ms",(samples*10+220)/441);
  fw_snprintf(text[1],24,"%i%%",clamp(p[1],0,32767)*200/32767);
  if(hz>=1000)fw_snprintf(text[2],24,"%i.%i khz",hz/1000,hz%1000/100);
  else fw_snprintf(text[2],24,"%i hz",hz);
  fw_snprintf(text[3],24,"%i%%",clamp(p[3],0,32767)*100/32767);
  fw_snprintf(filter_text,24,"%s",text[2]);
  fw_snprintf(res_text,24,res_edit?"> reso %i%%":"reso %i%%",(int)(((unsigned short)p[6]>>3)&63u)*100/63);
 } else {
  int rate=(dl_rate_milli(p[4])+5)/10;
  fw_snprintf(text[0],24,"%i.%02i hz",rate/100,rate%100);
  fw_snprintf(text[1],24,"%i%%",clamp(p[5],0,32767)*100/32767);
  fw_snprintf(text[2],24,"%s",shapes[clamp(p[6]&7,0,5)]);
  fw_snprintf(text[3],24,"%i deg",clamp(p[7],0,32767)*360/32767-180);
 }
 for(int i=0;i<4;++i){v->label[i]=labels[!!shift][i];v->value[i]=!shift && i==2?"":text[i];}
 for(int i=0;i<3;++i)v->wave[i]=0;
 v->waves=0;v->caption=0;
}
static void view(const short *p,struct opus_fx_view *v)
{
 format_view(p,v,0);
}
static const struct opus_effect DELAY={
 .size=sizeof(struct opus_effect),.name="delayed",
 .defaults={21760,8192,32767,16384,14208,0,0,16384},
 .limits={{0,32767,8192},{0,32767,8192},{0,32767,8192},{0,32767,8192},
 {0,32767,0},{0,32767,0},{0,5,0},{0,32767,0}},
 .need=need,.init=init,.mono=mono,.stereo=stereo,.view=view
};

#include "native_adapter.h"
