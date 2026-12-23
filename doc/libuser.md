# Content
* [Getting Started](#getting-started)
* [Name Conflicts](#name-conflicts)
* [Memory Rules](#memory-rules)
* [Overview](#overview)
* [Reference](#reference)
	* [Defines](#defines)
	* [Typedefs](#typedefs)
	* [String Functions](#string-functions)
	* [Conversion Functions](#conversion-functions)
	* [Print Functions](#print-functions)

# Getting Started
Pinocchio currently builds on macOS only, because the header includes `malloc/malloc.h`.

Install the static library and the header with ...

    make install PREFIX=/path/to/folder

This creates `lib/libpinocchio.a` and `include/pinocchio.h` in the given folder. If you don't pass `PREFIX`, then the
environment variable `PREFIX` is used, and if that is not set either, `/usr/local`. `make uninstall` removes the
installed files again and uses `PREFIX` in the same way.

The manpage is optional and needs pandoc ...

    make install_man PREFIX=/path/to/folder

This creates `man/man3/pinocchio.3` in the given folder. Use `MANDIR` for a different manpage folder, for example
`MANDIR=/usr/local/share/man`. In that case pass the same `MANDIR` to `make uninstall`. If the folder is in your
`MANPATH`, then open the manpage with `man pinocchio`.

Then include the header ...

    #include <pinocchio.h>

and build your program with ...

    gcc main.c -I"$PREFIX/include" -L"$PREFIX/lib" -lpinocchio -o main

Or simply add `pinocchio.c` and `pinocchio.h` to your project.

The version is in `pinocchio.h`: `PINOCCHIO_VERSION` is a text like `"0.1.0"`, and `PINOCCHIO_VERSION_MAJOR`,
`PINOCCHIO_VERSION_MINOR` and `PINOCCHIO_VERSION_PATCH` are numbers. Before 1.0.0 every new minor version can break your
program, see `CHANGELOG.md`.

# Name Conflicts
Every function has a second name with the prefix `p_`, for example `p_join` for `join`. Normally you don't need it. But
if the short names conflict with your own code or with another library, then turn them off before you include the header ...

    #define PINOCCHIO_NO_SHORT_NAMES
    #include <pinocchio.h>

Then only the names with prefix exist: `p_join`, `p_len`, `p_string`, ... and `P_NO_RESULT` for `NO_RESULT`. This is
decided for each source file separately, so other files can still use the short names.

The short names only work with parentheses. That's why a variable can have the same name as a function ...

    size_t len = len("foobar");

# Memory Rules
The column *Memory* in the overview tells you what a function does with memory.

* malloc - creates a new string. Store the returned address and `free()` it later.
* realloc - changes the size of the given string, which has to be allocated already. The given variable is updated.
* no entry (-) - doesn't allocate anything. `lower`, `upper`, `rev`, `strip`, `lstrip`, `rstrip` and `creplace` change the given
  string directly, so never call them with a string literal.

Functions that return a string return `NULL` if the given string is `NULL`. `join` and `glue` skip strings that are
`NULL`.

# Overview
Most functions are actually macros that wrap a function, which allowed me to get optional
parameters. Optional parameters are written in square brackets in the reference.

| Name                                                           | Type                      | Memory  | Description                                              |
|----------------------------------------------------------------|---------------------------|---------|----------------------------------------------------------|
| [str](#str)                                                    | function                  | malloc  | create string from string literal or string "objects"    |
| [strfmt](#strfmt)                                              | function                  | malloc  | create string from format string                         |
| [freestr](#freestr)                                            | function wrapping macro   | -       | free allocated memory                                    |
| [len](#len)                                                    | function                  | -       | get string length                                        |
| [append](#append)                                              | function wrapping macro   | realloc | append to string                                         |
| [prepend](#prepend)                                            | function wrapping macro   | realloc | prepend to string                                        |
| [join](#join)                                                  | function wrapping macro   | malloc  | join strings                                             |
| [glue](#glue)                                                  | function wrapping macro   | malloc  | join strings with a glue string                          |
| [rep](#rep)                                                    | function wrapping macro   | malloc  | repeat string with an optional separator string          |
| [left](#left)                                                  | function wrapping macro   | malloc  | align string left to width with optional fill character  |
| [center](#center)                                              | function wrapping macro   | malloc  | center string to width with optional fill character      |
| [right](#right)                                                | function wrapping macro   | malloc  | align string right to width with optional fill character |
| [sub](#sub)                                                    | function wrapping macro   | malloc  | get substring                                            |
| [lower](#lower)                                                | function                  | -       | convert all characters to lower case                     |
| [upper](#upper)                                                | function                  | -       | convert all characters to upper case                     |
| [rev](#rev)                                                    | function                  | -       | reverse string                                           |
| [strip](#strip)                                                | function wrapping macro   | -       | strip string left and right                              |
| [lstrip](#lstrip)                                              | function wrapping macro   | -       | strip string left                                        |
| [rstrip](#rstrip)                                              | function wrapping macro   | -       | strip string right                                       |
| [cindex](#cindex)                                              | function wrapping macro   | -       | get index of character position in string                |
| [ccount](#ccount)                                              | function wrapping macro   | -       | count number of given character in string                |
| [creplace](#creplace)                                          | function wrapping macro   | -       | replace character in string with a given character       |
| [i2s](#value-to-string)                                        | function                  | malloc  | convert signed integer to string                         |
| [u2s](#value-to-string)                                        | function                  | malloc  | convert unsigned integer to string                       |
| [f2s](#value-to-string)                                        | function                  | malloc  | convert float to string                                  |
| [c2s](#value-to-string)                                        | function                  | malloc  | convert character to string                              |
| [b2s](#value-to-string)                                        | function                  | malloc  | convert boolean to string                                |
| [x2s](#value-to-string)                                        | function                  | malloc  | convert hex value to string                              |
| [p2s](#value-to-string)                                        | function wrapping macro   | malloc  | convert address of a variable to string                  |
| [a2s](#value-to-string)                                        | function wrapping macro   | malloc  | convert address stored in a pointer to string            |
| [s2i](#string-to-value)                                        | function wrapping macro   | -       | convert string to integer                                |
| [s2u](#string-to-value)                                        | function wrapping macro   | -       | convert string to unsigned integer                       |
| [s2lli](#string-to-value)                                      | function wrapping macro   | -       | convert string to long long integer                      |
| [s2llu](#string-to-value)                                      | function wrapping macro   | -       | convert string to long long unsigned integer             |
| [s2f](#string-to-value)                                        | function wrapping macro   | -       | convert string to float                                  |
| [s2d](#string-to-value)                                        | function wrapping macro   | -       | convert string to double                                 |
| [s2ld](#string-to-value)                                       | function wrapping macro   | -       | convert string to long double                            |
| [print](#print)                                                | function wrapping macro   | -       | print strings                                            |
| [iprint](#iprint)                                              | function wrapping macro   | -       | print integers                                           |
| [scount](#scount)                                              | function wrapping macro   | -       | count number of given substring in string                |
| [hasChar](#haschar)                                            | comparison wrapping macro | -       | checks if string contains a given character              |
| [hasString](#hasstring)                                        | comparison wrapping macro | -       | checks if string contains a given string                 |
| [FG_CLR](#function-like-macros-for-font-and-background-colors) | string literal macro      | -       | font color from 256 color palette                        |
| [BG_CLR](#function-like-macros-for-font-and-background-colors) | string literal macro      | -       | background color from 256 color palette                  |
| [FG_RGB](#function-like-macros-for-font-and-background-colors) | string literal macro      | -       | font color from RGB values                               |
| [BG_RGB](#function-like-macros-for-font-and-background-colors) | string literal macro      | -       | background color from RGB values                         |

# Reference

## Defines

### Escape Sequences

#### Text Attributes

    #define TXT_OFF          "\e[0m"
    #define TXT_BOLD         "\e[1m"
    #define TXT_NOBOLD       "\e[21m"
    #define TXT_DIM          "\e[2m"
    #define TXT_NODIM        "\e[22m"
    #define TXT_ITALIC       "\e[3m"
    #define TXT_NOITALIC     "\e[23m"
    #define TXT_UNDERLINE    "\e[4m"
    #define TXT_NOUNDERLINE  "\e[24m"
    #define TXT_BLINK        "\e[5m"
    #define TXT_NOBLINK      "\e[25m"
    #define TXT_REVERSE      "\e[7m"
    #define TXT_NOREVERSE    "\e[27m"
    #define TXT_INVISIBLE    "\e[8m"
    #define TXT_NOINVISIBLE  "\e[28m"

#### Predefined Font Colors

    #define FG_BLACK         "\e[30m"
    #define FG_RED           "\e[31m"
    #define FG_GREEN         "\e[32m"
    #define FG_YELLOW        "\e[33m"
    #define FG_BLUE          "\e[34m"
    #define FG_MAGENTA       "\e[35m"
    #define FG_CYAN          "\e[36m"
    #define FG_WHITE         "\e[37m"
    #define FG_BRTBLACK      "\e[90m"
    #define FG_BRTRED        "\e[91m"
    #define FG_BRTGREEN      "\e[92m"
    #define FG_BRTYELLOW     "\e[93m"
    #define FG_BRTBLUE       "\e[94m"
    #define FG_BRTMAGENTA    "\e[95m"
    #define FG_BRTCYAN       "\e[96m"
    #define FG_BRTWHITE      "\e[97m"
    #define FG_GREY1         "\e[38;5;232m"
    #define FG_GREY2         "\e[38;5;233m"
    #define FG_GREY3         "\e[38;5;234m"
    #define FG_GREY4         "\e[38;5;235m"
    #define FG_GREY5         "\e[38;5;236m"
    #define FG_GREY6         "\e[38;5;237m"
    #define FG_GREY7         "\e[38;5;238m"
    #define FG_GREY8         "\e[38;5;239m"
    #define FG_GREY9         "\e[38;5;240m"
    #define FG_GREY10        "\e[38;5;241m"
    #define FG_GREY11        "\e[38;5;242m"
    #define FG_GREY12        "\e[38;5;243m"
    #define FG_GREY13        "\e[38;5;244m"
    #define FG_GREY14        "\e[38;5;245m"
    #define FG_GREY15        "\e[38;5;246m"
    #define FG_GREY16        "\e[38;5;247m"
    #define FG_GREY17        "\e[38;5;248m"
    #define FG_GREY18        "\e[38;5;249m"
    #define FG_GREY19        "\e[38;5;250m"
    #define FG_GREY20        "\e[38;5;251m"
    #define FG_GREY21        "\e[38;5;252m"
    #define FG_GREY22        "\e[38;5;253m"
    #define FG_GREY23        "\e[38;5;254m"
    #define FG_GREY24        "\e[38;5;255m"

#### Predefined Background Colors

    #define BG_BLACK         "\e[40m"
    #define BG_RED           "\e[41m"
    #define BG_GREEN         "\e[42m"
    #define BG_YELLOW        "\e[43m"
    #define BG_BLUE          "\e[44m"
    #define BG_MAGENTA       "\e[45m"
    #define BG_CYAN          "\e[46m"
    #define BG_WHITE         "\e[47m"
    #define BG_BRTBLACK      "\e[100m"
    #define BG_BRTRED        "\e[101m"
    #define BG_BRTGREEN      "\e[102m"
    #define BG_BRTYELLOW     "\e[103m"
    #define BG_BRTBLUE       "\e[104m"
    #define BG_BRTMAGENTA    "\e[105m"
    #define BG_BRTCYAN       "\e[106m"
    #define BG_BRTWHITE      "\e[107m"
    #define BG_GREY1         "\e[48;5;232m"
    #define BG_GREY2         "\e[48;5;233m"
    #define BG_GREY3         "\e[48;5;234m"
    #define BG_GREY4         "\e[48;5;235m"
    #define BG_GREY5         "\e[48;5;236m"
    #define BG_GREY6         "\e[48;5;237m"
    #define BG_GREY7         "\e[48;5;238m"
    #define BG_GREY8         "\e[48;5;239m"
    #define BG_GREY9         "\e[48;5;240m"
    #define BG_GREY10        "\e[48;5;241m"
    #define BG_GREY11        "\e[48;5;242m"
    #define BG_GREY12        "\e[48;5;243m"
    #define BG_GREY13        "\e[48;5;244m"
    #define BG_GREY14        "\e[48;5;245m"
    #define BG_GREY15        "\e[48;5;246m"
    #define BG_GREY16        "\e[48;5;247m"
    #define BG_GREY17        "\e[48;5;248m"
    #define BG_GREY18        "\e[48;5;249m"
    #define BG_GREY19        "\e[48;5;250m"
    #define BG_GREY20        "\e[48;5;251m"
    #define BG_GREY21        "\e[48;5;252m"
    #define BG_GREY22        "\e[48;5;253m"
    #define BG_GREY23        "\e[48;5;254m"
    #define BG_GREY24        "\e[48;5;255m"

#### Function-like Macros For Font and Background Colors

    #define FG_CLR(v)        "\e[38;5;"#v"m"
    #define BG_CLR(v)        "\e[48;5;"#v"m"
    #define FG_RGB(r,g,b)    "\e[38;2;"#r";"#g";"#b"m"
    #define BG_RGB(r,g,b)    "\e[48;2;"#r";"#g";"#b"m"

##### Description

`FG_CLR()` and `BG_CLR()` have to be called with a value between 0 and 255.
The meanings for these values are defined as follows, ...

- 0-7: standard colors (as in 30–37m)
- 8-15: high intensity colors (as in 90–97m)
- 16-231: 6 × 6 × 6 cube (216 colors): 16 + 36 × r + 6 × g + b (r, g, b from 0 to 5)
- 232-255: grayscale from black to white in 24 steps

`FG_RGB()` and `BG_RGB()` have to be called with 3 values, all between 0 and 255, representing the Red, Green and Blue values of each color.
To learn more about escape sequences ...

- [ANSI_escape_code](https://en.wikipedia.org/wiki/ANSI_escape_code)
- [ansi-escape-sequences-vt-100](http://ascii-table.com/ansi-escape-sequences-vt-100.php)

##### Examples

    printf(FG_CLR(13)"foobar"TXT_OFF"\n");
    printf("%sfoobar%s\n", BG_RGB(80,120,200), TXT_OFF);
    printf("%sfoobar%s\n", FG_RED TXT_UNDERLINE BG_BRTWHITE, TXT_OFF);
    string A = str("foobar");
    printf("%s%s%s\n", BG_CLR(58) TXT_BOLD, A, TXT_OFF);
    free(A);


## Typedefs

### string
`typedef char* string;`

##### Description
Short typedef to hide `char *` and represent a string "object".

## String Functions

----------------------------------------------------------------------------------------------------
### str
`string str(const string s)`

##### Description
create string from string literal or string "objects".

##### Parameters
* s - the string from which to create a string "object"

##### Return
* string - address of allocated memory

##### Example 1 - create string from string literal

    string A = str("foobar");
    print(A);
    free(A);

##### Example 2 - create string from string

    string A = str("foobar");
    string B = str(A);
    print(A, B);
    freestr(A, B);
----------------------------------------------------------------------------------------------------
### strfmt
`string strfmt(const string s, ...)`

##### Description
create string from format string. The result is limited to 1023 characters, anything longer is cut off.

##### Parameters
* s - the format string from which to create a string "object"
* ... - format string values, same as for `printf` & Co.

##### Return
* string - address of allocated memory

##### Example

      int a = 42;
      string A = strfmt("foo %d bar", a);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### freestr
`void freestr(string s1[,s2,..,sN])`

##### Description
free all strings passed as args. `NULL` is ignored.

##### Parameters
* string s1..sN - 1 or more strings to free

##### Example

      string A = str("foo");
      string B = str("bar");
      freestr(A,B);
----------------------------------------------------------------------------------------------------
### len
`size_t len(string s)`

##### Description
get string length.

##### Parameters
* string s - the string of which to get the length

##### Return
* size_t - length of s

##### Example

      string A = str("foobar");
      iprint((int)len(A));
      free(A);
----------------------------------------------------------------------------------------------------
### append
`string append(string s, string a1[,a2,...,aN])`

##### Description
append strings to string. This wrapper macro uses *call by reference* and `realloc`, so `s` has to be a
variable holding an allocated string, not a string literal.

##### Parameters
* string s - the string to which to append
* string a1..aN - 1 or more strings to append

##### Return
* string - potential new address of s

##### Example

      string A = str("foobar");
      append(A, "2000", " is da thing");
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### prepend
`string prepend(string s, string p1[,p2,...,pN])`

##### Description
prepend strings to string. This wrapper macro uses *call by reference* and `realloc`, so `s` has to be a
variable holding an allocated string, not a string literal.

##### Parameters
* string s - the string to which to prepend
* string p1..pN - 1 or more strings to prepend

##### Return
* string - potential new address of s

##### Example

      string A = str("foobar");
      prepend(A, "this", " is ");
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### join
`string join(string s1[,s2,..,sN])`

##### Description
join strings.

##### Parameters
* string s1..sN - 1 or more strings to join

##### Return
* string - address of created string

##### Example

      string A = join("this ", "is ", "foobar");
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### glue
`string glue(string g, string s1[,s2,..sN])`

##### Description
join strings with a glue string. The glue is only put between the strings, not at the end.

##### Parameters
* string g - the glue string
* string s1..sN - 1 or more strings to glue

##### Return
* string - address of created string

##### Example

      string A = glue(" ", "this", "is", "foobar");
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### rep
`string rep(string s, unsigned int n [,string g])`

##### Description
repeat string n times with optional glue string. `n` = 0 creates an empty string.

##### Parameters
* string s - the string to repeat
* unsigned int n - number of repetitions
* string g - optional glue string

##### Return
* string - address of created string

##### Example

      string A = rep("foo", 3, "_");
      string B = rep("foo", 3);
      print(A, B);
      freestr(A,B);
----------------------------------------------------------------------------------------------------
### lower
`string lower(string s)`

##### Description
convert all characters to lower case.

##### Parameters
* string s - the string to convert to lower case characters

##### Return
* string - address of s

##### Example

      string A = str("FOOBAR");
      lower(A);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### upper
`string upper(string s)`

##### Description
convert all characters to upper case.

##### Parameters
* string s - the string to convert to upper case characters

##### Return
* string - address of s

##### Example

      string A = str("foobar");
      upper(A);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### rev
`string rev(string s)`

##### Description
reverse string.

##### Parameters
* string s - the string to reverse

##### Return
* string - address of s

##### Example

      string A = str("foobar");
      rev(A);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### left
`string left(string s, unsigned int w [, char f])`

##### Description
create left aligned string according to width, with an optional fill character.
if the width is smaller than the string length, then the string gets shortened, keeping the first characters.

##### Parameters
* string s - the string to align
* unsigned int w - width
* char f - optional fill character, default is space

##### Return
* string - address of created string

##### Example 1 - using a fill character

      string A = left("left aligned", 20, '_');
      print(A);
      free(A);

##### Example 2 - width smaller than string length

      string A = left("left aligned", 10);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### center
`string center(string s, unsigned int w [, char f])`

##### Description
create centered string according to width, with an optional fill character.
if the width is smaller than the string length, then the string gets shortened, keeping the first characters.

##### Parameters
* string s - the string to align
* unsigned int w - width
* char f - optional fill character, default is space

##### Return
* string - address of created string

##### Example 1 - using a fill character

      string A = center("centered text", 20, '_');
      print(A);
      free(A);

##### Example 2 - width smaller than string length

      string A = center("centered text", 10);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### right
`string right(string s, unsigned int w [, char f])`

##### Description
create right aligned string according to width, with an optional fill character.
if the width is smaller than the string length, then the string gets shortened, keeping the last characters.

##### Parameters
* string s - the string to align
* unsigned int w - width
* char f - optional fill character, default is space

##### Return
* string - address of created string

##### Example 1 - simple right aligned

      string A = right("right aligned", 20);
      print(A);
      free(A);

##### Example 2 - using a fill character

      string A = right("right aligned", 20, '_');
      print(A);
      free(A);

##### Example 3 - width smaller than string length

      string A = right("right aligned", 10);
      print(A);
      free(A);
----------------------------------------------------------------------------------------------------
### sub
`string sub(string s, int i [, int j])`

##### Description
get substring from string starting from index `i` til end of string, or til index `j`.
negative values start counting from end of string. first index from the left is 1, and -1 from the right.
an index outside of the string is limited to the string. if the range is empty, then an empty string is created.

##### Parameters
* string s - the string from which to get the substring
* int i - start index
* int j - optional end index, default -1

##### Return
* string - address of created string

##### Examples

      string A = sub("foobar2000",1);
      print(A);
      string B = sub("foobar2000",4,6);
      print(B);
      string C = sub("foobar2000",-4);
      print(C);
      string D = sub("foobar2000",2,-6);
      print(D);
      string E = sub("foobar2000",-4,-3);
      print(E);
      freestr(A,B,C,D,E);
----------------------------------------------------------------------------------------------------
### strip
`string strip(string s [, string charlist])`

##### Description
remove set of characters from start and end of the given string.

##### Parameters
* string s - the string to strip from start and end
* string charlist - optional string containing the characters to remove, default is " \t\n\r".

##### Return
* string - address of string

##### Examples

      string A = str("   foobar   \n");
      strip(A);
      print(A);
      string B = str("___foobar___");
      print(strip(B, "_"));
      freestr(A,B);
----------------------------------------------------------------------------------------------------
### lstrip
`string lstrip(string s [, string charlist])`

##### Description
remove set of characters from start of the given string.

##### Parameters
* string s - the string to strip from start
* string charlist - optional string containing the characters to remove, default is " \t\n\r".

##### Return
* string - address of string

##### Examples

      string A = str("   foobar   \n");
      lstrip(A);
      print(A);
      string B = str("___foobar___");
      print(lstrip(B, "_"));
      freestr(A,B);
----------------------------------------------------------------------------------------------------
### rstrip
`string rstrip(string s [, string charlist])`

##### Description
remove set of characters from end of the given string.

##### Parameters
* string s - the string to strip from end
* string charlist - optional string containing the characters to remove, default is " \t\n\r".

##### Return
* string - address of string

##### Examples

      string A = str("   foobar   \n");
      rstrip(A);
      print(A);
      string B = str("___foobar___");
      print(rstrip(B, "_"));
      freestr(A,B);
----------------------------------------------------------------------------------------------------
### cindex
`size_t cindex(string s, char c [, int n, size_t start])`

##### Description
get the index of a character in a given string. the index is 0 based.

##### Parameters
* string s - the string to search in
* char c - the character to search for
* int n - optional nth occurrence to search for, default is 1. negative values search backwards. 0 finds nothing.
* size_t start - optional index from where to start the search, default is 0 for positive `n` values and end of string for negative `n` values.

##### Return
* size_t - 0 based index of the character, or `NO_RESULT` when the character was not found

##### Example

      string A = str("knock knock");
      printf("%zu\n", cindex(A, 'o'));       // 2
      printf("%zu\n", cindex(A, 'o', 2));    // 8
      printf("%zu\n", cindex(A, 'k', 2, 3)); // 6
      printf("%zu\n", cindex(A, 'o', -1));   // 8
      if(cindex(A, 'z') == NO_RESULT)
      {
         print("not found");
      }
      free(A);
----------------------------------------------------------------------------------------------------
### ccount
`size_t ccount(string s, char c [, size_t start, size_t end])`

##### Description
count the number of occurrences of a given character in the string.

##### Parameters
* string s - the string to search in
* char c - the character to search for
* size_t start - optional 0 based index from where to start the search, default is 0
* size_t end - optional 0 based index of the last character to check, default is end of string

##### Return
* size_t - number of occurrences

##### Example

      string A = str("knock knock");
      printf("%zu\n", ccount(A, 'o'));       // 2
      printf("%zu\n", ccount(A, 'o', 3));    // 1
      printf("%zu\n", ccount(A, 'k', 2, 8)); // 2
      free(A);
----------------------------------------------------------------------------------------------------
### creplace
`string creplace(string s, char c, char r [, size_t n, size_t start, size_t end])`

##### Description
replace a character with another character. works directly on the given string.

##### Parameters
* string s - the string to search in
* char c - the character to replace
* char r - the replacement character
* size_t n - optional maximum number of replacements, default is 0 which means replace all
* size_t start - optional 0 based index from where to start the replacing, default is 0
* size_t end - optional 0 based index of the last character to replace, default is end of string

##### Return
* string - address of s

##### Example

      string A = str("knock knock");
      print(creplace(A, 'k', 'g'));          // gnocg gnocg
      print(creplace(A, 'g', 'k', 2));       // knock gnocg
      print(creplace(A, 'k', 'g', 1, 4, 9)); // knocg gnocg
      free(A);
----------------------------------------------------------------------------------------------------
### scount
`size_t scount(string s, string ss)`

##### Description
count the number of occurrences of a substring in the string. overlapping matches are not counted.

##### Parameters
* string s - the string to search in
* string ss - the substring to search for

##### Return
* size_t - number of occurrences, 0 if one of the strings is empty or `NULL`

##### Example

      string A = str("knock knock");
      printf("%zu\n", scount(A, "ock"));       // 2
      printf("%zu\n", scount("aaaa", "aa"));   // 2
      free(A);
----------------------------------------------------------------------------------------------------
### hasChar
`bool hasChar(string s, char c)`

##### Description
check if string contains a given character.

##### Parameters
* string s - the string to search in, must not be `NULL`
* char c - the character to search for

##### Return
* true if found, else false

##### Example

      if(hasChar("foobar", 'b'))
      {
         print("found");
      }
----------------------------------------------------------------------------------------------------
### hasString
`bool hasString(string s, string ss)`

##### Description
check if string contains a given string.

##### Parameters
* string s - the string to search in, must not be `NULL`
* string ss - the string to search for, must not be `NULL`

##### Return
* true if found, else false

##### Example

      if(hasString("foobar", "oba"))
      {
         print("found");
      }

## Conversion Functions

----------------------------------------------------------------------------------------------------
### Value To String

| Function                             | Example         | Result                               |
|--------------------------------------|-----------------|--------------------------------------|
| `string i2s(signed long long int x)`   | `i2s(-123)`     | `"-123"`                             |
| `string u2s(unsigned long long int x)` | `u2s(123)`      | `"123"`                              |
| `string f2s(long double x)`            | `f2s(123.456)`  | `"123.456000"`                       |
| `string c2s(char x)`                   | `c2s('x')`      | `"x"`                                |
| `string b2s(bool x)`                   | `b2s(true)`     | `"true"`                             |
| `string x2s(long long int x)`          | `x2s(255)`      | `"0xFF"`                             |
| `string p2s(x)`                        | `p2s(Var)`      | address of the variable `Var`        |
| `string a2s(x)`                        | `a2s(Ptr)`      | address stored in the pointer `Ptr`  |

##### Description
convert a value to a string. `f2s` always prints 6 decimal places.

##### Return
* string - address of created string

##### Example

      int x = 42;
      string A = i2s(x);
      string B = p2s(x);  // address of x
      string C = a2s(&x); // same address
      print(A, B, C);
      freestr(A, B, C);
----------------------------------------------------------------------------------------------------
### String To Value

| Macro      | Return type              | Wraps     |
|------------|--------------------------|-----------|
| `s2i(x)`   | `long`                   | `strtol`  |
| `s2u(x)`   | `unsigned long`          | `strtoul` |
| `s2lli(x)` | `long long`              | `strtoll` |
| `s2llu(x)` | `unsigned long long`     | `strtoull`|
| `s2f(x)`   | `float`                  | `strtof`  |
| `s2d(x)`   | `double`                 | `strtod`  |
| `s2ld(x)`  | `long double`            | `strtold` |

##### Description
convert a string to a value. integers are read as decimal numbers. like the wrapped functions they return 0 if
the string doesn't start with a number.

##### Example

      long   a = s2i("-123");
      double b = s2d("123.456");
      printf("%ld %f\n", a, b);

## Print Functions

----------------------------------------------------------------------------------------------------
### print
`void print(string s1[,s2,..,sN])`

##### Description
print strings separated by tabs and followed by a newline. `NULL` is printed as `NULL`.

##### Parameters
* string s1..sN - 1 or more strings to print

##### Example

      print("foo", "bar");
----------------------------------------------------------------------------------------------------
### iprint
`void iprint(int i1[,i2,..,iN])`

##### Description
print integers separated by tabs and followed by a newline. the values have to be of type `int`, so cast other types.

##### Parameters
* int i1..iN - 1 or more integers to print

##### Example

      iprint(1, -2, 3);
      iprint((int)len("foobar"));
