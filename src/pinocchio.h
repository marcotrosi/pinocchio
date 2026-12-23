#ifndef PINOCCHIO_H
#define PINOCCHIO_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdint.h>
#include <malloc/malloc.h>

// version <<<
// before 1.0.0 every new minor version can break programs
#define PINOCCHIO_VERSION_MAJOR 0
#define PINOCCHIO_VERSION_MINOR 1
#define PINOCCHIO_VERSION_PATCH 0
#define PINOCCHIO_VERSION       "0.1.0"
// >>>

typedef char* p_string;

p_string p_str(const p_string s);
p_string p_strfmt(const p_string s, ...);
p_string p_lower(p_string s);
p_string p_upper(p_string s);
p_string p_rev(p_string s);
size_t p_len(p_string s);

p_string p_x2s(long long int x);
p_string p_i2s(signed long long int x);
p_string p_u2s(unsigned long long int x);
p_string p_f2s(long double x);
p_string p_c2s(char x);
p_string p_b2s(bool x);

// internal functions used by macros
void   p_impl_freestr(int n, ...);
void   p_impl_print(int n, ...);
void   p_impl_iprint(int n, ...);
// uprint
// xprint
// fprint
// cprint
// pprint
// bprint

p_string p_impl_join(int n, ...);
p_string p_impl_glue(char *g, int n, ...);
p_string p_impl_rep(p_string s, unsigned int n, p_string g);
p_string p_impl_append(p_string *s, int n, ...);
p_string p_impl_prepend(p_string *s, int n, ...);
p_string p_impl_sub(p_string s, int i, int j);
p_string p_impl_center(p_string s, unsigned int w, char c);
p_string p_impl_left(p_string s, unsigned int w, char c);
p_string p_impl_right(p_string s, unsigned int w, char c);
p_string p_impl_a2s(void *x);
p_string p_impl_strip(p_string s, char side, p_string w);
size_t p_impl_cindex(p_string s, char c, int n, size_t start);
size_t p_impl_ccount(p_string s, char c, size_t start, size_t end);
p_string p_impl_creplace(p_string s, char c, char r, size_t n, size_t start, size_t end);
size_t p_impl_scount(p_string s, p_string ss/*, size_t start, size_t end*/);

// TODO make P_BUFFERSIZE setable from commandline
#define P_BUFFERSIZE 1024
#define P_NO_RESULT SIZE_MAX
#define P_NO_LIMIT SIZE_MAX
#define P_MAX_LEN (SIZE_MAX - 1U)

// helpers for optional and variable number of arguments <<<
#define P_COUNT_ARGS_HLP(aa,ab,ac,ad,ae,af,ag,ah,ai,aj,ak,ba,bb,bc,bd,be,bf,bg,bh,bi,bj,bk,ca,cb,cc,cd,ce,cf,cg,ch,ci,cj,ck,da,db,dc,dd,de,df,dg,dh,di,dj,dk,ea,eb,ec,ed,ee,ef,eg,eh,ei,ej,ek,fa,fb,fc,fd,fe,ff,fg,fh,fi,fj,fk,ga,gb,gc,gd,ge,gf,gg,gh,gi,gj,gk,ha,hb,hc,hd,he,hf,hg,hh,hi,hj,hk,ia,ib,ic,id,ie,if,ig,ih,ii,ij,ik,ja,jb,jc,jd,je,jf,jg,jh,ji,jj,jk,ka,kb,kc,kd,ke,kf,kg,kh,ki,kj,kk,cnt,...) cnt
#define P_COUNT_ARGS(...) P_COUNT_ARGS_HLP(,##__VA_ARGS__,120,119,118,117,116,115,114,113,112,111,110,109,108,107,106,105,104,103,102,101,100,99,98,97,96,95,94,93,92,91,90,89,88,87,86,85,84,83,82,81,80,79,78,77,76,75,74,73,72,71,70,69,68,67,66,65,64,63,62,61,60,59,58,57,56,55,54,53,52,51,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0)

#define P_OPT_ARG_0(dflt) (dflt)
#define P_OPT_ARG_1(dflt,arg) (arg)
#define P_OPT_ARG_HLP(cnt,dflt,...) P_OPT_ARG_##cnt(dflt,##__VA_ARGS__)
#define P_OPT_ARG(cnt,dflt,...) P_OPT_ARG_HLP(cnt,dflt,##__VA_ARGS__)

