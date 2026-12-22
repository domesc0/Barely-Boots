#ifndef STR_H
#define STR_H

#define STR_JOIN_MAX 256

const char *str_join_int(const char *a, int b);
const char *str_join(const char *a, const char *b);
const char *itoa(int val);

#endif