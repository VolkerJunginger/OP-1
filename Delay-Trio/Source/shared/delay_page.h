/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ESC_DELAY_PAGE_H
#define ESC_DELAY_PAGE_H
#include "opus_plugin.h"

static inline int delay_page_valid(const struct opus_page *pg,const struct opus_effect *effect)
{
 return pg && pg->kind==OPUS_PAGE_EFFECT && pg->module==effect && pg->par && pg->n>=8;
}

/* Physical releases stay paired to the page that consumed the push. */
static inline int delay_release_push(unsigned *held,int code,int pressed)
{
 if(pressed || code<0x3b || code>0x3e)return 0;
 unsigned bit=1u<<(code-0x3b);
 int handled=(*held&bit)!=0;
 *held&=~bit;
 return handled;
}
#endif
