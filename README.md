![header](./etc/pinocchio_header.jpg)

# Pinocchio

> **Version 0.1.0: pinocchio is young, everything can break.** Names and functions can change with any release before 1.0.0. Pin the version you use, and see [CHANGELOG.md](CHANGELOG.md) for what changed.

Yes, yet another string library. Why? Because the libs I found use structs. I'm a Lua lover and I
tried to create something that reminds me of Lua, but without exaggerating too much, cause I still
want to write C code. This lib is only supposed to take away my pain, and not more.

* strings are just `char *`, so they work with every other C function
* optional parameters
* pass as many strings as you want to `join`, `append`, `print`, ...
* macros for colored terminal output

# Example

```c
#include <pinocchio.h>

int main(void)
{
   string A = str("   knock knock   ");
   strip(A);
   append(A, ", who's", " there?");
   print(A);                             // knock knock, who's there?

   string B = sub(A, 1, 5);              // indices like in Lua
   string C = sub(A, -6);                // negative ones count from the end
   string D = glue(" - ", B, C, "Pinocchio");
   print(upper(D));                      // KNOCK - THERE? - PINOCCHIO

   string E = center(" bye ", 21, '*');  // the fill character is optional
   printf(FG_GREEN TXT_BOLD "%s" TXT_OFF "\n", E); // ******** bye ********

   freestr(A, B, C, D, E);
   return 0;
}
```

# Install

    make install PREFIX=/path/to/folder

    gcc main.c -I/path/to/folder/include -L/path/to/folder/lib -lpinocchio -o main

Currently macOS only.

# Documentation
* [User documentation](doc/libuser.md) - all functions with examples
* [ToDo](doc/todo.md) - open questions and planned functions
