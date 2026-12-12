#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>
#include <string.h>
typedef unsigned long DWORD; typedef unsigned char BYTE; typedef unsigned long HCRYPTPROV;
typedef unsigned long HCRYPTKEY; typedef unsigned long HCRYPTHASH; typedef int BOOL; typedef char CHAR;
static void lg(const char *s, BYTE *b, DWORD n) {
  FILE *f = fopen("/tmp/capilog.txt", "a");
  if (!f) return;
  fprintf(f, "%s", s);
  for (DWORD i = 0; i < (n > 24 ? 24 : n); i++) fprintf(f, "%02x", b[i]);
  fprintf(f, " len=%lu\n", (unsigned long)n);
  fclose(f);
}
BOOL CryptImportKey(HCRYPTPROV hP, BYTE *pb, DWORD dwL, HCRYPTKEY hK, DWORD dwF, HCRYPTKEY *ph) {
  char m[160]; snprintf(m, sizeof m, "ImportKey flags=%lu key=%lu data=", (unsigned long)dwF, (unsigned long)hK);
  lg(m, pb, dwL);
  static BOOL (*r)(HCRYPTPROV,BYTE*,DWORD,HCRYPTKEY,DWORD,HCRYPTKEY*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptImportKey");
  return r(hP, pb, dwL, hK, dwF, ph);
}
BOOL CryptCreateHash(HCRYPTPROV hP, DWORD Algid, HCRYPTKEY hK, DWORD dwF, HCRYPTHASH *ph) {
  FILE *f = fopen("/tmp/capilog.txt", "a");
  if (f) { fprintf(f, "CreateHash alg=0x%lx\n", (unsigned long)Algid); fclose(f); }
  static BOOL (*r)(HCRYPTPROV,DWORD,HCRYPTKEY,DWORD,HCRYPTHASH*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptCreateHash");
  return r(hP, Algid, hK, dwF, ph);
}
BOOL CryptAcquireContextA(HCRYPTPROV *ph, const CHAR *pszC, const CHAR *pszP, DWORD dwT, DWORD dwF) {
  FILE *f = fopen("/tmp/capilog.txt", "a");
  if (f) { fprintf(f, "AcquireContext cont=%.64s prov=%.64s type=%lu flags=%lu\n", pszC?pszC:"(null)", pszP?pszP:"(null)", (unsigned long)dwT, (unsigned long)dwF); fclose(f); }
  static BOOL (*r)(HCRYPTPROV*,const CHAR*,const CHAR*,DWORD,DWORD) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptAcquireContextA");
  return r(ph, pszC, pszP, dwT, dwF);
}
