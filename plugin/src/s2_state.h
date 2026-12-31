/* App-thread policy. No car calls on this thread. */
#define S2_WATCH (1ULL<<62)
static unsigned s2_current(const N57Model *m)
{
 if(!m->screens||m->detail||m->page<N57_PAGES||m->page-N57_PAGES>=m->screens->pages)return 0;
 return m->screens->page[m->page-N57_PAGES].panel;
}
static int s2_accept(N57Model *m,const char *b)
{
 unsigned long t[3];int end=0;
 S2Drive d;
 unsigned i;
 if(strncmp(b,"N57/1 DRV ",10))return 0; /* X belongs to the samples of Live Monitor */
 if(sscanf(b+10,"%u %u %u %d %d %d %lu %lu %lu%n",&d.mask,&d.dsc,&d.vtg,&d.mode,&d.target,&d.protection,&t[0],&t[1],&t[2],&end)==9&&end&&!b[10+end]
    && d.mask<=7 && (d.vtg && d.vtg<=0xffffu?(unsigned)d.mode<=2560u && (unsigned)d.protection<64:(unsigned)d.mode<8 && (unsigned)d.protection<2)){
  for(i=0;i<3;i++)d.when[i]=(uint32_t)t[i];
  m->drive=d;
  if(d.vtg && d.vtg<=0xffffu)m->drive_e=1;else if(d.dsc || (d.vtg && d.vtg!=S2_NONE))m->drive_e=0; /* the names of the rows stay when it goes silent */
 }
 return 1;
}
static void s2_results(N57Model *m,uint32_t now)
{
 static const unsigned ix[]={0,1,4};unsigned j;
 perf_expire(now);
 for(j=0;j<3;j++){
  const PerfScore *p=&drive_perf.scores[ix[j]];
  m->timing[j]=p->runs?(float)(m->fast?p->best.sec:p->last.sec):0;
 }
 m->brake_g=(float)(drive_perf.negative/PERF_G);
}
