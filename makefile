.SILENT:
.PHONY: all dir lib install install_man uninstall cln tst demo man doc

# where "make install" copies the library, e.g. make install PREFIX=/path/to/folder
# a PREFIX set in the environment is used as well
PREFIX?=/usr/local

# where "make install_man" copies the manpage, some systems use ${PREFIX}/share/man
MANDIR?=${PREFIX}/man

LIB=bld/libpinocchio.a
HDR=src/pinocchio.h

# memory and undefined behaviour checks for the tests, turn off with: make tst SAN=
SAN=-g -fsanitize=address,undefined -fno-sanitize-recover=undefined

NOCOLOR?=false

ifeq (${NOCOLOR},true)
DEVNULL=> /dev/null
endif

all: cln tst

dir:
	mkdir -p bld/doc

lib: dir
	gcc -O2 -Wall -c src/pinocchio.c -Isrc -o bld/pinocchio.o
	ar rcs ${LIB} bld/pinocchio.o

install: lib
	mkdir -p "${PREFIX}/lib" "${PREFIX}/include"
	cp ${LIB} "${PREFIX}/lib/"
	cp ${HDR} "${PREFIX}/include/"
	echo "installed to ${PREFIX}"

install_man: man
	mkdir -p "${MANDIR}/man3"
	cp bld/doc/pinocchio.3 "${MANDIR}/man3/"
	echo "manpage installed to ${MANDIR}/man3"

uninstall:
	rm -f "${PREFIX}/lib/libpinocchio.a" "${PREFIX}/include/pinocchio.h" "${MANDIR}/man3/pinocchio.3"

demo: dir
	gcc -Wall src/pinocchio.c tst/demo.c -Isrc -o ./bld/demo && ./bld/demo ${FUNC}

tst: dir
	gcc -Wall ${SAN} -DNOCOLOR=${NOCOLOR} src/pinocchio.c tst/test.c tst/test_prefix.c tst/test_helper.c -Isrc -Itst -o ./bld/test && ./bld/test ${DEVNULL}

cln:
	rm -rf bld

man: dir
	echo "generating manpage"   ; pandoc doc/libuser.md -s -f gfm -t man   -o bld/doc/pinocchio.3    --metadata title="pinocchio" --metadata section=3

doc: man
	echo "generating PDF"       ; pandoc doc/libuser.md -s -f gfm -t pdf   -o bld/doc/pinocchio.pdf  -V geometry:margin=2cm
	echo "generating HTML"      ; pandoc doc/libuser.md -s -f gfm -t html  -o bld/doc/pinocchio.html --metadata title="Pinocchio"
	echo "generating Vim help"  ; pandoc doc/libuser.md -f gfm -t etc/vimhelp.lua -o bld/doc/pinocchio.txt

