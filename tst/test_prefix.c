// tests the lib without its short names
#define PINOCCHIO_NO_SHORT_NAMES
#include "test_helper.h"

// names that conflict with the short names <<<
typedef struct { int x; } string;

static int len(int a)        { return a + 1; }
static int sub(int a, int b) { return a - b; }
static int join(int a)       { return a + 2; }
// >>>

void test_prefix(void)
{
   // own functions with the same names <<<
   string Own = { 3 };
   test_sint   ( len(Own.x)                                , 4                       , __FILE__ , __LINE__ );
   test_sint   ( sub(5, 3)                                 , 2                       , __FILE__ , __LINE__ );
   test_sint   ( join(1)                                   , 3                       , __FILE__ , __LINE__ );
   // >>>

   // create <<<
   test_new    ( p_str("foobar")                           , "foobar"                , __FILE__ , __LINE__ );
   test_new    ( p_strfmt("foo %d", 42)                    , "foo 42"                , __FILE__ , __LINE__ );
   test_new    ( p_join("foo", "bar")                      , "foobar"                , __FILE__ , __LINE__ );
   test_new    ( p_glue("-", "foo", "bar")                 , "foo-bar"               , __FILE__ , __LINE__ );
   test_new    ( p_rep("foo", 2, "_")                      , "foo_foo"               , __FILE__ , __LINE__ );
   test_new    ( p_left("foo", 5)                          , "foo  "                 , __FILE__ , __LINE__ );
   test_new    ( p_center("foo", 5)                        , " foo "                 , __FILE__ , __LINE__ );
   test_new    ( p_right("foo", 5, '_')                    , "__foo"                 , __FILE__ , __LINE__ );
   test_new    ( p_sub("foobar", -3)                       , "bar"                   , __FILE__ , __LINE__ );
   // >>>

   // change <<<
   p_string A = p_str(" Foo ");
   test_string ( p_strip(A)                                , "Foo"                   , __FILE__ , __LINE__ );
   test_string ( p_lower(A)                                , "foo"                   , __FILE__ , __LINE__ );
   test_string ( p_upper(A)                                , "FOO"                   , __FILE__ , __LINE__ );
   test_string ( p_rev(A)                                  , "OOF"                   , __FILE__ , __LINE__ );
   test_string ( p_creplace(A, 'O', 'x')                   , "xxF"                   , __FILE__ , __LINE__ );
   test_string ( p_append(A, "bar")                        , "xxFbar"                , __FILE__ , __LINE__ );
   test_string ( p_prepend(A, "foo")                       , "fooxxFbar"             , __FILE__ , __LINE__ );
   test_string ( p_lstrip(A, "f")                          , "ooxxFbar"              , __FILE__ , __LINE__ );
   test_string ( p_rstrip(A, "r")                          , "ooxxFba"               , __FILE__ , __LINE__ );
   p_freestr(A);
   // >>>

   // search <<<
   test_uint   ( p_len("foobar")                           , 6                       , __FILE__ , __LINE__ );
   test_uint   ( p_cindex("foobar", 'z')                   , P_NO_RESULT             , __FILE__ , __LINE__ );
   test_uint   ( p_ccount("foobar", 'o', 0, P_MAX_LEN)     , 2                       , __FILE__ , __LINE__ );
   test_uint   ( p_scount("foofoo", "foo")                 , 2                       , __FILE__ , __LINE__ );
   test_uint   ( p_hasChar("foobar", 'b')                  , true                    , __FILE__ , __LINE__ );
   test_uint   ( p_hasString("foobar", "oba")              , true                    , __FILE__ , __LINE__ );
   // >>>

   // convert <<<
   int x = 0;
   p_string Address = p_strfmt("%p", (void*)&x);
   test_new    ( p_p2s(x)                                  , Address                 , __FILE__ , __LINE__ );
   test_new    ( p_a2s(&x)                                 , Address                 , __FILE__ , __LINE__ );
   p_freestr(Address);
   test_new    ( p_i2s(-123)                               , "-123"                  , __FILE__ , __LINE__ );
   test_new    ( p_u2s(123)                                , "123"                   , __FILE__ , __LINE__ );
   test_new    ( p_f2s(1.5)                                , "1.500000"              , __FILE__ , __LINE__ );
   test_new    ( p_c2s('x')                                , "x"                     , __FILE__ , __LINE__ );
   test_new    ( p_b2s(true)                               , "true"                  , __FILE__ , __LINE__ );
   test_new    ( p_x2s(255)                                , "0xFF"                  , __FILE__ , __LINE__ );
   test_sint   ( p_s2i("-123")                             , -123                    , __FILE__ , __LINE__ );
   test_uint   ( p_s2u("123")                              , 123                     , __FILE__ , __LINE__ );
   test_sint   ( p_s2lli("-123")                           , -123                    , __FILE__ , __LINE__ );
   test_uint   ( p_s2llu("123")                            , 123                     , __FILE__ , __LINE__ );
   test_float  ( p_s2f("1.5")                              , 1.5                     , __FILE__ , __LINE__ );
   test_float  ( p_s2d("1.5")                              , 1.5                     , __FILE__ , __LINE__ );
   test_float  ( p_s2ld("1.5")                             , 1.5                     , __FILE__ , __LINE__ );
   // >>>

   // print <<<
   capture_begin(); p_print("foo", "bar"); test_new(capture_end(), "foo\tbar\n", __FILE__ , __LINE__);
   capture_begin(); p_iprint(1, 2); test_new(capture_end(), "1\t2\n", __FILE__ , __LINE__);
   // >>>

   // nested calls of the same macro <<<
   {
      p_string B = NULL;
      p_string C = NULL;
      test_new(p_join(B = p_join("a", "b"), C = p_join("c", "d")), "abcd", __FILE__ , __LINE__);
      p_freestr(B, C);
   }
   // >>>
}

// vim: fmr=<<<,>>> fdm=marker
