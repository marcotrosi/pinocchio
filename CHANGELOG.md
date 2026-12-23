# Changelog

Before 1.0.0 every new minor version can break programs: names and functions can change.

## 0.1.0

The first public version.

- Create, join, glue, repeat and align strings, get substrings
- Append and prepend to strings
- Change strings directly: lower and upper case, reverse, strip, replace characters
- Find and count characters, count substrings
- Convert numbers, characters, booleans and addresses to strings, and strings to numbers
- Print strings and integers
- Macros for text attributes and colors in the terminal
- Optional parameters, and any number of strings (up to 120) for functions like `join` and `print`
- Short names like `join`, that can be turned off if they conflict with other names, then `p_join` is used
- Static library and header with `make install`, manpage with `make install_man`
- Automated tests with `make tst`
