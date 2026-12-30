#ifndef N57_STORAGE_H
#define N57_STORAGE_H
#include "screens.h"
/* Settings and CSV logs in the data folder CFW gives the app: session-<number>.csv and logs.txt, which
 * holds the first and last number, since an app cannot list its folder. */
typedef struct {
 int open,failed;
 unsigned first,index,bytes,older,limit,total; /* older: bytes of the files before index */
 unsigned used;char text[12288];               /* rows not written yet */
 uint32_t every,flushed;                       /* ms that rows may wait for the disk; 0 = none, as after n57_log_open */
} N57Log;
int n57_settings_load(N57Model *m);
int n57_settings_save(const N57Model *m);
/* screens.txt. Results: 0 taken, >0 enum N57ScreensError with its line, -1 no file, -2 not saved. Only with 0
 * is there something in *s, and only then does the copy in the CIC change. */
int n57_screens_load(N57Screens *s,unsigned *line);   /* the set in use, see N57Model.set */
unsigned n57_screens_set(unsigned *imported);         /* which one that is, and which imported files there are, see N57Model.imported */
int n57_screens_choose(unsigned set);                 /* kept for the next start; the imported files stay */
/* screens-default.txt, screens.txt and screens-2.txt, those that are there, from CFW_DATA/cic-studio-s2 on the USB drive. With an error in
 * one of them nothing changes. *taken: a bit per file, those kept or the one with the error. An imported file that is not on the drive stays. */
int n57_screens_import(N57Screens *s,unsigned *line,unsigned *taken);
int n57_screens_reset(void);                          /* deletes the imported copies: load gives the ones of the app */
int n57_log_open(N57Log *log,unsigned file_limit,unsigned total_limit);
int n57_log_write(N57Log *log,const N57Model *m,uint32_t now);
/* One "time,error,<result>,<request>,0,0" row: why the ECU did not give a value. Written with the next values. */
int n57_log_error(N57Log *log,uint32_t now,const char *result,const char *request);
int n57_log_flush(N57Log *log); /* writes the rows that wait */
void n57_log_close(N57Log *log);
int n57_log_export(void); /* every log to the USB drive */
#endif
