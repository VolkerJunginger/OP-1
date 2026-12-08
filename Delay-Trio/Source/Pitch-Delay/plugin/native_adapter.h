/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native Opus 2.31 page interface, following MidiReverb 0.3.0.
 * All sound controls live in the eight parameter words; UI flags live in fx->state.
 */
#include "native_svg.h"
#include "screen_file.h"
static char screen_path[256];
static struct opl_self *native_self;
#include "encoder_speed.h"
#include "../../shared/delay_page.h"
static struct encoder_speed pitch_speed;
static void pitch_expire(void) { pitch_speed.burst = 0; }

static unsigned held_pushes;
static int release_push(int code,int pressed)
{
 return delay_release_push(&held_pushes,code,pressed);
}
static int page_key(struct opus_page *pg,int code,int pressed)
{
 if(!pressed)return release_push(code,pressed);
 if(code!=0x3b && code!=0x3d && code!=0x3e)return 0;
 if(!delay_page_valid(pg,&native_effect) || !pg->on || opus_fn_held() || fw_shift_held())return 0;
 struct native_ui *ui=page_ui(pg);
 if(!ui)return 0;
 unsigned bit=1u<<(code-0x3b);
 if(held_pushes&bit)return 1;
 held_pushes|=bit;
 pitch_expire();
 if(code==0x3b)pg->par[TIME_MODE_PARAM]=(short)((unsigned short)pg->par[TIME_MODE_PARAM]^DELAY_SYNC_ON);
 if(code>=0x3d)ui->edit^=1u<<(code-0x3d);
 return 1;
}

static int page_turn(struct opus_page *pg,int encoder,int detents)
{
 if(encoder<0 || encoder>3 || opus_fn_held() || !delay_page_valid(pg,&native_effect))return 0;
 if(pg->where==OPUS_FX_MASTER)return 1;
 struct native_ui *ui=page_ui(pg);
 if(!pg->on || !ui)return 0;
 unsigned timing=(unsigned short)pg->par[TIME_MODE_PARAM];
 int shift=!!fw_shift_held();
 if(encoder==0 && (timing&DELAY_SYNC_ON)) {
  if(detents)pg->par[TIME_MODE_PARAM]=delay_step_division(timing,clamp(detents,-64,64));
  pitch_expire();
  return 1;
 }
 int d=clamp(detents,-64,64);
 int extra=encoder>=2 && (ui->edit&(1u<<(encoder-2)))!=0;
 if(extra && encoder==2)pitch_expire();
 else d=clamp(encoder_speed_turn(&pitch_speed,native_self,pitch_expire,pg->par,
                                encoder+4*shift+8*extra,d),-64,64);
 if(!d)return 1;
 if(extra) {
  unsigned packed=(unsigned short)pg->par[4];
  unsigned extras=packed&1023u;
  if(encoder==2) {
   unsigned value=(unsigned)(clamp(octave(extras)+d,-3,3)+3);
   pg->par[4]=(short)((packed&~7u)|value);
  } else {
   unsigned value=(unsigned)(clamp(depth(extras)+d,10,100)-10);
   pg->par[4]=(short)((packed&~(127u<<3))|(value<<3));
  }
 } else {
  const short *limit=PITCH.limits[encoder];
  int step=limit[2]/8;
  if(shift)step=step>8?step/8:1;
  pg->par[encoder]=(short)clamp(pg->par[encoder]+d*step,limit[0],limit[1]);
 }
 return 1;
}
static void screen_draw(void *scr,int dt) {
 (void)dt;struct opus_page pg;short p[8];
 if(!opus_page_now(&pg) || !delay_page_valid(&pg,&native_effect))return;
 for(int j=0;j<8;++j)p[j]=j<4?pg.live[j]:pg.par[j];
 const struct native_ui *ui=page_ui(&pg);
 begin();
 struct opus_fx_view v={0};format_view(p,&v,ui?ui->edit:0);
 
 unsigned timing=(unsigned short)p[TIME_MODE_PARAM];
 int show_timing=1;
 if(show_timing && (timing&DELAY_SYNC_ON))v.value[0]=delay_divisions[delay_division(timing)];
 fw_screen_draw(scr);under();
 for(int j=0;j<4;++j) {
  int y=j&1?TRIO_LOWER_LABEL_Y:TRIO_UPPER_LABEL_Y;
  if(j<2){native_page_text(native_self,16+j*2,9,y,10,OPUS_COLOR_E(j),v.label[j]);native_page_text(native_self,17+j*2,9,y+TRIO_VALUE_OFFSET,j==0?16:24,OPUS_COLOR_TEXT,v.value[j]);}
  else{native_page_text_right(native_self,16+j*2,311,y,10,OPUS_COLOR_E(j),v.label[j]);native_page_text_right(native_self,17+j*2,311,y+TRIO_VALUE_OFFSET,24,OPUS_COLOR_TEXT,v.value[j]);}
 }
 if(show_timing) {
  int synced=(timing&DELAY_SYNC_ON)!=0;
  native_page_text(native_self,synced?25:24,9,TRIO_UPPER_LABEL_Y+TRIO_ALTERNATE_OFFSET,10,synced?OPUS_COLOR_DIM:OPUS_COLOR_E1,"ms");
  native_page_text(native_self,synced?26:27,33,TRIO_UPPER_LABEL_Y+TRIO_ALTERNATE_OFFSET,10,synced?OPUS_COLOR_E1:OPUS_COLOR_DIM,"sync");
  if(synced && delay_sync_samples(timing)>DELAY_MAX_SAMPLES)
   native_page_text(native_self,28,69,TRIO_UPPER_LABEL_Y+TRIO_ALTERNATE_OFFSET,10,OPUS_COLOR_DIM,"max");
 }
 if(pg.on && pg.where!=OPUS_FX_MASTER &&
    (!pg.inst || !((struct opus_fx *)pg.inst)->state || !((struct opus_fx *)pg.inst)->bulk))
  native_page_text_right(native_self,7,249,85,12,OPUS_COLOR_TEXT,"no audio buffer");
 if(pg.where==OPUS_FX_MASTER)instrument_only_badge(native_self);
 /* Opus draws its FX OFF overlay after returning from this page. */
}
int opl_init(struct opl_self *s) {
 native_self=s;self=s;
 native_effect=PITCH;
 for(int j=4;j<8;++j){native_effect.limits[j][0]=-32768;native_effect.limits[j][1]=32767;native_effect.limits[j][2]=0;}
 native_effect.defaults[4]=123;
 
 unsigned n=0;while(s->folder[n] && n<sizeof screen_path-12){screen_path[n]=s->folder[n];++n;}
 if(s->folder[n])return -1;
 const char *suffix="/screen.svg";while(*suffix)screen_path[n++]=*suffix++;screen_path[n]=0;
 if(!native_screen_start(s) || !native_screen_file(s,screen_path,ESC_SVG,sizeof ESC_SVG-1))return -2;
 native_effect.svg=screen_path;native_effect.screen_init=native_screen_init;native_effect.screen_draw=screen_draw;
 native_effect.page_key=page_key;native_effect.page_turn=page_turn;
 int result=opus_effect_register(s,&native_effect);
 if(result<0)return result;
 opus_on_key_filter(s,release_push);
 return 0;
}
