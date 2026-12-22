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
    static char buf[16]; // -2147483648 + '\0'
    unsigned int u;
    int i = 0;
    int neg = 0;

    if (value < 0) {
        neg = 1;
        u = (unsigned int)(-(value + 1)) + 1u; // INT_MIN safe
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

static void int_to_buf(int value, char *buf, int cap) {
    unsigned int u;
    char tmp[16];
    int t = 0;
    int i = 0;

    if (cap <= 1) {
        if (cap == 1) buf[0] = '\0';
        return;
    }

    if (value < 0) {
        buf[i++] = '-';
        u = (unsigned int)(-(value + 1)) + 1u;
    } else {
        u = (unsigned int)value;
    }

    if (u == 0) {
        tmp[t++] = '0';
    } else {
        while (u > 0 && t < (int)sizeof(tmp)) {
            tmp[t++] = (char)('0' + (u % 10u));
            u /= 10u;
        }
    }

    while (t > 0 && i < cap - 1) {
        buf[i++] = tmp[--t];
    }
    buf[i] = '\0';
}

const char *str_join_int(const char *a, int b) {
    char num[16];
    int_to_buf(b, num, sizeof(num));
    return str_join(a, num);
}