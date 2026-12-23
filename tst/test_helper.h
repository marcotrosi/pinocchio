#ifndef TEST_HELPER_H
#define TEST_HELPER_H

#include "pinocchio.h"

extern int FailCnt; // number of failed tests

// compare the result of a call (just) with the expected value (must)
void test_string(p_string just, p_string must, char *file, size_t line); // does not free just
void test_new(p_string just, p_string must, char *file, size_t line);    // for functions that malloc, frees just
void test_uint(unsigned long long int just, unsigned long long int must, char *file, size_t line);
void test_sint(signed long long int just, signed long long int must, char *file, size_t line);
void test_float(long double just, long double must, char *file, size_t line);

// capture what is printed to stdout between begin and end, end returns a malloc'ed string
void     capture_begin(void);
p_string capture_end(void);

#endif // TEST_HELPER_H
