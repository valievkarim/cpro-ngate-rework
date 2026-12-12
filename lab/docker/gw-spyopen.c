#define _GNU_SOURCE
typedef long ssize_t; typedef unsigned int mode_t;
static long sc4(long n, long a, long b, long c, long d) {
  register long x8 __asm__("x8") = n;
  register long x0 __asm__("x0") = a;
  register long x1 __asm__("x1") = b;
  register long x2 __asm__("x2") = c;
  register long x3 __asm__("x3") = d;
  __asm__ volatile ("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3) : "memory", "cc");
  return x0;
}
static void wln(const char *s, unsigned long sl) {
  long fd = sc4(56, -100, (long)"/tmp/openspy.log", 0x241, 0644);
  if (fd < 0) return;
  sc4(64, fd, (long)s, sl, 0);
  sc4(57, fd, 0, 0, 0);
}
void *dlsym(void *h, const char *s);
#define RTLD_NEXT ((void*)-1L)
static int busy = 0;
static long (*real_openat)(int, const char*, int, mode_t) = 0;
static int interesting(const char *p, long rc) {
  if (rc < 0) return 1;
  const char *ks[] = {"cprocsp", "keys", "rdr", "reader", "HDIMAGE", "hdimage", "config", "var/opt", "etc/opt", "dsrf", "licen", 0};
  for (int i = 0; ks[i]; i++) {
    const char *k = ks[i]; const char *q = p; int first = k[0];
    while (*q) { if (*q == first) { const char *a = q+1; const char *b = k+1; while (*b && *a == *b) { a++; b++; } if (!*b) return 1; } q++; }
  }
  return 0;
}
long openat(int dfd, const char *path, int flags, mode_t mode) {
  if (!real_openat) {
    if (busy) return -38;
    busy = 1;
    real_openat = dlsym(RTLD_NEXT, "openat");
    busy = 0;
    if (!real_openat) return -38;
  }
  if (busy) return real_openat(dfd, path, flags, mode);
  busy = 1;
  long rc = real_openat(dfd, path, flags, mode);
  if (path && interesting(path, rc)) {
    char b[8200]; unsigned long n = 0;
    const char *pre = rc < 0 ? "ENOENT-ISH rc=" : "ok rc=";
    while (pre[n]) { b[n] = pre[n]; n++; }
    long v = rc < 0 ? -rc : rc; char nb[24]; int ni = 0;
    if (v == 0) nb[ni++] = '0';
    { char t[24]; int ti = 0; while (v) { t[ti++] = '0' + v % 10; v /= 10; } while (ti) nb[ni++] = t[--ti]; }
    for (int i = 0; i < ni; i++) b[n++] = nb[i];
    b[n++] = ' '; b[n++] = path[0] ? path[0] : '?';
    { int i = 1; while (path[i] && n < 8100) { b[n++] = path[i]; i++; } }
    b[n++] = '\n';
    long fd = sc4(56, -100, (long)"/tmp/openspy.log", 0x241, 0644);
    if (fd >= 0) { sc4(64, fd, (long)b, n, 0); sc4(57, fd, 0, 0, 0); }
  }
  busy = 0;
  return rc;
}

typedef void FILE;
static int (*real_open)(const char*, int, ...) = 0;
static FILE *(*real_fopen)(const char*, const char*) = 0;
static void marker(void) {
  long fd = sc4(56, -100, (long)"/tmp/spyloaded.txt", 0x241, 0644);
  if (fd >= 0) { const char m[] = "spy loaded\n"; sc4(64, fd, (long)m, sizeof(m)-1, 0); sc4(57, fd, 0, 0, 0); }
}
__attribute__((constructor)) static void onload(void) { marker(); }
static void logpath(const char *tag, const char *path, long rc) {
  if (!path) return;
  char b[8200]; unsigned long n = 0;
  while (tag[n]) { b[n] = tag[n]; n++; }
  long v = rc < 0 ? -rc : rc; char nb[24]; int ni = 0;
  if (v == 0) nb[ni++] = '0';
  { char t[24]; int ti = 0; while (v) { t[ti++] = '0' + v % 10; v /= 10; } while (ti) nb[ni++] = t[--ti]; }
  for (int i = 0; i < ni; i++) b[n++] = nb[i];
  b[n++] = ' ';
  int i = 0; while (path[i] && n < 8100) { b[n++] = path[i]; i++; }
  b[n++] = '\n';
  long fd = sc4(56, -100, (long)"/tmp/openspy.log", 0x241, 0644);
  if (fd >= 0) { sc4(64, fd, (long)b, n, 0); sc4(57, fd, 0, 0, 0); }
}
int open(const char *path, int flags, ...) {
  if (!real_open) {
    if (busy) return -38;
    busy = 1; real_open = dlsym(RTLD_NEXT, "open"); busy = 0;
    if (!real_open) return -38;
  }
  if (busy) return real_open(path, flags, 0);
  busy = 1;
  mode_t m = 0;
  if (flags & 0100) { __builtin_va_list ap; __builtin_va_start(ap, flags); m = __builtin_va_arg(ap, mode_t); __builtin_va_end(ap); }
  long rc = real_open(path, flags, m);
  if (path && interesting(path, rc)) logpath("open rc=", path, rc);
  busy = 0;
  return (int)rc;
}
FILE *fopen(const char *path, const char *mode) {
  if (!real_fopen) {
    if (busy) return 0;
    busy = 1; real_fopen = dlsym(RTLD_NEXT, "fopen"); busy = 0;
    if (!real_fopen) return 0;
  }
  if (busy) return real_fopen(path, mode);
  busy = 1;
  FILE *f = real_fopen(path, mode);
  if (path) logpath("fopen rc=", path, f ? 0 : -2);
  busy = 0;
  return f;
}