#define P_OPT_2ARG_0(dflt1,dflt2) (dflt1),(dflt2)
#define P_OPT_2ARG_1(dflt1,dflt2,arg1) (arg1),(dflt2)
#define P_OPT_2ARG_2(dflt1,dflt2,arg1,arg2) (arg1),(arg2)
#define P_OPT_2ARG_HLP(cnt,dflt1,dflt2,...) P_OPT_2ARG_##cnt(dflt1,dflt2,##__VA_ARGS__)
#define P_OPT_2ARG(cnt,dflt1,dflt2,...) P_OPT_2ARG_HLP(cnt,dflt1,dflt2,##__VA_ARGS__)

#define P_CINDEX_OPT_2ARG_0(dflt1,dflt2) (dflt1),(dflt2)
#define P_CINDEX_OPT_2ARG_1(dflt1,dflt2,arg1) (arg1),(((arg1)<0)?P_MAX_LEN:0)
#define P_CINDEX_OPT_2ARG_2(dflt1,dflt2,arg1,arg2) (arg1),(arg2)
#define P_CINDEX_OPT_2ARG_HLP(cnt,dflt1,dflt2,...) P_CINDEX_OPT_2ARG_##cnt(dflt1,dflt2,##__VA_ARGS__)
#define P_CINDEX_OPT_2ARG(cnt,dflt1,dflt2,...) P_CINDEX_OPT_2ARG_HLP(cnt,dflt1,dflt2,##__VA_ARGS__)

#define P_OPT_3ARG_0(dflt1,dflt2,dflt3) (dflt1),(dflt2),(dflt3)
#define P_OPT_3ARG_1(dflt1,dflt2,dflt3,arg1) (arg1),(dflt2),(dflt3)
#define P_OPT_3ARG_2(dflt1,dflt2,dflt3,arg1,arg2) (arg1),(arg2),(dflt3)
#define P_OPT_3ARG_3(dflt1,dflt2,dflt3,arg1,arg2,arg3) (arg1),(arg2),(arg3)
#define P_OPT_3ARG_HLP(cnt,dflt1,dflt2,dflt3,...) P_OPT_3ARG_##cnt(dflt1,dflt2,dflt3,##__VA_ARGS__)
#define P_OPT_3ARG(cnt,dflt1,dflt2,dflt3,...) P_OPT_3ARG_HLP(cnt,dflt1,dflt2,dflt3,##__VA_ARGS__)

#define P_FREESTR(...)        p_impl_freestr(P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_PRINT(...)          p_impl_print(P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_IPRINT(...)         p_impl_iprint(P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_JOIN(...)           p_impl_join(P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_GLUE(g,...)         p_impl_glue(g, P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_APPEND(s,...)       p_impl_append(&(s), P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_PREPEND(s,...)      p_impl_prepend(&(s), P_COUNT_ARGS(__VA_ARGS__), ##__VA_ARGS__)
#define P_REP(s,n,...)        p_impl_rep(s, n, P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), NULL, ##__VA_ARGS__))
#define P_SUB(s,i,...)        p_impl_sub(s, i, P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), -1, ##__VA_ARGS__))
#define P_LEFT(s,w,...)       p_impl_left(s, w, P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), ' ', ##__VA_ARGS__))
#define P_CENTER(s,w,...)     p_impl_center(s, w, P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), ' ', ##__VA_ARGS__))
#define P_RIGHT(s,w,...)      p_impl_right(s, w, P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), ' ', ##__VA_ARGS__))
#define P_STRIP(s,...)        p_impl_strip(s, 'b', P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), " \t\n\r", ##__VA_ARGS__))
#define P_LSTRIP(s,...)       p_impl_strip(s, 'l', P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), " \t\n\r", ##__VA_ARGS__))
#define P_RSTRIP(s,...)       p_impl_strip(s, 'r', P_OPT_ARG(P_COUNT_ARGS(__VA_ARGS__), " \t\n\r", ##__VA_ARGS__))
#define P_CINDEX(s,c,...)     p_impl_cindex(s, c, P_CINDEX_OPT_2ARG(P_COUNT_ARGS(__VA_ARGS__), 1, 0, ##__VA_ARGS__))
#define P_CCOUNT(s,c,...)     p_impl_ccount(s, c, P_OPT_2ARG(P_COUNT_ARGS(__VA_ARGS__), 0, P_MAX_LEN, ##__VA_ARGS__))
#define P_CREPLACE(s,c,r,...) p_impl_creplace(s, c, r, P_OPT_3ARG(P_COUNT_ARGS(__VA_ARGS__), 0, 0, P_MAX_LEN, ##__VA_ARGS__))
// >>>

