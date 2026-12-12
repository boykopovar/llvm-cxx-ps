#ifndef ANYLIBCXX_ELF_STDIO_H
#define ANYLIBCXX_ELF_STDIO_H
#include <features.h>
#ifdef __USE_EXTERN_INLINES
#define ANYLIBCXX_RESTORE_STDIO_INLINES
#undef __USE_EXTERN_INLINES
#endif
#include_next <stdio.h>
#ifdef ANYLIBCXX_RESTORE_STDIO_INLINES
#define __USE_EXTERN_INLINES 1
#undef ANYLIBCXX_RESTORE_STDIO_INLINES
#endif
#ifdef __cplusplus
class FileStream;
extern "C" {
#else
typedef struct FileStream FileStream;
#endif
extern FileStream* __stdinp_nid_postfix;
extern FileStream* __stdoutp_nid_postfix;
extern FileStream* __stderrp_nid_postfix;
#ifdef __cplusplus
}
#endif
#undef stdin
#undef stdout
#undef stderr
#ifdef __cplusplus
#define stdin reinterpret_cast<FILE*>(__stdinp_nid_postfix)
#define stdout reinterpret_cast<FILE*>(__stdoutp_nid_postfix)
#define stderr reinterpret_cast<FILE*>(__stderrp_nid_postfix)
#else
#define stdin ((FILE*)__stdinp_nid_postfix)
#define stdout ((FILE*)__stdoutp_nid_postfix)
#define stderr ((FILE*)__stderrp_nid_postfix)
#endif
#endif
