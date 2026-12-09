/* Reference: reference/ultralib/src/libc/ll.c (libultra 2.0I). */
#define BUILD_VERSION 6
#include "bindings.h"
#include "PR/os_version.h"
unsigned long long __ull_rshift(unsigned long long a0, unsigned long long a1) {
    return a0 >> a1;
}

unsigned long long __ull_div(unsigned long long a0, unsigned long long a1) {
    return a0 / a1;
}

unsigned long long __ll_lshift(unsigned long long a0, unsigned long long a1) {
    return a0 << a1;
}

long long __ll_div(long long a0, long long a1) {
    return a0 / a1;
}

unsigned long long __ll_mul(unsigned long long a0, unsigned long long a1) {
    return a0 * a1;
}