// public macros
// the step from p_join to P_JOIN is needed for nested calls like p_join(p_join("a","b"),"c")
#define p_freestr(...)        P_FREESTR(__VA_ARGS__)
#define p_print(...)          P_PRINT(__VA_ARGS__)
#define p_iprint(...)         P_IPRINT(__VA_ARGS__)
#define p_join(...)           P_JOIN(__VA_ARGS__)
#define p_glue(...)           P_GLUE(__VA_ARGS__)
#define p_append(...)         P_APPEND(__VA_ARGS__)
#define p_prepend(...)        P_PREPEND(__VA_ARGS__)
#define p_rep(...)            P_REP(__VA_ARGS__)
#define p_sub(...)            P_SUB(__VA_ARGS__)
#define p_left(...)           P_LEFT(__VA_ARGS__)
#define p_center(...)         P_CENTER(__VA_ARGS__)
#define p_right(...)          P_RIGHT(__VA_ARGS__)
#define p_strip(...)          P_STRIP(__VA_ARGS__)
#define p_lstrip(...)         P_LSTRIP(__VA_ARGS__)
#define p_rstrip(...)         P_RSTRIP(__VA_ARGS__)
#define p_cindex(...)         P_CINDEX(__VA_ARGS__)
#define p_ccount(...)         P_CCOUNT(__VA_ARGS__)
#define p_creplace(...)       P_CREPLACE(__VA_ARGS__)

#define p_scount(s,ss)        p_impl_scount(s, ss)
#define p_p2s(x)              p_impl_a2s((void *)(&(x)))
#define p_a2s(x)              p_impl_a2s((void *)(x))

#define p_s2i(x)              strtol(x,NULL,10)
#define p_s2u(x)              strtoul(x,NULL,10)
#define p_s2lli(x)            strtoll(x,NULL,10)
#define p_s2llu(x)            strtoull(x,NULL,10)
#define p_s2f(x)              strtof(x,NULL)
#define p_s2d(x)              strtod(x,NULL)
#define p_s2ld(x)             strtold(x,NULL)

#define p_hasChar(s,c)        (strchr((s),(c))!=NULL)
#define p_hasString(s,ss)     (strstr((s),(ss))!=NULL)

// short names, can be turned off if they conflict with other names <<<
// they only work with parentheses, so a variable can have the same name, e.g. size_t len = len(s);
#ifndef PINOCCHIO_NO_SHORT_NAMES

typedef p_string string;

#define NO_RESULT P_NO_RESULT
#define NO_LIMIT  P_NO_LIMIT
#define MAX_LEN   P_MAX_LEN

#define str(...)        p_str(__VA_ARGS__)
#define strfmt(...)     p_strfmt(__VA_ARGS__)
#define lower(...)      p_lower(__VA_ARGS__)
#define upper(...)      p_upper(__VA_ARGS__)
#define rev(...)        p_rev(__VA_ARGS__)
#define len(...)        p_len(__VA_ARGS__)
#define x2s(...)        p_x2s(__VA_ARGS__)
#define i2s(...)        p_i2s(__VA_ARGS__)
#define u2s(...)        p_u2s(__VA_ARGS__)
#define f2s(...)        p_f2s(__VA_ARGS__)
#define c2s(...)        p_c2s(__VA_ARGS__)
#define b2s(...)        p_b2s(__VA_ARGS__)
#define freestr(...)    p_freestr(__VA_ARGS__)
#define print(...)      p_print(__VA_ARGS__)
#define iprint(...)     p_iprint(__VA_ARGS__)
#define join(...)       p_join(__VA_ARGS__)
#define glue(...)       p_glue(__VA_ARGS__)
#define append(...)     p_append(__VA_ARGS__)
#define prepend(...)    p_prepend(__VA_ARGS__)
#define rep(...)        p_rep(__VA_ARGS__)
#define sub(...)        p_sub(__VA_ARGS__)
#define left(...)       p_left(__VA_ARGS__)
#define center(...)     p_center(__VA_ARGS__)
#define right(...)      p_right(__VA_ARGS__)
#define strip(...)      p_strip(__VA_ARGS__)
#define lstrip(...)     p_lstrip(__VA_ARGS__)
#define rstrip(...)     p_rstrip(__VA_ARGS__)
#define cindex(...)     p_cindex(__VA_ARGS__)
#define ccount(...)     p_ccount(__VA_ARGS__)
#define creplace(...)   p_creplace(__VA_ARGS__)
#define scount(...)     p_scount(__VA_ARGS__)
#define p2s(...)        p_p2s(__VA_ARGS__)
#define a2s(...)        p_a2s(__VA_ARGS__)
#define s2i(...)        p_s2i(__VA_ARGS__)
#define s2u(...)        p_s2u(__VA_ARGS__)
#define s2lli(...)      p_s2lli(__VA_ARGS__)
#define s2llu(...)      p_s2llu(__VA_ARGS__)
#define s2f(...)        p_s2f(__VA_ARGS__)
#define s2d(...)        p_s2d(__VA_ARGS__)
#define s2ld(...)       p_s2ld(__VA_ARGS__)
#define hasChar(...)    p_hasChar(__VA_ARGS__)
#define hasString(...)  p_hasString(__VA_ARGS__)

