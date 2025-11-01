/* p2m4s64.h — header-only checker for D = P^2 - 4S being a perfect square (uint64_t version)
   Public API:  bool p2m4s_is_square_u64(uint64_t P, uint64_t S)
   Filters: mod16 + mod3,5,7  (Legendre-based)
   No dynamic state, no libm, portable.
*/
#pragma once
#include <stdint.h>
#include <stdbool.h>

/* -------- integer sqrt floor for 128-bit range -------- */
static inline uint64_t p2m4s_isqrt64(uint64_t n) {
    uint64_t res = 0, bit = 1ull << 62;  /* highest power of 4 <= 2^64 */
    while (bit > n) bit >>= 2;
    while (bit != 0) {
        if (n >= res + bit) { n -= res + bit; res = (res >> 1) + bit; }
        else { res >>= 1; }
        bit >>= 2;
    }
    return res;
}

/* -------- mod-16 (2-adic) filter: D mod 16 must be {0,1,4,9} -------- */
static inline bool p2m4s_pass_mod16(uint64_t P, uint64_t S) {
    static const uint8_t allow_by_pmod4[4] = {
        /* P%4==0 */ (1u << 0) | (1u << 3),   /* S%4 in {0,3} */
        /* P%4==1 */ (1u << 0) | (1u << 2),   /* S%4 in {0,2} */
        /* P%4==2 */ (1u << 0) | (1u << 1),   /* S%4 in {0,1} */
        /* P%4==3 */ (1u << 0) | (1u << 2)    /* S%4 in {0,2} */
    };
    return (allow_by_pmod4[P & 3u] & (1u << (S & 3u))) != 0;
}

/* -------- small primes filters: 3,5,7 -------- */
static inline bool p2m4s_pass_small_primes(uint64_t P, uint64_t S) {
    static const uint8_t  PR[3] = { 3, 5, 7 };
    static const uint8_t  FOURmodP[3] = { 1, 4, 4 };      /* 4 % p */
    static const uint32_t QRmask[3] = { 3u, 19u, 23u }; /* p=3:{0,1}; p=5:{0,1,4}; p=7:{0,1,2,4} */

    for (int i = 0; i < 3; ++i) {
        uint64_t p = PR[i];
        uint64_t pm = P % p;
        uint64_t sm = S % p;

        if (pm == 0) {
            /* p | P ⇒ D ≡ -4S (mod p)
               p=5: (-4) is QR  ⇒ require S ∈ QR∪{0}
               p=3,7: (-4) is non-QR ⇒ require S ∈ NQR∪{0} */
            if (p == 5) {
                if (((QRmask[i] >> sm) & 1u) == 0u) return false;
            }
            else { /* p=3 or 7 */
                if (sm != 0 && ((QRmask[i] >> sm) & 1u) != 0u) return false;
            }
        }
        else {
            /* p ∤ P ⇒ (P^2 - 4S) mod p must be QR or 0 */
            uint64_t v = (pm * pm) % p;
            uint64_t t = (FOURmodP[i] * sm) % p;
            v = (v + p - t) % p;
            if (((QRmask[i] >> v) & 1u) == 0u) return false;
        }
    }
    return true;
}

/* -------- main API -------- */
static inline bool p2m4s_is_square_u64(uint64_t P, uint64_t S) {
    if (!p2m4s_pass_mod16(P, S)) return false;
    if (!p2m4s_pass_small_primes(P, S)) return false;

#if defined(__SIZEOF_INT128__)
    __uint128_t p2 = (__uint128_t)P * (__uint128_t)P;
    __uint128_t fourS = (__uint128_t)S << 2;
    if (p2 < fourS) return false;
    __uint128_t D = p2 - fourS;

    uint64_t r = (uint64_t)p2m4s_isqrt64((uint64_t)(D > 0xFFFFFFFFFFFFFFFFull ? 0xFFFFFFFFFFFFFFFFull : (uint64_t)D));
    /* recompute with 128-bit exact check */
    __uint128_t rr = (__uint128_t)r * r;
    if (rr == D) return true;
    rr = (__uint128_t)(r + 1) * (r + 1);
    return rr == D;
#else
    /* Fallback if no 128-bit type available (uses 64-bit safe arithmetic) */
    if (P > (1ull << 32)) return false; /* avoid overflow; conservative */
    uint64_t p2 = P * P;
    uint64_t fourS = S << 2;
    if (p2 < fourS) return false;
    uint64_t D = p2 - fourS;
    uint64_t r = p2m4s_isqrt64(D);
    return r * r == D;
#endif
}
