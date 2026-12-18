/* icx <trace> <units.tsv> [top=40]: direct-mapped 16KB/32B icache replay with per-function attribution.
 * Classifies each miss as cold, capacity (also misses in a 512-line fully-associative LRU) or conflict,
 * and counts conflict misses by (missing function, evicted function) pair. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define NL (1u << 18)          /* lines in 8 MB of KSEG0 */
typedef struct { uint32_t a, b; char obj[120], name[100]; uint64_t acc, miss, conf, cold, ins; } U;
static U *u; static int nu; static int32_t owner[NL];
static uint32_t dm[512];  /* line id + 1, 0 = invalid */
static int32_t pv[NL], nx[NL]; static uint8_t in[NL], seen[NL]; static int head = -1, tail = -1, cnt = 0;
static void unl(int s) { if (pv[s] >= 0) nx[pv[s]] = nx[s]; else head = nx[s]; if (nx[s] >= 0) pv[nx[s]] = pv[s]; else tail = pv[s]; }
static void push(int s) { pv[s] = -1; nx[s] = head; if (head >= 0) pv[head] = s; head = s; if (tail < 0) tail = s; }
#define HS (1u << 22)
static uint64_t hk[HS]; static uint64_t hv[HS];
static void padd(uint32_t x, uint32_t y, uint64_t n) { uint64_t k = ((uint64_t)x << 32 | y) + 1; uint32_t h = (uint32_t)((k * 0x9E3779B97F4A7C15ull) >> 42);
  while (hk[h] && hk[h] != k) h = (h + 1) & (HS - 1); hk[h] = k; hv[h] += n; }
