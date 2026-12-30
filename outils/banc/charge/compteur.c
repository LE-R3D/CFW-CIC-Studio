/* QEMU plugin: instructions executed between two calls of getppid(). */
#include <inttypes.h>
#include <stdio.h>
#include <glib.h>
#include <qemu-plugin.h>
QEMU_PLUGIN_EXPORT int qemu_plugin_version=QEMU_PLUGIN_VERSION;
static uint64_t n;
static void tb(qemu_plugin_id_t id,struct qemu_plugin_tb *t){qemu_plugin_register_vcpu_tb_exec_inline(t,QEMU_PLUGIN_INLINE_ADD_U64,&n,qemu_plugin_tb_n_insns(t));}
static void sys(qemu_plugin_id_t id,unsigned v,int64_t num,uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t e,uint64_t f,uint64_t g,uint64_t h){static uint64_t was;if(num==64){fprintf(stderr,"INSN %" PRIu64 "\n",n-was);was=n;}}
QEMU_PLUGIN_EXPORT int qemu_plugin_install(qemu_plugin_id_t id,const qemu_info_t *i,int c,char **v){qemu_plugin_register_vcpu_tb_trans_cb(id,tb);qemu_plugin_register_vcpu_syscall_cb(id,sys);return 0;}