#endif // PINOCCHIO_NO_SHORT_NAMES
// >>>

// terminal escape sequences <<<
/*
https://en.wikipedia.org/wiki/ANSI_escape_code
http://ascii-table.com/ansi-escape-sequences-vt-100.php

\e[<CODES;SEP>m
\e[<num>;<num>;<num>m
\e[38;5;⟨n⟩m Select foreground color
\e[48;5;⟨n⟩m Select background color
       0-7: standard colors (as in ESC [ 30–37 m)
      8-15: high intensity colors (as in ESC [ 90–97 m)
    16-231: 6 × 6 × 6 cube (216 colors): 16 + 36 × r + 6 × g + b (0 ≤ r, g, b ≤ 5)
   232-255: grayscale from black to white in 24 steps
\e[38;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB foreground color
\e[48;2;⟨r⟩;⟨g⟩;⟨b⟩m Select RGB background color
*/

// text attributes <<<
#define TXT_OFF         "\e[0m"

#define TXT_BOLD        "\e[1m"
#define TXT_NOBOLD      "\e[21m"

#define TXT_DIM         "\e[2m"
#define TXT_NODIM       "\e[22m"

#define TXT_ITALIC      "\e[3m"
#define TXT_NOITALIC    "\e[23m"

#define TXT_UNDERLINE   "\e[4m"
#define TXT_NOUNDERLINE "\e[24m"

#define TXT_BLINK       "\e[5m"
#define TXT_NOBLINK     "\e[25m"

#define TXT_REVERSE     "\e[7m"
#define TXT_NOREVERSE   "\e[27m"

#define TXT_INVISIBLE   "\e[8m"
#define TXT_NOINVISIBLE "\e[28m"
// >>>
// text colors <<<
#define FG_BLACK      "\e[30m"
#define FG_RED        "\e[31m"
#define FG_GREEN      "\e[32m"
#define FG_YELLOW     "\e[33m"
#define FG_BLUE       "\e[34m"
#define FG_MAGENTA    "\e[35m"
#define FG_CYAN       "\e[36m"
#define FG_WHITE      "\e[37m"

#define FG_BRTBLACK   "\e[90m"
#define FG_BRTRED     "\e[91m"
#define FG_BRTGREEN   "\e[92m"
#define FG_BRTYELLOW  "\e[93m"
#define FG_BRTBLUE    "\e[94m"
#define FG_BRTMAGENTA "\e[95m"
#define FG_BRTCYAN    "\e[96m"
#define FG_BRTWHITE   "\e[97m"

