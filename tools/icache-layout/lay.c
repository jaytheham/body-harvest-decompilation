/* lay <trace> <units.tsv> <frames-from> <frames-to> <seconds> [state.txt] [eval]
 * Exact direct-mapped icache replay of a trace window under a modified layout, with simulated
 * annealing over: (F) a function's position inside its own C object, (O) an object's position
 * in its segment. Segment starts stay fixed, so segment sizes do not change.
 * env: PENF = penalty (misses) per function moved from its original slot; PENO per object moved;
 *      HOTMIN = min accesses for a unit to be a move candidate; NOOBJ=1 disables object moves;
 *      ONLY=<substring> limits function moves to objects matching it; SHIFTS=a,b,.. outside-segment
 *      shifts (bytes) averaged into the cost (robustness), default 0.
 * state.txt: lines "obj <path>" in order, each followed by "  fn <name>" lines; read if it exists. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define MAXU 8192
#define MAXO 512
typedef struct { uint32_t a, b; int obj; char name[100]; uint64_t acc; int orig; } U;
typedef struct { char path[120]; int seg, isc, n, origpos; int fn[512]; int origfn[512]; } O;
static U u[MAXU]; static int nu; static O ob[MAXO]; static int no;
static int segord[3][MAXO], nseg[3]; static uint32_t segbase[3];
typedef struct { uint16_t unit; uint16_t len; uint32_t off; } R;
static R *T; static long NT;
static uint32_t nb[MAXU];
static int NS = 1; static int32_t SH[8] = {0};
static void place(int32_t shift) {
  for (int s = 0; s < 3; s++) { uint32_t cur = segbase[s] + (s == 1 ? shift : 0);
    for (int k = 0; k < nseg[s]; k++) { O *o = &ob[segord[s][k]]; for (int j = 0; j < o->n; j++) { U *x = &u[o->fn[j]]; nb[o->fn[j]] = cur; cur += x->b - x->a; } } }
}
static uint32_t tags[512];
static uint64_t replay(void) {
  memset(tags, 0xff, sizeof tags); uint64_t m = 0;
  for (long i = 0; i < NT; i++) { uint32_t s = nb[T[i].unit] + T[i].off; uint32_t l0 = (s & 0x7fffff) >> 5, l1 = ((s + T[i].len - 1) & 0x7fffff) >> 5;
    for (uint32_t l = l0; l <= l1; l++) if (tags[l & 511] != l) { tags[l & 511] = l; m++; } }
  return m;
}
static double penf, peno;
static int moved_fn(void) { int c = 0; for (int i = 0; i < no; i++) for (int j = 0; j < ob[i].n; j++) if (ob[i].fn[j] != ob[i].origfn[j]) { c++; } return c; }
static int moved_obj(void) { int c = 0; for (int s = 0; s < 3; s++) for (int k = 0; k < nseg[s]; k++) if (ob[segord[s][k]].origpos != k) c++; return c; }
static uint64_t last_m;
static double cost(void) { uint64_t t = 0; for (int i = 0; i < NS; i++) { place(SH[i]); t += replay(); } last_m = t / NS;
  return (double)t / NS + penf * moved_fn() + peno * moved_obj(); }
static int findobj(const char *p) { for (int i = 0; i < no; i++) if (!strcmp(ob[i].path, p)) return i; return -1; }
static int findunit(int o, const char *n) { for (int j = 0; j < ob[o].n; j++) if (!strcmp(u[ob[o].origfn[j]].name, n)) return ob[o].origfn[j]; return -1; }
static void save(const char *fn) { FILE *f = fopen(fn, "w"); for (int s = 0; s < 3; s++) for (int k = 0; k < nseg[s]; k++) { O *o = &ob[segord[s][k]]; fprintf(f, "obj %s\n", o->path); for (int j = 0; j < o->n; j++) fprintf(f, "  fn %s\n", u[o->fn[j]].name); } fclose(f); }
int main(int argc, char **argv) {
  FILE *f = fopen(argv[2], "r"); char line[512];
  while (fgets(line, sizeof line, f)) { U *x = &u[nu]; char p[120]; if (sscanf(line, "%x\t%x\t%119s\t%99s", &x->a, &x->b, p, x->name) != 4) continue;
    int o = findobj(p); if (o < 0) { o = no++; strcpy(ob[o].path, p); ob[o].isc = strstr(p, ".c.o") != NULL; ob[o].seg = x->a < 0x8006f000 ? 0 : x->a < 0x80200000 ? 1 : 2; }
    x->obj = o; x->orig = ob[o].n; ob[o].fn[ob[o].n] = nu; ob[o].origfn[ob[o].n] = nu; ob[o].n++; nu++; }
  fclose(f);
  for (int s = 0; s < 3; s++) segbase[s] = 0xffffffff;
  for (int i = 0; i < no; i++) { int s = ob[i].seg; ob[i].origpos = nseg[s]; segord[s][nseg[s]++] = i; if (u[ob[i].fn[0]].a < segbase[s]) segbase[s] = u[ob[i].fn[0]].a; }
  /* trace window */
  long fa = atol(argv[3]), fb = atol(argv[4]); int cap = 1 << 22; T = malloc(cap * sizeof(R));
  static int32_t own[1 << 18]; memset(own, 0xff, sizeof own);
  for (int i = 0; i < nu; i++) for (uint32_t l = (u[i].a & 0x7fffff) >> 5; l <= ((u[i].b - 1) & 0x7fffff) >> 5; l++) if (own[l] < 0) own[l] = i;
  f = fopen(argv[1], "rb"); fseek(f, 2080, SEEK_SET); static uint32_t buf[3 * 65536]; size_t got; long fr = 0; long unk = 0;
  while ((got = fread(buf, 12, 65536, f)) > 0) { for (size_t i = 0; i < got; i++) { uint32_t a = buf[3*i], b = buf[3*i+1], t = buf[3*i+2] >> 28;
      if (t == 1) { fr++; continue; } if (t != 0 || fr < fa * 3 || fr >= fb * 3) continue;  /* 3 VI fields per game frame */
      /* split at unit boundaries */
      while (a < b) { int32_t o = own[(a & 0x7fffff) >> 5]; int ui = -1;
        if (o >= 0) { for (int k = o; k < nu && u[k].a <= a; k++) if (a >= u[k].a && a < u[k].b) { ui = k; break; } }
        if (ui < 0) { unk++; break; }
        uint32_t e = b < u[ui].b ? b : u[ui].b;
        if (NT == cap) { cap *= 2; T = realloc(T, cap * sizeof(R)); }
        T[NT].unit = ui; T[NT].off = a - u[ui].a; T[NT].len = e - a; NT++; u[ui].acc++; a = e; } }
    if (fr >= fb * 3) break; }
  fclose(f);
  penf = getenv("PENF") ? atof(getenv("PENF")) : 3000; peno = getenv("PENO") ? atof(getenv("PENO")) : 0;
  if (getenv("SHIFTS")) { NS = 0; char *q = getenv("SHIFTS"); while (*q && NS < 8) { SH[NS++] = strtol(q, &q, 0); if (*q == ',') q++; } }
  /* load state */
  if (argc > 6 && (f = fopen(argv[6], "r"))) { int s = -1, k[3] = {0,0,0}, cur = -1, j = 0;
    while (fgets(line, sizeof line, f)) { char w[8], nm[160]; if (sscanf(line, "%7s %159s", w, nm) != 2) continue;
      if (!strcmp(w, "obj")) { cur = findobj(nm); if (cur < 0) { fprintf(stderr, "unknown obj %s\n", nm); return 1; } s = ob[cur].seg; segord[s][k[s]++] = cur; j = 0; }
      else { int x = findunit(cur, nm); if (x < 0) { fprintf(stderr, "unknown fn %s\n", nm); return 1; } ob[cur].fn[j++] = x; } }
    fclose(f); }
  double c0 = cost(); printf("ranges %ld (unknown %ld) frames %ld-%ld: misses %llu  moved fn %d obj %d  cost %.0f\n", NT, unk, fa, fb, (unsigned long long)last_m, moved_fn(), moved_obj(), c0);
  if (argc > 7) return 0;
  /* candidates */
  long hotmin = getenv("HOTMIN") ? atol(getenv("HOTMIN")) : 200; const char *only = getenv("ONLY");
  static int cand[MAXU]; int nc = 0; for (int i = 0; i < nu; i++) if (u[i].acc >= hotmin && ob[u[i].obj].isc && ob[u[i].obj].n > 1 && strncmp(u[i].name, ".L", 2) && (!only || strstr(ob[u[i].obj].path, only))) cand[nc++] = i;
  static int hobj[MAXO]; int nh = 0; for (int i = 0; i < no; i++) { long acc = 0; for (int j = 0; j < ob[i].n; j++) acc += u[ob[i].fn[j]].acc; if (acc && !getenv("NOOBJ") && !(ob[i].seg == 0 && ob[i].origpos == 0)) hobj[nh++] = i; }
  printf("candidates: %d functions, %d objects\n", nc, nh);
  srand(getenv("SEED") ? atoi(getenv("SEED")) : time(NULL)); double cur = c0, best = c0; double temp = getenv("TEMP") ? atof(getenv("TEMP")) : 2000;
  double t0 = clock() / (double)CLOCKS_PER_SEC, budget = atof(argv[5]); long it = 0, acc = 0;
  while (clock() / (double)CLOCKS_PER_SEC - t0 < budget) {
    int kind = (nh && rand() % 4 == 0) ? 1 : 0; int saveo[512], s = 0, *arr; int n;
    if (kind == 0) { if (!nc) continue; int x = cand[rand() % nc]; O *o = &ob[u[x].obj]; arr = o->fn; n = o->n; }
    else { int oi = hobj[rand() % nh]; s = ob[oi].seg; arr = segord[s]; n = nseg[s]; }
    memcpy(saveo, arr, sizeof(int) * n);
    int from, to; if (kind == 0) { int x = -1; do { x = cand[rand() % nc]; } while (0); O *o = &ob[u[x].obj]; arr = o->fn; n = o->n; memcpy(saveo, arr, sizeof(int) * n);
      from = -1; for (int k = 0; k < n; k++) if (arr[k] == x) from = k; to = rand() % n; }
    else { int oi = hobj[rand() % nh]; s = ob[oi].seg; arr = segord[s]; n = nseg[s]; memcpy(saveo, arr, sizeof(int) * n); from = -1; for (int k = 0; k < n; k++) if (arr[k] == oi) from = k; to = rand() % n; if (s == 0 && to == 0) continue; }
    if (from == to) continue; int v = arr[from];
    if (from < to) memmove(&arr[from], &arr[from + 1], sizeof(int) * (to - from)); else memmove(&arr[to + 1], &arr[to], sizeof(int) * (from - to)); arr[to] = v;
    double c = cost(); it++;
    if (c < cur || exp((cur - c) / temp) > rand() / (double)RAND_MAX) { cur = c; acc++; if (c < best) { best = c; if (argc > 6) save(argv[6]); } }
    else memcpy(arr, saveo, sizeof(int) * n);
    temp *= getenv("COOL") ? atof(getenv("COOL")) : 0.999; if (temp < 1) temp = 1;
  }
  printf("iterations %ld accepted %ld best cost %.0f (start %.0f)\n", it, acc, best, c0);
  return 0;
}
