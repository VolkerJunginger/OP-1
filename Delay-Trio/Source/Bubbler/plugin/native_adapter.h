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
static struct encoder_speed bubbler_speed;
static void bubbler_expire(void) { bubbler_speed.burst = 0; }

static struct native_ui *page_ui(const struct opus_page *pg)
{
 struct opus_fx *fx=pg->inst;
 if(!fx || fx->stereo || !fx->state)return 0;
 struct native_instance *instance=fx->state;
 return instance->magic==0x45534332u?&instance->ui:0;
}
static unsigned push_taken;
static int release_push(int code,int pressed)
{
 return delay_release_push(&push_taken,code,pressed);
}
static int page_key(struct opus_page *pg,int code,int pressed)
{
 if(code<0x3b || code>0x3e)return 0;
 if(!pressed)return release_push(code,pressed);
 unsigned bit=1u<<(code-0x3b);
 if(!delay_page_valid(pg,&native_effect) || !pg->on || opus_fn_held())return 0;
 int shift=!!fw_shift_held();
 if(!(alternate_bits(shift)&bit))return 0;
 struct native_ui *ui=page_ui(pg);
 if(!ui)return 0;
 if(!(push_taken&bit)) {
  ui->alternate^=bit<<(shift*4);
  bubbler_expire();
 }
 push_taken|=bit;
 return 1;
}
static int esc_density_turn(int value,int detents)
{
 static const unsigned char stops[]={
  0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,
  22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,
  53,56,59,62,65,68,71,74,77,80,84,88,92,96,100
 };
 int count=(int)(sizeof stops/sizeof stops[0]),index=0;
 if(!detents)return value;
 if(detents>0) {
  while(index<count && stops[index]<=value)++index;
  index+=detents-1;
 } else {
  while(index<count && stops[index]<value)++index;
  index+=detents;
 }
 return stops[clamp(index,0,count-1)];
}

