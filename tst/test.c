#include "test_helper.h"

void test_prefix(void); // in test_prefix.c

int main(void)
{

   // cindex <<<
   test_uint   ( cindex(NULL, 'b', 1, 0)                   , NO_RESULT               , __FILE__ , __LINE__ ); // null
   test_uint   ( cindex("", 'b', 1, 0)                     , NO_RESULT               , __FILE__ , __LINE__ ); // empty string
   test_uint   ( cindex("foobar", 'z', 1, 0)               , NO_RESULT               , __FILE__ , __LINE__ ); // not found
   test_uint   ( cindex("foobar", 'f', 1, 10)              , NO_RESULT               , __FILE__ , __LINE__ ); // outside
   test_uint   ( cindex("foofoo", 'f', 0, 0)               , NO_RESULT               , __FILE__ , __LINE__ ); // zeroth occurrence
   test_uint   ( cindex("foobar", 'b', 1, 0)               , 3                       , __FILE__ , __LINE__ ); // normal
   test_uint   ( cindex("foofoo", 'f', 1, 0)               , 0                       , __FILE__ , __LINE__ ); // first
   test_uint   ( cindex("foofoo", 'f', 2, 0)               , 3                       , __FILE__ , __LINE__ ); // second
   test_uint   ( cindex("foofoo", 'o', 3, 0)               , 4                       , __FILE__ , __LINE__ ); // third
   test_uint   ( cindex("foofoo", 'f', 1, 1)               , 3                       , __FILE__ , __LINE__ ); // first after start
   test_uint   ( cindex("foofoo", 'o', -3, MAX_LEN)        , 2                       , __FILE__ , __LINE__ ); // third last from end
   test_uint   ( cindex("foofoo", 'o', -2, 3)              , 1                       , __FILE__ , __LINE__ ); // second last from index 3
   test_uint   ( cindex("foofoo", '\0', 1, 0)              , 6                       , __FILE__ , __LINE__ ); // find terminator
   test_uint   ( cindex("foobar", 'z', -1, MAX_LEN)        , NO_RESULT               , __FILE__ , __LINE__ ); // not found backwards
   test_uint   ( cindex("foobar", 'f', -1, MAX_LEN)        , 0                       , __FILE__ , __LINE__ ); // first character backwards
   test_uint   ( cindex("knock knock", 'o')                , 2                       , __FILE__ , __LINE__ ); // default n and start
   test_uint   ( cindex("knock knock", 'o', -1)            , 8                       , __FILE__ , __LINE__ ); // default start for negative n
   // >>>

   // ccount <<<
   test_uint   ( ccount(NULL, 'o', 0, MAX_LEN)             , 0                       , __FILE__ , __LINE__ ); // null
   test_uint   ( ccount("", 'f', 0, MAX_LEN)               , 0                       , __FILE__ , __LINE__ ); // empty string
   test_uint   ( ccount("foobar", 'o', 0, MAX_LEN)         , 2                       , __FILE__ , __LINE__ ); // normal
   test_uint   ( ccount("foobar", 'o', 3, 2)               , 0                       , __FILE__ , __LINE__ ); // end < start
   test_uint   ( ccount("foobar", '\0', 0, MAX_LEN)        , 1                       , __FILE__ , __LINE__ ); // count terminator
   test_uint   ( ccount("foobar", 'f', 0, 0)               , 1                       , __FILE__ , __LINE__ ); // start == end
   test_uint   ( ccount("foobar", 'o', 0, 0)               , 0                       , __FILE__ , __LINE__ ); // start == end
   test_uint   ( ccount("foobar", 'o', 0, 1)               , 1                       , __FILE__ , __LINE__ ); // limit range
   test_uint   ( ccount("knock knock", 'o')                , 2                       , __FILE__ , __LINE__ ); // default range
   test_uint   ( ccount("knock knock", 'o', 3)             , 1                       , __FILE__ , __LINE__ ); // default end
   // >>>

   // creplace <<<
   test_string ( creplace(NULL, ' ', ' ', 0, 0, MAX_LEN)   , NULL                    , __FILE__ , __LINE__ ); // null
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 0, 0, MAX_LEN) , "fxxbar" , __FILE__ , __LINE__ ); free(input); } // all
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 1, 0, MAX_LEN) , "fxobar" , __FILE__ , __LINE__ ); free(input); } // first only
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 2, 0, MAX_LEN) , "fxxbar" , __FILE__ , __LINE__ ); free(input); } // first two
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 0, 1, MAX_LEN) , "fxxbar" , __FILE__ , __LINE__ ); free(input); } // start before match
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 0, 2, MAX_LEN) , "foxbar" , __FILE__ , __LINE__ ); free(input); } // start in between
   { string input = str("foobar"); test_string ( creplace(input, 'o', 'x', 0, 3, MAX_LEN) , "foobar" , __FILE__ , __LINE__ ); free(input); } // start after last match
   { string input = str("foobar"); test_string ( creplace(input, 'r', 'x', 0, 0, MAX_LEN) , "foobax" , __FILE__ , __LINE__ ); free(input); } // last character
   { string input = str("foobar"); test_string ( creplace(input, 'r', 'x', 0, 0, 5) , "foobax" , __FILE__ , __LINE__ ); free(input); } // end on match
   { string input = str("foobar"); test_string ( creplace(input, 'r', 'x', 0, 0, 4) , "foobar" , __FILE__ , __LINE__ ); free(input); } // end before match
   { string input = str("knock knock"); test_string ( creplace(input, 'k', 'g') , "gnocg gnocg" , __FILE__ , __LINE__ ); free(input); } // default n and range
   // >>>

   // str <<<
   test_new    ( str("foobar")                             , "foobar"                , __FILE__ , __LINE__ ); // from literal
   test_new    ( str("")                                   , ""                      , __FILE__ , __LINE__ ); // empty string
   test_new    ( str(NULL)                                 , NULL                    , __FILE__ , __LINE__ ); // null
   { string A = str("foobar"); string B = str(A); test_uint(A != B, true, __FILE__ , __LINE__); test_string(B, A, __FILE__ , __LINE__); freestr(A, B); } // from string, must be a copy
   // >>>

   // strfmt <<<
   test_new    ( strfmt("foo %d bar", 42)                  , "foo 42 bar"            , __FILE__ , __LINE__ ); // normal
   test_new    ( strfmt("foobar")                          , "foobar"                , __FILE__ , __LINE__ ); // no values
   test_new    ( strfmt(NULL)                              , NULL                    , __FILE__ , __LINE__ ); // null
   { string A = rep("x", 3000); string B = strfmt("%s", A); test_uint(len(B), P_BUFFERSIZE-1, __FILE__ , __LINE__); freestr(A, B); } // cut to buffer size
   // >>>

   // freestr <<<
   { string A = str("foo"); string B = NULL; freestr(A, B); } // must not crash on null
   // >>>

   // len <<<
   test_uint   ( len("foobar")                             , 6                       , __FILE__ , __LINE__ ); // normal
   test_uint   ( len("")                                   , 0                       , __FILE__ , __LINE__ ); // empty string
   test_uint   ( len(NULL)                                 , 0                       , __FILE__ , __LINE__ ); // null
   // >>>

   // append <<<
   { string input = str("foobar"); append(input, "2000", " rocks"); test_string(input, "foobar2000 rocks", __FILE__ , __LINE__); free(input); } // normal
   { string input = str("foobar"); append(input, NULL); test_string(input, "foobar", __FILE__ , __LINE__); free(input); } // null is skipped
   { string input = NULL; test_string(append(input, "foo"), NULL, __FILE__ , __LINE__); } // null
   // >>>

   // prepend <<<
   { string input = str("foobar"); prepend(input, "2000", " rocks"); test_string(input, "2000 rocksfoobar", __FILE__ , __LINE__); free(input); } // normal
   { string input = str("foobar"); prepend(input, NULL); test_string(input, "foobar", __FILE__ , __LINE__); free(input); } // null is skipped
   { string input = NULL; test_string(prepend(input, "foo"), NULL, __FILE__ , __LINE__); } // null
   // >>>

   // join <<<
   test_new    ( join("this ", "is ", "foobar")            , "this is foobar"        , __FILE__ , __LINE__ ); // normal
   test_new    ( join("foo")                               , "foo"                   , __FILE__ , __LINE__ ); // single
   test_new    ( join("foo", NULL, "bar")                  , "foobar"                , __FILE__ , __LINE__ ); // null is skipped
   test_new    ( join("", "")                              , ""                      , __FILE__ , __LINE__ ); // empty strings
   // >>>

   // glue <<<
   test_new    ( glue(" ", "this", "is", "foobar")         , "this is foobar"        , __FILE__ , __LINE__ ); // normal
   test_new    ( glue(", ", "foo", "bar")                  , "foo, bar"              , __FILE__ , __LINE__ ); // longer glue
   test_new    ( glue("-", "foo")                          , "foo"                   , __FILE__ , __LINE__ ); // single, no glue
   test_new    ( glue("-", "foo", NULL, "bar")             , "foo-bar"               , __FILE__ , __LINE__ ); // null is skipped
   test_new    ( glue("-", NULL, "bar")                    , "bar"                   , __FILE__ , __LINE__ ); // leading null is skipped
   test_new    ( glue(NULL, "foo", "bar")                  , "foobar"                , __FILE__ , __LINE__ ); // null glue
   // >>>

   // rep <<<
   test_new    ( rep("foo", 3)                             , "foofoofoo"             , __FILE__ , __LINE__ ); // no glue
   test_new    ( rep("foo", 3, "_")                        , "foo_foo_foo"           , __FILE__ , __LINE__ ); // with glue
   test_new    ( rep("foo", 1, "_")                        , "foo"                   , __FILE__ , __LINE__ ); // once
   test_new    ( rep("foo", 0)                             , ""                      , __FILE__ , __LINE__ ); // zero times
   test_new    ( rep(NULL, 3)                              , NULL                    , __FILE__ , __LINE__ ); // null
   // >>>

   // left <<<
   test_new    ( left("foobar", 10)                        , "foobar    "            , __FILE__ , __LINE__ ); // default fill character
   test_new    ( left("foobar", 10, '_')                   , "foobar____"            , __FILE__ , __LINE__ ); // with fill character
   test_new    ( left("foobar", 3)                         , "foo"                   , __FILE__ , __LINE__ ); // width < length
   test_new    ( left("foobar", 6)                         , "foobar"                , __FILE__ , __LINE__ ); // width == length
   test_new    ( left("foobar", 0)                         , ""                      , __FILE__ , __LINE__ ); // zero width
   test_new    ( left(NULL, 3)                             , NULL                    , __FILE__ , __LINE__ ); // null
   // >>>

   // center <<<
   test_new    ( center("foobar", 10)                      , "  foobar  "            , __FILE__ , __LINE__ ); // default fill character
   test_new    ( center("foobar", 9, '_')                  , "_foobar__"             , __FILE__ , __LINE__ ); // with fill character
   test_new    ( center("foobar", 3)                       , "foo"                   , __FILE__ , __LINE__ ); // width < length
   test_new    ( center("foobar", 6)                       , "foobar"                , __FILE__ , __LINE__ ); // width == length
   test_new    ( center("foobar", 0)                       , ""                      , __FILE__ , __LINE__ ); // zero width
   test_new    ( center(NULL, 3)                           , NULL                    , __FILE__ , __LINE__ ); // null
   // >>>

   // right <<<
   test_new    ( right("foobar", 10)                       , "    foobar"            , __FILE__ , __LINE__ ); // default fill character
   test_new    ( right("foobar", 10, '_')                  , "____foobar"            , __FILE__ , __LINE__ ); // with fill character
   test_new    ( right("foobar", 3)                        , "bar"                   , __FILE__ , __LINE__ ); // width < length
   test_new    ( right("foobar", 6)                        , "foobar"                , __FILE__ , __LINE__ ); // width == length
   test_new    ( right("foobar", 0)                        , ""                      , __FILE__ , __LINE__ ); // zero width
   test_new    ( right(NULL, 3)                            , NULL                    , __FILE__ , __LINE__ ); // null
   // >>>

   // sub <<<
   test_new    ( sub("foobar2000", 1)                      , "foobar2000"            , __FILE__ , __LINE__ ); // whole string
   test_new    ( sub("foobar2000", 4,6)                    , "bar"                   , __FILE__ , __LINE__ ); // from left
   test_new    ( sub("foobar2000", -4)                     , "2000"                  , __FILE__ , __LINE__ ); // from right
   test_new    ( sub("foobar2000", 2,-6)                   , "ooba"                  , __FILE__ , __LINE__ ); // mixed
   test_new    ( sub("foobar2000", -4,-3)                  , "20"                    , __FILE__ , __LINE__ ); // negative range
   test_new    ( sub("foobar2000", 0)                      , "foobar2000"            , __FILE__ , __LINE__ ); // start is limited to 1
   test_new    ( sub("foobar2000", 8,99)                   , "000"                   , __FILE__ , __LINE__ ); // end is limited to length
   test_new    ( sub("foobar2000", 6,4)                    , ""                      , __FILE__ , __LINE__ ); // end < start
   test_new    ( sub("foobar2000", 1,-20)                  , ""                      , __FILE__ , __LINE__ ); // end is left of string
   test_new    ( sub("foobar2000", 99)                     , ""                      , __FILE__ , __LINE__ ); // start is right of string
   test_new    ( sub(NULL, 1)                              , NULL                    , __FILE__ , __LINE__ ); // null
   // >>>

   // lower <<<
   { string input = str("FooBar1"); test_string ( lower(input) , "foobar1" , __FILE__ , __LINE__ ); free(input); } // normal
   test_string ( lower(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // upper <<<
   { string input = str("FooBar1"); test_string ( upper(input) , "FOOBAR1" , __FILE__ , __LINE__ ); free(input); } // normal
   test_string ( upper(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // rev <<<
   { string input = str("foobar"); test_string ( rev(input) , "raboof" , __FILE__ , __LINE__ ); free(input); } // even length
   { string input = str("abc"); test_string ( rev(input) , "cba" , __FILE__ , __LINE__ ); free(input); } // odd length
   { string input = str(""); test_string ( rev(input) , "" , __FILE__ , __LINE__ ); free(input); } // empty string
   test_string ( rev(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // strip <<<
   { string input = str(" \t foo bar \n"); test_string ( strip(input) , "foo bar" , __FILE__ , __LINE__ ); free(input); } // default charlist
   { string input = str("__foobar__"); test_string ( strip(input, "_") , "foobar" , __FILE__ , __LINE__ ); free(input); } // with charlist
   { string input = str("   "); test_string ( strip(input) , "" , __FILE__ , __LINE__ ); free(input); } // nothing left
   { string input = str(" foo "); test_string ( strip(input, "") , " foo " , __FILE__ , __LINE__ ); free(input); } // empty charlist
   test_string ( strip(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // lstrip <<<
   { string input = str(" \t foo bar \n"); test_string ( lstrip(input) , "foo bar \n" , __FILE__ , __LINE__ ); free(input); } // default charlist
   { string input = str("__foobar__"); test_string ( lstrip(input, "_") , "foobar__" , __FILE__ , __LINE__ ); free(input); } // with charlist
   { string input = str("   "); test_string ( lstrip(input) , "" , __FILE__ , __LINE__ ); free(input); } // nothing left
   { string input = str(" foo "); test_string ( lstrip(input, "") , " foo " , __FILE__ , __LINE__ ); free(input); } // empty charlist
   test_string ( lstrip(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // rstrip <<<
   { string input = str(" \t foo bar \n"); test_string ( rstrip(input) , " \t foo bar" , __FILE__ , __LINE__ ); free(input); } // default charlist
   { string input = str("__foobar__"); test_string ( rstrip(input, "_") , "__foobar" , __FILE__ , __LINE__ ); free(input); } // with charlist
   { string input = str("   "); test_string ( rstrip(input) , "" , __FILE__ , __LINE__ ); free(input); } // nothing left
   { string input = str(" foo "); test_string ( rstrip(input, "") , " foo " , __FILE__ , __LINE__ ); free(input); } // empty charlist
   test_string ( rstrip(NULL) , NULL , __FILE__ , __LINE__ ); // null
   // >>>

   // scount <<<
   test_uint   ( scount("foofoo", "foo")                   , 2                       , __FILE__ , __LINE__ ); // normal
   test_uint   ( scount("aaaa", "aa")                      , 2                       , __FILE__ , __LINE__ ); // matches do not overlap
   test_uint   ( scount("foobar", "x")                     , 0                       , __FILE__ , __LINE__ ); // not found
   test_uint   ( scount("", "x")                           , 0                       , __FILE__ , __LINE__ ); // empty string
   test_uint   ( scount("foobar", "")                      , 0                       , __FILE__ , __LINE__ ); // empty search string
   test_uint   ( scount(NULL, "x")                         , 0                       , __FILE__ , __LINE__ ); // null
   test_uint   ( scount("foobar", NULL)                    , 0                       , __FILE__ , __LINE__ ); // null search string
   // >>>

   // hasChar / hasString <<<
   test_uint   ( hasChar("foobar", 'b')                    , true                    , __FILE__ , __LINE__ ); // found
   test_uint   ( hasChar("foobar", 'x')                    , false                   , __FILE__ , __LINE__ ); // not found
   test_uint   ( hasString("foobar", "oba")                , true                    , __FILE__ , __LINE__ ); // found
   test_uint   ( hasString("foobar", "abo")                , false                   , __FILE__ , __LINE__ ); // not found
   // >>>

   // conversion to string <<<
   test_new    ( i2s(-123)                                 , "-123"                  , __FILE__ , __LINE__ ); // signed
   test_new    ( i2s(LLONG_MIN)                            , "-9223372036854775808"  , __FILE__ , __LINE__ ); // signed minimum
   test_new    ( u2s(123)                                  , "123"                   , __FILE__ , __LINE__ ); // unsigned
   test_new    ( u2s(ULLONG_MAX)                           , "18446744073709551615"  , __FILE__ , __LINE__ ); // unsigned maximum
   test_new    ( f2s(123.456)                              , "123.456000"            , __FILE__ , __LINE__ ); // float
   test_new    ( c2s('x')                                  , "x"                     , __FILE__ , __LINE__ ); // character
   test_new    ( b2s(true)                                 , "true"                  , __FILE__ , __LINE__ ); // true
   test_new    ( b2s(false)                                , "false"                 , __FILE__ , __LINE__ ); // false
   test_new    ( x2s(255)                                  , "0xFF"                  , __FILE__ , __LINE__ ); // hex
   test_new    ( x2s(-1)                                   , "0xFFFFFFFFFFFFFFFF"    , __FILE__ , __LINE__ ); // hex, all bits set
   { int x = 0; string must = strfmt("%p", (void*)&x); test_new(p2s(x), must, __FILE__ , __LINE__); test_new(a2s(&x), must, __FILE__ , __LINE__); free(must); } // address of variable, address in pointer
   // >>>

   // conversion from string <<<
   test_sint   ( s2i("-123")                               , -123                    , __FILE__ , __LINE__ ); // long
   test_uint   ( s2u("123")                                , 123                     , __FILE__ , __LINE__ ); // unsigned long
   test_sint   ( s2lli("-9223372036854775808")             , LLONG_MIN               , __FILE__ , __LINE__ ); // long long
   test_uint   ( s2llu("18446744073709551615")             , ULLONG_MAX              , __FILE__ , __LINE__ ); // unsigned long long
   test_float  ( s2f("123.456")                            , 123.456                 , __FILE__ , __LINE__ ); // float
   test_float  ( s2d("123.456")                            , 123.456                 , __FILE__ , __LINE__ ); // double
   test_float  ( s2ld("123.456")                           , 123.456                 , __FILE__ , __LINE__ ); // long double
   // >>>

   // print / iprint <<<
   capture_begin(); print("foo", "bar"); test_new(capture_end(), "foo\tbar\n", __FILE__ , __LINE__); // tab separated
   capture_begin(); print("foo", NULL); test_new(capture_end(), "foo\tNULL\n", __FILE__ , __LINE__); // null
   capture_begin(); iprint(1, -2, 3); test_new(capture_end(), "1\t-2\t3\n", __FILE__ , __LINE__); // tab separated
   // >>>

   // escape sequences <<<
   test_string ( FG_RED "x" TXT_OFF , "\e[31mx\e[0m" , __FILE__ , __LINE__ );
   test_string ( FG_CLR(13) , "\e[38;5;13m" , __FILE__ , __LINE__ );
   test_string ( BG_CLR(58) , "\e[48;5;58m" , __FILE__ , __LINE__ );
   test_string ( FG_RGB(1,2,3) , "\e[38;2;1;2;3m" , __FILE__ , __LINE__ );
   test_string ( BG_RGB(1,2,3) , "\e[48;2;1;2;3m" , __FILE__ , __LINE__ );
   // >>>

   // nested calls <<<
   { string A = NULL; string B = NULL; test_new(join(A = join("a", "b"), B = glue("-", "c", "d")), "abc-d", __FILE__ , __LINE__); freestr(A, B); } // same macro in itself
   { string A = NULL; string B = NULL; test_new(rep(A = rep("x", 2), 2, B = rep("-", 3)), "xx---xx", __FILE__ , __LINE__); freestr(A, B); } // also as optional parameter
   { size_t len = len("foobar"); test_uint(len, 6, __FILE__ , __LINE__); } // variable with the name of a function
   // >>>

   test_prefix();

   // version <<<
   test_new    ( strfmt("%d.%d.%d", PINOCCHIO_VERSION_MAJOR, PINOCCHIO_VERSION_MINOR, PINOCCHIO_VERSION_PATCH), PINOCCHIO_VERSION, __FILE__ , __LINE__ ); // text and numbers must match
   // >>>

   if(FailCnt > 0)
   {
      fprintf(stderr, "%d test(s) failed\n", FailCnt);
      return 1;
   }

   return 0;
}

// vim: fmr=<<<,>>> fdm=marker
