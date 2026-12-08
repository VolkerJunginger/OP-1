/* SPDX-License-Identifier: GPL-3.0-or-later
 * Opus adapter derived from opus.bitcrush and ESC_CODE's prior ports.
 */
#include "opus_plugin.h"
#include "native_screen.h"
#include "../../shared/delay_sync.h"
#include "op1fw.h"
#include "pitch_dsp.h"
#include "pitch_params.h"
#include "pitch_art.h"
#include "instrument_only.h"
struct native_ui { unsigned edit; };
struct native_instance { struct pd_state dsp; struct native_ui ui; unsigned magic; };
enum { TIME_MODE_PARAM=5 };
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


static short art[4];static int art_cents;
static char pitch_text[24],mix_text[24],oct_text[24],loop_text[24];
static int octave(unsigned v){return clamp((int)(v&7),0,6)-3;}
static int depth(unsigned v){return 10+clamp((int)(v>>3),0,90);}
static void need(int stereo,struct opus_need *n) {
 n->state=stereo?0:sizeof(struct native_instance);
 n->bulk=stereo?0:sizeof(struct pd_buffer); n->fast=0; n->fast_moves=0;
}
static void init(struct opus_fx *fx) {
 if(fx->stereo || !fx->state)return;
 struct native_instance *i=fx->state;
 if(i->magic!=0x45534332u || opus_fx_list_shown()) {
  i->ui=(struct native_ui){0};
 }
 i->magic=0x45534332u;
 pd_init(&i->dsp);
}
static void mono(struct opus_fx *fx,short *buf,const short *input) {
 if(fx->stereo || !fx->state || !fx->bulk)return;
 struct native_instance *i=fx->state;
 short p[8];for(int j=0;j<8;++j)p[j]=input[j];
 struct pd_buffer *b=fx->bulk;
 if(b->owner!=&i->dsp){pd_init(&i->dsp);b->owner=&i->dsp;}
 unsigned ex=(unsigned short)p[4]&1023u;
 unsigned timing=(unsigned short)p[TIME_MODE_PARAM];
 pd_render_at(&i->dsp,b->ring,buf,0,p,octave(ex),depth(ex),
              delay_effective_time(timing,pd_time(p[0])));
}
static void stereo(struct opus_fx *fx,short *l,short *r,const short *p)
{(void)fx;(void)l;(void)r;(void)p; /* Master is dry, no state or buffers. */}

static void begin(void){pd_art_begin_frame();}
static void under(void)
{
 pd_art_draw(art,art_cents);
 native_page_text_right(self,3,311,TRIO_UPPER_LABEL_Y+TRIO_VALUE_OFFSET,16,OPUS_COLOR_TEXT,pitch_text);
 native_page_text_right(self,4,311,TRIO_UPPER_LABEL_Y+TRIO_ALTERNATE_OFFSET,10,OPUS_COLOR_E3,oct_text);
 native_page_text_right(self,5,311,98,10,OPUS_COLOR_E4,"mix");
 native_page_text_right(self,2,311,TRIO_LOWER_LABEL_Y+TRIO_VALUE_OFFSET,16,OPUS_COLOR_TEXT,mix_text);
 native_page_text_right(self,1,311,TRIO_LOWER_LABEL_Y+TRIO_ALTERNATE_OFFSET,8,OPUS_COLOR_E4,loop_text);
}
static void format_view(const short *p,struct opus_fx_view *v,unsigned edit)
{
 static const char *const labels[4]={"time","feedback","pitchshift","mix"};
 static char time_text[24],feedback[24];
 unsigned ex=(unsigned short)p[4]&1023u;int oct=octave(ex),dep=depth(ex);
 for(int i=0;i<4;++i)art[i]=p[i];
 art_cents=pd_cents(pd_pitch_index(p[2]))+oct*1200;
 fw_snprintf(time_text,24,"%i ms",(pd_time(p[0])*10+220)/441);
 fw_snprintf(feedback,24,"%i%%",clamp(p[1],0,32767)*200/32767);
 fw_snprintf(pitch_text,24,"%s",pd_pitch_label(pd_pitch_index(p[2])));
 fw_snprintf(mix_text,24,"%i%%",clamp(p[3],0,32767)*100/32767);
 fw_snprintf(oct_text,24,(edit&1u)?"> oct %+i":"oct %+i",oct);
 fw_snprintf(loop_text,24,(edit&2u)?"> loop %i%%":"loop %i%%",dep);
 for(int i=0;i<4;++i){v->label[i]=i==3?"":labels[i];v->value[i]=i==0?time_text:i==1?feedback:"";}
 for(int i=0;i<3;++i)v->wave[i]=0;
 v->waves=0;v->caption=0;
}
static void view(const short *p,struct opus_fx_view *v)
{
 format_view(p,v,0);
}
static const struct opus_effect PITCH={
 .size=sizeof(struct opus_effect),.name="pitchdelay",.defaults={27008,8192,0,16384,0,0,0,0},
 .limits={{0,32767,8192},{0,32767,8192},{0,PD_PITCH_MAX,PD_PITCH_STEP*8},{0,32767,8192},{0,0,0},{0,0,0},{0,0,0},{0,0,0}},
 .need=need,.init=init,.mono=mono,.stereo=stereo,.view=view
};

#include "native_adapter.h"