static int page_turn(struct opus_page *pg,int encoder,int detents)
{
 if(encoder<0 || encoder>3 || opus_fn_held() || !delay_page_valid(pg,&native_effect))return 0;
 if(pg->where==OPUS_FX_MASTER)return 1;
 struct native_ui *ui=page_ui(pg);
 if(!pg->on || !ui)return 0;
 int shift=!!fw_shift_held();
 unsigned alternate=(ui->alternate>>(shift*4))&alternate_bits(shift);
 int extra=(alternate>>encoder)&1u;
 int d=clamp(detents,-64,64);
 if(shift && encoder==1 && !extra)bubbler_expire();
 else d=clamp(encoder_speed_turn(&bubbler_speed,native_self,bubbler_expire,pg->par,
                                encoder+4*shift+8*extra,d),-64,64);
 if(!d)return 1;

 short params[8];
 for(int i=0;i<8;++i)params[i]=pg->par[i];
 struct bb_params p;
 bb_decode(params,&p);
 /* Merge only the edited field; the other packed controls and the native
  * LFO words keep their original precision. */
 static const unsigned words[2][4]={{0,1,2,5},{6,0,4,7}};
 static const unsigned masks[2][4]={{0x7fff,0x7fff,0x7fff,0xff},
                                     {0x7f,0,0x7f00,0x3f00}};
 static const unsigned alt_words[2][4]={{4,1,7,3},{6,5,4,7}};
 static const unsigned alt_masks[2][4]={{0xff,0,0xff,0x7fff},
                                         {0x7f80,0x7f00,0,0}};
 if(!shift) {
  switch(encoder) {
   case 0:
    if(extra)p.scatter=clamp(p.scatter+d*1024,0,32767);
    else params[0]=(short)clamp(params[0]+d*1024,0,32767);
    break;
   case 1: params[1]=(short)clamp(params[1]+d*1024,0,32767); break;
   case 2:
    if(extra)p.jitter=clamp(p.jitter+d*1024,0,32767);
    else p.density=esc_density_turn(p.density,d);
    break;
   case 3:
    if(extra)params[3]=(short)clamp(params[3]+d*1024,0,32767);
    else p.reverse=clamp(p.reverse+d*1024,0,32767);
    break;
  }
 } else {
  switch(encoder) {
   case 0:
    if(extra)p.size_var=clamp(p.size_var+d*1024,0,32767);
    else p.size=clamp(p.size+d*1024,0,32767);
    break;
   case 1:
    if(extra)p.pitch_var=clamp(p.pitch_var+d*5,0,100);
    else {
     static const int position[]={0,1,-4,-3,4,5,-2,-1,2,3};
     static const int mode[]={2,3,6,7,0,1,8,9,4,5};
     set_pitch_mode(params,(unsigned)mode[clamp(position[pitch_mode(params)]+d,-4,5)+4]);
    }
    break;
   case 2: p.tone=clamp(p.tone+d*4,0,127); break;
   case 3: p.resonance=clamp(p.resonance+d*2,0,63); break;
  }
 }
 if(shift && encoder==1 && !extra) {
  for(int i=4;i<8;++i)if(pg->par[i]!=params[i])pg->par[i]=params[i];
  return 1;
 }
 unsigned word=extra?alt_words[shift][encoder]:words[shift][encoder];
 unsigned mask=extra?alt_masks[shift][encoder]:masks[shift][encoder];
 if(word==2 || word>=4)bb_encode(params,&p);
 pg->par[word]=(short)(((unsigned short)pg->par[word]&~mask)|((unsigned short)params[word]&mask));
 return 1;
}
static void screen_draw(void *scr,int dt)
{
 (void)dt;
 struct opus_page pg;
 if(!opus_page_now(&pg) || !delay_page_valid(&pg,&native_effect))return;
 short params[8];
 for(int i=0;i<8;++i)params[i]=i<4?pg.live[i]:pg.par[i];
 int shift=!!fw_shift_held();
 struct native_ui *ui=page_ui(&pg);
 unsigned alternate=ui?(ui->alternate>>(shift*4))&alternate_bits(shift):0;
 struct opus_fx_view view={0};
 char primary[4][20],secondary[4][24];
 format_values(params,shift,alternate,&view,primary,secondary);

 struct bb_params p;
 bb_decode(params,&p);
 short art_params[]={params[0],params[1],(short)(p.density*32767/100),params[3]};
 bb_art_begin_frame();
 native_screen_prepare(params[3]);
 fw_screen_draw(scr);
 if(!opus_fx_list_shown())bb_art_draw(native_self,art_params,(unsigned)shift);
 for(int i=0;i<4;++i) {
  int y=i&1?TRIO_LOWER_LABEL_Y:TRIO_UPPER_LABEL_Y;
  static const int shift_values[]={17,BB_SHIFT_GREEN_VALUE,BB_SHIFT_WHITE_VALUE,BB_SHIFT_ORANGE_VALUE};
  static const int alternate_slots[]={24,25,BB_START_VAR_READOUT,26};
  int size=(alternate_bits(shift)&(1u<<i))?16:24;
  int value_slot=shift?shift_values[i]:17+i*2;
  if(i<2) {
   native_page_text(native_self,16+i*2,9,y,10,OPUS_COLOR_E(i),view.label[i]);
   native_page_text(native_self,value_slot,9,y+TRIO_VALUE_OFFSET,size,OPUS_COLOR_TEXT,view.value[i]);
   if(secondary[i][0])native_page_text(native_self,alternate_slots[i],9,y+TRIO_ALTERNATE_OFFSET,8,OPUS_COLOR_E(i),secondary[i]);
  } else {
   native_page_text_right(native_self,16+i*2,311,y,10,OPUS_COLOR_E(i),view.label[i]);
   native_page_text_right(native_self,value_slot,311,y+TRIO_VALUE_OFFSET,size,OPUS_COLOR_TEXT,view.value[i]);
   if(secondary[i][0])native_page_text_right(native_self,alternate_slots[i],311,y+TRIO_ALTERNATE_OFFSET,8,OPUS_COLOR_E(i),secondary[i]);
  }
 }
 if(pg.where==OPUS_FX_MASTER)instrument_only_badge(native_self);
}
int opl_init(struct opl_self *s) {
 native_self=s;
 native_effect=BUBBLER;
 for(int j=4;j<8;++j){native_effect.limits[j][0]=-32768;native_effect.limits[j][1]=32767;native_effect.limits[j][2]=0;}
 native_effect.defaults[7]=(short)((unsigned short)native_effect.defaults[7]&0xbfffu);
 bb_fast_tables(opus_fast(s,BB_FAST_TABLE_BYTES));bb_fast_clip(opus_fast(s,BB_FAST_CLIP_BYTES));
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
