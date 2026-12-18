/* Force-included (/FI) into the hosted RADV (ps4-radv5) build: radv_wddm2_caps.c calls getenv/strtoul without
 * <stdlib.h>, which clang 16 and later reject. Not for assembler sources (blake3 .S). */
#if !defined(__ASSEMBLER__) && !defined(RC_INVOKED)
#include <stdlib.h>
#endif
