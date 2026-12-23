# ToDo

## Open Questions
* 216 color names on/off??
* new names for cursor and erase escape sequences
* configurable 1 based indexing for the functions? or general 0 or 1 based?
* malloc_size in append/prepend printf("%zu\n", malloc_size(A));
* should append use strcat instead of strcpy?
* iterator macro - is it possible?
* should I get rid of join as it is the same as glue("", ...) or keep it for convenience?
* would it be better if append/prepend would use malloc instead of realloc? this would allow literal strings as input, but would force users to store the new string
* should the third sub(s,i,j) parameter be the length instead of the end index?
* rename hasChar/hasString?
* negative values for start/end in creplace,...
* creplace, should n==0 mean replace none, or all? and maybe -1 all?

## Planned Functions
* index
* replace
* compare
* find
* match
* substitute
* show - show \n \t ...
* protect - make regex safe
* split
* cinsert
* sinsert/insert?
* equal/isequal
* contains/containss
* contains/containsc
* file functions
* more print functions: uprint, xprint, fprint, cprint, pprint, bprint

## Improvements
* f2s - optional parameter for the number of decimal places
* scount - optional start/end range like ccount
* strfmt - remove the limit of 1023 characters (P_BUFFERSIZE)
* P_BUFFERSIZE should be settable from the command line
* cursor movement, clearing and scrolling macros are commented out in the header
* leaving out optional parameters doesn't compile with strict standards like `-std=c11`, only with the compiler default or `-std=gnu11`
* malloc/malloc.h makes the lib macOS only, and nothing uses it at the moment
* TXT_NOBOLD is `\e[21m`, which many terminals show as double underline, `\e[22m` turns off bold and dim

## Ideas
functions of other languages and libs, as inspiration.

### C

<https://en.cppreference.com/w/c/string/byte>  
<https://pubs.opengroup.org/onlinepubs/7908799/xsh/strings.h.html>

    strcpy copies one string to another
    strncpy copies a certain amount of characters from one string to another
    strcat concatenates two strings
    strncat concatenates a certain amount of characters of two strings
    strxfrm transform a string so that strcmp would produce the same result as strcoll
    strlen returns the length of a given string
    strcmp compares two strings
    strncmp compares a certain number of characters from two strings
    strcoll compares two strings in accordance to the current locale
    strchr finds the first occurrence of a character
    strrchr finds the last occurrence of a character
    strspn returns the length of the maximum initial segment that consists of only the characters found in another byte string
    strcspn returns the length of the maximum initial segment that consists of only the characters not found in another byte string
    strpbrk finds the first location of any character from a set of separators
    strstr finds the first occurrence of a substring of characters
    strtok finds the next token in a byte string
    memchr searches an array for the first occurrence of a character
    memcmp compares two buffers
    memset fills a buffer with a character
    memcpy copies one buffer to another
    memmove moves one buffer to another
    strerror returns a text version of a given error code

    isalnum checks if a character is alphanumeric
    isalpha checks if a character is alphabetic
    islower checks if a character is lowercase
    isupper checks if a character is an uppercase character
    isdigit checks if a character is a digit
    isxdigit checks if a character is a hexadecimal character
    iscntrl checks if a character is a control character
    isgraph checks if a character is a graphical character
    isspace checks if a character is a space character
    isblank checks if a character is a blank character
    isprint checks if a character is a printing character
    ispunct checks if a character is a punctuation character
    tolower converts a character to lowercase
    toupper converts a character to uppercase

    int    bcmp(const void *, const void *, size_t);
    void   bcopy(const void *, void *, size_t);
    void   bzero(void *, size_t);
    int    ffs(int);
    char   *index(const char *, int);
    char   *rindex(const char *, int);
    int    strcasecmp(const char *, const char *);
    int    strncasecmp(const char *, const char *, size_t);

    atof converts a byte string to a floating point value
    atoi atol atoll (C++11) converts a byte string to an integer value
    strtol strtoll (C++11) converts a byte string to an integer value
    strtoul strtoull (C++11) converts a byte string to an unsigned integer value
    strtof strtod strtold converts a byte string to a floating point value

### Lua

<https://www.lua.org/manual/5.4/manual.html#6.4>

    string.byte (s [, i [, j]])
    string.char (···)
    string.pack (fmt, v1, v2, ···)
    string.packsize (fmt)
    string.unpack (fmt, s [, pos])

### Python

<https://docs.python.org/3/library/stdtypes.html#string-methods>

    str.removeprefix(prefix, /)
    str.removesuffix(suffix, /)
    str.split(sep=None, maxsplit=-1)
    str.splitlines([keepends])

    str.capitalize()
    str.casefold()
    str.encode(encoding="utf-8", errors="strict")
    str.endswith(suffix[, start[, end]])
    str.expandtabs(tabsize=8)
    str.format(*args, **kwargs)
    str.format_map(mapping)
    str.rfind(sub[, start[, end]])
    str.rindex(sub[, start[, end]])
    str.rpartition(sep)
    str.rsplit(sep=None, maxsplit=-1)
    str.rstrip([chars])
    str.startswith(prefix[, start[, end]])
    str.swapcase()
    str.title()
    str.translate(table)
    str.zfill(width)
    str.isalnum()
    str.isalpha()
    str.isascii()
    str.isdecimal()
    str.isdigit()
    str.isidentifier()
    str.islower()
    str.isnumeric()
    str.isprintable()
    str.isspace()
    str.istitle()
    str.isupper()