static uint64_t tot_acc, tot_miss, tot_conf, tot_cold, fills, frames, ins;
static inline uint64_t access(uint32_t line, uint64_t mult) {
  int32_t o = owner[line];
  if (o >= 0) u[o].acc += mult;
  tot_acc += mult;
  uint32_t idx = line & 511; int fa = in[line];
  if (fa) { unl(line); push(line); } else { if (cnt == 512) { int t = tail; unl(t); in[t] = 0; cnt--; } push(line); in[line] = 1; cnt++; }
  if (dm[idx] == line + 1) return 0;
  uint32_t old = dm[idx]; dm[idx] = line + 1;
  tot_miss += mult; if (o >= 0) u[o].miss += mult;
  if (!seen[line]) { seen[line] = 1; tot_cold++; if (o >= 0) u[o].cold++; return 1; }
  if (fa) { tot_conf += mult; if (o >= 0) u[o].conf += mult; int32_t v = old ? owner[old - 1] : -1; padd(o < 0 ? 0xffffffffu : (uint32_t)o, v < 0 ? 0xffffffffu : (uint32_t)v, mult); }
  return 1;
}
static int cmpc(const void *x, const void *y) { const U *a = *(U **)x, *b = *(U **)y; return a->conf < b->conf ? 1 : a->conf > b->conf ? -1 : 0; }
static int cmpm(const void *x, const void *y) { const U *a = *(U **)x, *b = *(U **)y; return a->miss < b->miss ? 1 : a->miss > b->miss ? -1 : 0; }
int main(int argc, char **argv) {
  int top = argc > 3 ? atoi(argv[3]) : 40;
  memset(owner, 0xff, sizeof owner);
  FILE *f = fopen(argv[2], "r"); char line[512]; int cap = 16384; u = calloc(cap, sizeof(U));
  while (fgets(line, sizeof line, f)) { U *x = &u[nu]; if (sscanf(line, "%x\t%x\t%119s\t%99s", &x->a, &x->b, x->obj, x->name) == 4) {
      for (uint32_t l = (x->a & 0x7fffff) >> 5; l <= ((x->b - 1) & 0x7fffff) >> 5; l++) if (owner[l] < 0) owner[l] = nu; nu++; } }
  fclose(f);
  f = fopen(argv[1], "rb"); fseek(f, 32, SEEK_SET); uint32_t init[512]; fread(init, 4, 512, f);
  for (int i = 0; i < 512; i++) if (init[i] != 0xffffffffu) { uint32_t l = (init[i] & 0x7fffff) >> 5; dm[i] = l + 1; seen[l] = 1; push(l); in[l] = 1; cnt++; }
  fseek(f, 2080, SEEK_SET);
  static uint32_t buf[3 * 65536]; size_t got;
  while ((got = fread(buf, 12, 65536, f)) > 0) for (size_t i = 0; i < got; i++) {
    uint32_t a = buf[3 * i], b = buf[3 * i + 1], t = buf[3 * i + 2] >> 28, c = buf[3 * i + 2] & 0x0fffffff;
    if (t == 1) { frames++; continue; } if (t == 2) { fills++; continue; } if (t != 0) continue;
    uint32_t l0 = (a & 0x7fffff) >> 5, l1 = ((b - 1) & 0x7fffff) >> 5;
    ins += (uint64_t)(b - a) / 4 * c; int32_t o0 = owner[l0]; if (o0 >= 0) u[o0].ins += (uint64_t)(b - a) / 4 * c;
    for (uint32_t l = l0; l <= l1; l++) access(l, 1);
    if (c > 1) { uint64_t m = 0; for (uint32_t l = l0; l <= l1; l++) m += access(l, c - 1); (void)m; }
  }
  printf("instr %llu  line acc %llu  DM misses %llu (recorded fills %llu)  cold %llu  conflict %llu  capacity %llu  VI frames %llu\n",
    (unsigned long long)ins, (unsigned long long)tot_acc, (unsigned long long)tot_miss, (unsigned long long)fills, (unsigned long long)tot_cold,
    (unsigned long long)tot_conf, (unsigned long long)(tot_miss - tot_conf - tot_cold), (unsigned long long)frames);
  U **p = malloc(nu * sizeof(U *)); for (int i = 0; i < nu; i++) p[i] = &u[i];
  qsort(p, nu, sizeof(U *), cmpm);
  printf("\n== top by misses: misses conflict capacity  size  instr  name  obj\n");
  for (int i = 0; i < top && i < nu; i++) printf("%8llu %8llu %8llu %6u %10llu  %s  %s\n", (unsigned long long)p[i]->miss, (unsigned long long)p[i]->conf,
      (unsigned long long)(p[i]->miss - p[i]->conf - p[i]->cold), p[i]->b - p[i]->a, (unsigned long long)p[i]->ins, p[i]->name, p[i]->obj);
  /* pairs */
  typedef struct { uint64_t n; uint32_t x, y; } P; P *pp = malloc(sizeof(P) * 200000); int np = 0;
  for (uint32_t h = 0; h < HS; h++) if (hk[h] && np < 200000) { uint64_t k = hk[h] - 1; pp[np].n = hv[h]; pp[np].x = k >> 32; pp[np].y = (uint32_t)k; np++; }
  for (int i = 0; i < np; i++) for (int j = i + 1; j < np && j < i + 1; j++) ;
  int cmpp(const void *a, const void *b) { const P *x = a, *y = b; return x->n < y->n ? 1 : x->n > y->n ? -1 : 0; }
  qsort(pp, np, sizeof(P), cmpp);
  printf("\n== top conflict pairs: count  missing-function (addr)  <- evicted-function (addr)\n");
  for (int i = 0; i < top * 2 && i < np; i++) { U *x = pp[i].x == 0xffffffffu ? NULL : &u[pp[i].x], *y = pp[i].y == 0xffffffffu ? NULL : &u[pp[i].y];
    printf("%8llu  %s (%x+%x)  <-  %s (%x+%x)\n", (unsigned long long)pp[i].n, x ? x->name : "?", x ? x->a : 0, x ? x->b - x->a : 0, y ? y->name : "?", y ? y->a : 0, y ? y->b - y->a : 0); }
  return 0;
}
