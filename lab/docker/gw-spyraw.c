/* syscall-only LD_PRELOAD spy: no libc calls, links only libdl (ancient ABI). */
typedef unsigned long DWORD; typedef unsigned char BYTE; typedef unsigned long HCRYPTPROV;
typedef unsigned long HCRYPTKEY; typedef unsigned long HCRYPTHASH; typedef int BOOL; typedef char CHAR;
typedef long ssize_t;
static long sc4(long n, long a, long b, long c, long d) {
  register long x8 __asm__("x8") = n; register long x0 __asm__("x0") = a;
  register long x1 __asm__("x1") = b; register long x2 __asm__("x2") = c;
  register long x3 __asm__("x3") = d;
  __asm__ volatile ("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3) : "memory", "cc");
  return x0;
}
static void emit(const char *s, unsigned long sl, BYTE *b, unsigned long n) {
  long fd = sc4(56 /*openat*/, -100 /*AT_FDCWD*/, (long)"/caplog/capilog.txt", 0x241 /*O_WRONLY|O_CREAT|O_APPEND*/, 0644);
  if (fd < 0) return;
  sc4(64 /*write*/, fd, (long)s, sl, 0);
  if (n > 32) n = 32;
  char hx[64]; unsigned long hl = 0;
  for (unsigned long i = 0; i < n; i++) {
    unsigned char v = b[i];
    hx[hl++] = "0123456789abcdef"[v >> 4];
    hx[hl++] = "0123456789abcdef"[v & 15];
  }
  hx[hl++] = ' '; hx[hl++] = 'l'; hx[hl++] = 'e'; hx[hl++] = 'n'; hx[hl++] = '=';
  char nb[24]; int nl = 0; unsigned long t = 0;
  { unsigned long x = 0; (void)x; }
  if (n == 0) { nb[nl++] = '0'; }
  else { unsigned long x = n; char r[24]; int ri = 0; while (x) { r[ri++] = '0' + x % 10; x /= 10; } while (ri) nb[nl++] = r[--ri]; t = n; (void)t; }
  hx[hl++] = '\n';
  sc4(64, fd, (long)hx, hl, 0);
  sc4(64, fd, (long)nb, nl, 0);
  { char nn = '\n'; sc4(64, fd, (long)&nn, 1, 0); }
  sc4(57 /*close*/, fd, 0, 0, 0);
}
void *dlsym(void *h, const char *s);
#define RTLD_NEXT ((void*)-1L)

static void log2(const char *a, unsigned long x, const char *b, unsigned long y) {
  char tmp[96]; int tl = 0, i;
  for (i = 0; a[i]; i++) tmp[tl++] = a[i];
  { char rb[20]; int ri = 0; if (x == 0) tmp[tl++] = '0'; while (x) { rb[ri++] = "0123456789abcdef"[x & 15]; x >>= 4; } while (ri) { tl++; tmp[tl-1] = rb[--ri]; } }
  for (i = 0; b[i]; i++) tmp[tl++] = b[i];
  { char rb[20]; int ri = 0; if (y == 0) tmp[tl++] = '0'; while (y) { rb[ri++] = "0123456789abcdef"[y & 15]; y >>= 4; } while (ri) { tl++; tmp[tl-1] = rb[--ri]; } }
  tmp[tl++] = '\n';
  emit(tmp, tl, (BYTE*)"", 0);
}

BOOL CryptImportKey(HCRYPTPROV hP, BYTE *pb, DWORD dwL, HCRYPTKEY hK, DWORD dwF, HCRYPTKEY *ph) {
  static BOOL (*r)(HCRYPTPROV,BYTE*,DWORD,HCRYPTKEY,DWORD,HCRYPTKEY*) = 0;
  char tmp[96]; int tl = 0;
  const char *pre = "ImportKey hProv=";
  int i = 0; while (pre[i]) { tmp[tl++] = pre[i]; i++; }
  unsigned long v = (unsigned long)hP;
  { char rb[20]; int ri = 0; if (v == 0) tmp[tl++] = '0'; while (v) { rb[ri++] = "0123456789abcdef"[v & 15]; v >>= 4; } while (ri) { tl++; tmp[tl-1] = rb[--ri]; } }
  tmp[tl++] = ' '; tmp[tl++] = 'f'; tmp[tl++] = '=';
  v = (unsigned long)dwF;
  { char rb[20]; int ri = 0; if (v == 0) tmp[tl++] = '0'; while (v) { rb[ri++] = "0123456789abcdef"[v & 15]; v >>= 4; } while (ri) { tl++; tmp[tl-1] = rb[--ri]; } }
  tmp[tl++] = ' '; tmp[tl++] = 'k'; tmp[tl++] = '=';
  v = (unsigned long)hK;
  { char rb[20]; int ri = 0; if (v == 0) tmp[tl++] = '0'; while (v) { rb[ri++] = "0123456789abcdef"[v & 15]; v >>= 4; } while (ri) { tl++; tmp[tl-1] = rb[--ri]; } }
  tmp[tl++] = ' ';
  emit(tmp, tl, pb, dwL);
  if (!r) r = dlsym(RTLD_NEXT, "CryptImportKey");
  return r(hP, pb, dwL, hK, dwF, ph);
}
BOOL CryptCreateHash(HCRYPTPROV hP, DWORD Algid, HCRYPTKEY hK, DWORD dwF, HCRYPTHASH *ph) {
  static BOOL (*r)(HCRYPTPROV,DWORD,HCRYPTKEY,DWORD,HCRYPTHASH*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptCreateHash");
  return r(hP, Algid, hK, dwF, ph);
}
BOOL CryptGenKey(HCRYPTPROV hP, DWORD Algid, DWORD dwF, HCRYPTKEY *ph) {
  log2("GenKey alg=", Algid, " flags=", (unsigned long)dwF);
  static BOOL (*r)(HCRYPTPROV,DWORD,DWORD,HCRYPTKEY*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptGenKey");
  return r(hP, Algid, dwF, ph);
}
BOOL CryptDeriveKey(HCRYPTPROV hP, DWORD Algid, HCRYPTHASH hH, DWORD dwF, HCRYPTKEY *ph) {
  log2("DeriveKey alg=", Algid, " flags=", (unsigned long)dwF);
  static BOOL (*r)(HCRYPTPROV,DWORD,HCRYPTHASH,DWORD,HCRYPTKEY*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptDeriveKey");
  return r(hP, Algid, hH, dwF, ph);
}
BOOL CryptHashData(HCRYPTHASH hH, const BYTE *pb, DWORD dwL, DWORD dwF) {
  log2("HashData len_hi=", (unsigned long)(dwL >> 16), " lo_low16_or_flags=", (unsigned long)dwF);
  static BOOL (*r)(HCRYPTHASH,const BYTE*,DWORD,DWORD) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptHashData");
  return r(hH, pb, dwL, dwF);
}
BOOL CryptGetUserKey(HCRYPTPROV hP, DWORD dwS, HCRYPTKEY *ph) {
  log2("GetUserKey spec=", dwS, " x=", 0);
  static BOOL (*r)(HCRYPTPROV,DWORD,HCRYPTKEY*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptGetUserKey");
  return r(hP, dwS, ph);
}
BOOL CryptDuplicateKey(HCRYPTKEY hK, void *r1, DWORD dwF, HCRYPTKEY *ph) {
  log2("DuplicateKey h=", (unsigned long)hK, " f=", (unsigned long)dwF);
  static BOOL (*r)(HCRYPTKEY,void*,DWORD,HCRYPTKEY*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptDuplicateKey");
  return r(hK, r1, dwF, ph);
}
BOOL CryptAcquireContextA(HCRYPTPROV *ph, const CHAR *pszC, const CHAR *pszP, DWORD dwT, DWORD dwF) {
  log2("AcquireContext type_hi=", (unsigned long)(dwT >> 16), " flags_lo=", (unsigned long)(dwF & 0xFFFF));
  static BOOL (*r)(HCRYPTPROV*,const CHAR*,const CHAR*,DWORD,DWORD) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptAcquireContextA");
  return r(ph, pszC, pszP, dwT, dwF);
}
typedef void EVP_MD_CTX; typedef void ENGINE;
int HMAC_Init_ex(EVP_MD_CTX *ctx, const void *key, int len, const void *md, ENGINE *impl) {
  log2("HMAC_Init keylen_hi=", (unsigned long)((unsigned)len >> 16), " lo=", (unsigned long)(len & 0xFFFF));
  static int (*r)(void*,const void*,int,const void*,void*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "HMAC_Init_ex");
  return r(ctx, key, len, md, impl);
}
int HMAC_Update(EVP_MD_CTX *ctx, const unsigned char *d, unsigned long n) {
  log2("HMAC_Update len_hi=", (unsigned long)(n >> 32), " lo=", (unsigned long)(n & 0xFFFFFFFF));
  static int (*r)(void*,const unsigned char*,unsigned long) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "HMAC_Update");
  return r(ctx, d, n);
}
int HMAC_Final(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *len) {
  log2("HMAC_Final x=", 0, " y=", 0);
  static int (*r)(void*,unsigned char*,unsigned int*) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "HMAC_Final");
  return r(ctx, md, len);
}
BOOL CryptDestroyKey(HCRYPTKEY hK) {
  log2("DestroyKey h=", (unsigned long)hK, " x=", 0);
  static BOOL (*r)(HCRYPTKEY) = 0;
  if (!r) r = dlsym(RTLD_NEXT, "CryptDestroyKey");
  return r(hK);
}

