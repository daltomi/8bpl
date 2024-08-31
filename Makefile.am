# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

AM_CFLAGS = -std=c11

AM_CPPFLAGS = 	-Ilib -I$(top_srcdir)/lib \
				-Isrc -I$(top_srcdir)/src \
				-Isrc/internal -I$(top_srcdir)/src/internal \
				-Ilib/easing -I$(top_srcdir)/lib/easing \
				-Ilib/pico_headers -I$(top_srcdir)/lib/pico_headers \
				-Ilib/tilengine/include -I$(top_srcdir)/lib/tilengine/include

SUBDIRS = lib/tilengine data

AM_CTAGSFLAGS = -a -R src/ lib/ /usr/include/SDL2

BUILT_SOURCES = assets_dir.h

CLEANFILES = src/assets_dir.h

assets_dir.h: Makefile
	@test -f src/$@ || $(MAKE) make_assetdir

make_assetdir:
	@echo '#ifdef DEVEL' > src/assets_dir.h
	@echo '#define ASSETS_DIR "data/assets"' >> src/assets_dir.h
	@echo '#else' >> src/assets_dir.h
	@echo '#define ASSETS_DIR "$(pkgdatadir)/assets"' >> src/assets_dir.h
	@echo '#endif' >> src/assets_dir.h

bin_PROGRAMS = game

game_LDADD = lib/tilengine/libtilengine.a

game_SOURCES =	src/main.h						\
				src/main.c						\
				src/board.h						\
				src/board.c						\
				src/resource.h					\
				src/internal/memory.h			\
				src/internal/memory.c			\
				src/internal/state.h			\
				src/internal/state.c			\
				src/internal/text.h				\
				src/internal/text.c				\
				src/internal/audio.h			\
				src/internal/audio.c			\
				src/internal/resource.c			\
				src/internal/macro.h			\
				lib/easing/easing.h				\
				lib/easing/easing.c				\
				lib/pico_headers/pico_hit.h		\
				lib/pico_headers/pico_math.h

nodist_game_SOURCES = $(top_srcdir)/src/assets_dir.h

EXTRA_DIST = lib/pico_headers/GIT_LAST_LOG				\
			$(top_srcdir)/doc/*							\
			lib/tilengine/GIT_LAST_LOG


dist_doc_DATA = LICENSE README FAQ CREDITS				\
				lib/tilengine/LICENSE.tilengine			\
				lib/tilengine/README.md.tilengine		\
				lib/pico_headers/README.md.pico_headers

dist-hook:
	chmod u+w $(distdir)/README
	cp $(distdir)/doc/dist/README $(distdir)/README

distclean-local:
	-@rm -rf autom4te.cache
	-@rm -rf src/.deps	\
	aclocal.m4 \
	*~ \
	compile \
	configure \
	config.guess \
	config.sub \
	depcomp \
	install-sh \
	Makefile.in \
	missing \
	src/config.h.in	\
	src/*~ \
	lib/tilengine/Makefile.in