#define FG_GREY1      "\e[38;5;232m"
#define FG_GREY2      "\e[38;5;233m"
#define FG_GREY3      "\e[38;5;234m"
#define FG_GREY4      "\e[38;5;235m"
#define FG_GREY5      "\e[38;5;236m"
#define FG_GREY6      "\e[38;5;237m"
#define FG_GREY7      "\e[38;5;238m"
#define FG_GREY8      "\e[38;5;239m"
#define FG_GREY9      "\e[38;5;240m"
#define FG_GREY10     "\e[38;5;241m"
#define FG_GREY11     "\e[38;5;242m"
#define FG_GREY12     "\e[38;5;243m"
#define FG_GREY13     "\e[38;5;244m"
#define FG_GREY14     "\e[38;5;245m"
#define FG_GREY15     "\e[38;5;246m"
#define FG_GREY16     "\e[38;5;247m"
#define FG_GREY17     "\e[38;5;248m"
#define FG_GREY18     "\e[38;5;249m"
#define FG_GREY19     "\e[38;5;250m"
#define FG_GREY20     "\e[38;5;251m"
#define FG_GREY21     "\e[38;5;252m"
#define FG_GREY22     "\e[38;5;253m"
#define FG_GREY23     "\e[38;5;254m"
#define FG_GREY24     "\e[38;5;255m"

#define FG_CLR(v)     "\e[38;5;"#v"m"
#define FG_RGB(r,g,b) "\e[38;2;"#r";"#g";"#b"m"
// >>>
// background colors <<<
#define BG_BLACK      "\e[40m"
#define BG_RED        "\e[41m"
#define BG_GREEN      "\e[42m"
#define BG_YELLOW     "\e[43m"
#define BG_BLUE       "\e[44m"
#define BG_MAGENTA    "\e[45m"
#define BG_CYAN       "\e[46m"
#define BG_WHITE      "\e[47m"

#define BG_BRTBLACK   "\e[100m"
#define BG_BRTRED     "\e[101m"
#define BG_BRTGREEN   "\e[102m"
#define BG_BRTYELLOW  "\e[103m"
#define BG_BRTBLUE    "\e[104m"
#define BG_BRTMAGENTA "\e[105m"
#define BG_BRTCYAN    "\e[106m"
#define BG_BRTWHITE   "\e[107m"

#define BG_GREY1      "\e[48;5;232m"
#define BG_GREY2      "\e[48;5;233m"
#define BG_GREY3      "\e[48;5;234m"
#define BG_GREY4      "\e[48;5;235m"
#define BG_GREY5      "\e[48;5;236m"
#define BG_GREY6      "\e[48;5;237m"
#define BG_GREY7      "\e[48;5;238m"
#define BG_GREY8      "\e[48;5;239m"
#define BG_GREY9      "\e[48;5;240m"
#define BG_GREY10     "\e[48;5;241m"
#define BG_GREY11     "\e[48;5;242m"
#define BG_GREY12     "\e[48;5;243m"
#define BG_GREY13     "\e[48;5;244m"
#define BG_GREY14     "\e[48;5;245m"
#define BG_GREY15     "\e[48;5;246m"
#define BG_GREY16     "\e[48;5;247m"
#define BG_GREY17     "\e[48;5;248m"
#define BG_GREY18     "\e[48;5;249m"
#define BG_GREY19     "\e[48;5;250m"
#define BG_GREY20     "\e[48;5;251m"
#define BG_GREY21     "\e[48;5;252m"
#define BG_GREY22     "\e[48;5;253m"
#define BG_GREY23     "\e[48;5;254m"
#define BG_GREY24     "\e[48;5;255m"

#define BG_CLR(v)     "\e[48;5;"#v"m"
#define BG_RGB(r,g,b) "\e[48;2;"#r";"#g";"#b"m"
// >>>
/*
// cursor movements <<<
#define CUS "\e[s"
#define CUL "\e[u"

#define CUU(n)   "\e["#n"A"
#define CUD(n)   "\e["#n"B"
#define CUF(n)   "\e["#n"C"
#define CUB(n)   "\e["#n"D"
#define CNL(n)   "\e["#n"E"
#define CPL(n)   "\e["#n"F"
#define CHA(n)   "\e["#n"G"
#define CUP(l,c) "\e["#l";"#c"H"
#define HVP(l,c) "\e["#l";"#c"f"
// >>>
// clearing deleting <<<
#define RESET        "\ec"
#define CLEAR        "\e[H"
#define CLEAR_DOWN   "\e[0J"
#define CLEAR_UP     "\e[1J"
#define CLEAR_RIGHT  "\e[0K"
#define CLEAR_LEFT   "\e[1K"
#define CLEAR_SCREEN "\e[2J"
#define CLEAR_LINE   "\e[2K"
// >>>
// scrolling <<<
#define SU(n) "\e["#n"S"
#define SD(n) "\e["#n"T"
// >>>
*/
// >>>

#endif // PINOCCHIO_H

// vim: fmr=<<<,>>> fdm=marker
