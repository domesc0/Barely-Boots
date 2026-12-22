#include "string.h"

const char *str_join(const char *a, const char *b) {
    static char buf[STR_JOIN_MAX];
    int i = 0;

    if (a) {
        while (*a && i < STR_JOIN_MAX - 1) {
            buf[i++] = *a++;
        }
    }

    if (b) {
        while (*b && i < STR_JOIN_MAX - 1) {
            buf[i++] = *b++;
        }
    }

    buf[i] = '\0';
    return buf;
}

const char *itoa(int value) {
    static char buf[16]; /* -2147483648 + '\0' */
    unsigned int u;
    int i = 0;
    int neg = 0;

    if (value < 0) {
        neg = 1;
        u = (unsigned int)(-(value + 1)) + 1u; /* INT_MIN safe */
    } else {
        u = (unsigned int)value;
    }

    if (u == 0) {
        buf[i++] = '0';
    } else {
        char tmp[12];
        int t = 0;
        while (u > 0) {
            tmp[t++] = (char)('0' + (u % 10u));
            u /= 10u;
        }
        while (t > 0) {
            buf[i++] = tmp[--t];
        }
    }

    if (neg) {
        /* elé rakjuk a '-' jelet */
        for (int j = i; j > 0; j--) {
            buf[j] = buf[j - 1];
        }
        buf[0] = '-';
        i++;
    }

    buf[i] = '\0';
    return buf;
}