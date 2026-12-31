#include "n57/bmw.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static N57Bmw b;static N57BmwRow r[N57_BMW_ROWS];static int form;
static unsigned rows(void){return n57_bmw_rows(&b,r,1000,&form);}
static int find(const char *t){unsigned i,n=rows();for(i=0;i<n;i++)if(!strcmp(r[i].text,t))return (int)i;return -1;}
static int packet(const char *p){return n57_client_packet(&b.m,&b.client,p,strlen(p));}
static void press(const char *t){int i=find(t);assert(i>=0);n57_bmw_select(&b,r[i].action,r[i].arg);}
static void done(void){char a[40];snprintf(a,sizeof a,"N57/1 A %lu",(unsigned long)b.client.pending.id);packet(a);assert(!b.client.pending.id);}
int main(void)
{
 char p[N57_WIRE_MAX];unsigned i;N57Mask all=N57_READ_MASK&~N57_PETROL_MASK;
 n57_bmw_reset(&b);n57_bmw_open(&b,N57_DRIVE);packet("N57/1 T Identificando ECU");
 assert(rows()==1 && !strcmp(r[0].text,"Identifying ECU") && !n57_bmw_needed(&b));
 snprintf(p,sizeof p,"N57/1 CAP %llx 0 DDE / D73N57B0 N57",(unsigned long long)all);
 assert(packet(p)==1 && b.page==N57_DRIVE);packet("N57/1 T ECU identificada / valores de solo lectura");
 assert(rows()==6 && !form && !strcmp(r[0].text,"RPM: --"));
 packet("N57/1 P 3000 400 900 1");packet("N57/1 S 1 92 900 1");packet("N57/1 S 3 2500 900 1");packet("N57/1 S 4 1000 900 1");
 assert(find("RPM: 3000 rpm")==0 && find("Boost (gauge): 1.50 bar")==1 && find("Estimated power: 171 PS")==2);
 assert(find("Coolant: 92 \xc2\xb0""C")>=0);
 press("RPM: 3000 rpm");assert(find("RPM: 3000 rpm  (max. 3000 rpm)")==0);b.peaks=0;
 b.m.cic=1;assert(find("Par motor: 400 Nm")>=0 && find("Potencia estimada: 171 CV")>=0);
 assert(n57_bmw_needed(&b)&N57_BIT(N57_BARO));
 n57_bmw_open(&b,N57_ENGINE);assert(rows()==15 && !strcmp(r[0].text,"Admisi\xc3\xb3n absoluta: 2500 hPa") && !strcmp(r[8].text,"Correcci\xc3\xb3n 1: --"));
 /* Battery: last on this page, one decimal. */
 assert(!strcmp(r[14].text,"Bater\xc3\xad""a: --") && (n57_bmw_needed(&b)&N57_BIT(N57_BATTERY)));packet("N57/1 S 36 14.21 900 1");assert(find("Bater\xc3\xad""a: 14.2 V")==14);
 n57_bmw_open(&b,N57_DPF);assert(!(n57_bmw_needed(&b)&N57_BIT(N57_BATTERY)));assert(rows()==7 && find("Holl\xc3\xadn: --")==1 && !strcmp(n57_bmw_page_name(&b,N57_DPF),"DPF"));
 packet("N57/1 T Conexion ECU perdida / reintentando identificacion");
 assert(rows()==8 && r[7].action==N57_BMW_NONE);
 /* Settings: nothing can be changed before they are read. */
 b.m.cic=0;n57_bmw_open(&b,N57_SETTINGS);assert(rows()==1);b.loaded=1;rows();assert(form);
 i=(unsigned)find("Power: PS");assert(r[i].kind==2 && r[i].checked);
 press("Power: kW");assert(!b.m.units_cv);
 press("Coolant warning");assert(b.m.limits[0]==110);assert(find("   From 110 \xc2\xb0""C")>0);
 for(i=0;i<4;i++){int at=find("Coolant warning")+1;assert(n57_bmw_select(&b,r[at].action,r[at].arg)==1);}
 assert(b.m.limits[0]==130);{int at=find("Coolant warning")+1;n57_bmw_select(&b,r[at].action,r[at].arg);}assert(b.m.limits[0]==90);
 n57_bmw_open(&b,N57_DRIVE);assert(find("Coolant: 92 \xc2\xb0""C  WARNING")>=0);
 n57_bmw_open(&b,N57_SETTINGS);press("Coolant warning");assert(b.m.limits[0]==0);
 press("CSV log");assert(!strcmp(b.client.pending.packet,"N57/1 C 1 LOG 1"));done();packet("N57/1 LOGSTATE 1 0");
 assert(r[find("CSV log")].checked);press("Export logs to USB");assert(strstr(b.client.pending.packet,"EXPORT"));done();
 /* The language: its list takes the place of the rows, and the choice brings them back at once in that language. */
 n57_bmw_open(&b,N57_SETTINGS);assert(!find("Language: automatic (English)"));press("Language: automatic (English)");
 assert(rows()==1+N57_LANGUAGES && form && find("Automatic: CIC language")==0 && r[0].checked && find("Polski")==8 && !r[8].checked);
 i=(unsigned)find("Deutsch");assert(n57_bmw_select(&b,r[i].action,r[i].arg)==1 && b.m.tongue==4);
 assert(!find("Sprache: Deutsch") && find("Leistung: PS")==1 && find("K\xc3\xbchlmittelwarnung")>0);
 n57_bmw_reset(&b);b.loaded=1;assert(b.m.tongue==4);press("Sprache: Deutsch");n57_bmw_open(&b,N57_SETTINGS);assert(!find("Sprache: Deutsch")); /* left without choosing */
 {static const char *const row[]={"Language: English","Idioma: Espa\xc3\xb1ol","Langue: Fran\xc3\xa7""ais","Sprache: Deutsch","Lingua: Italiano","Taal: Nederlands","Idioma: Portugu\xc3\xaas","J\xc4\x99zyk: Polski"};
  for(i=0;i<N57_LANGUAGES;i++){
   unsigned k,n;b.m.tongue=i+1u;b.m.imported=7;for(k=0;k<3;k++)b.m.limits[k]=1;
   strcpy(b.m.screens_note,"screens-2: linea 3, palabra desconocida");n=rows();assert(!strcmp(r[0].text,row[i]) && n<N57_BMW_ROWS);
   for(k=0;k<n;k++)assert(strlen(r[k].text)<N57_BMW_TEXT-1u); /* nothing cut */
   if(i!=1)for(k=0;k<n;k++)assert(!strstr(r[k].text,"desconocida") && !strstr(r[k].text,"Exportar registros a"));
  }
  b.m.tongue=0;b.m.cic=1;assert(!find("Idioma: autom\xc3\xa1tico (Espa\xc3\xb1ol)"));b.m.cic=b.m.imported=0;b.m.screens_note[0]=0;for(i=0;i<3;i++)b.m.limits[i]=0;
  assert(n57_cic_language(1)==3 && n57_cic_language(2)==0 && n57_cic_language(4)==1 && n57_cic_language(5)==4 && n57_cic_language(6)==2 && n57_cic_language(8)==5 && n57_cic_language(17)==6 && n57_cic_language(18)==7 && !n57_cic_language(15) && !n57_cic_language(0));}
 packet("N57/1 CAP fffff 0 DDE / D73N57B0 N57");
 /* The other ECU: nothing of the first one stays. */
 n57_bmw_open(&b,N57_SETTINGS);press("Second engine ECU");assert(b.m.secondary && !b.m.available);
 puts("bmw: pages, marks, settings and texts OK");return 0;
}
