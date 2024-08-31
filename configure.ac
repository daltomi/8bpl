AC_PREREQ([2.69])

AC_INIT([game],[0.1],[xmpp://daltomi@yax.im],[],[https://codeberg.org/daltomi/8bpl])

AC_CONFIG_AUX_DIR([build-aux])

AM_INIT_AUTOMAKE([-Wall -Werror foreign subdir-objects])

AM_MAINTAINER_MODE

AC_CONFIG_SRCDIR([src/main.c])

AC_CONFIG_HEADERS([src/config.h])

AC_CONFIG_FILES([Makefile lib/tilengine/Makefile data/Makefile])

AC_CANONICAL_HOST

AC_PROG_CC

dnl libTilengine.a
AC_PROG_RANLIB
AM_PROG_AR

AS_IF([test "x$ac_cv_prog_cc_c11" = "xno"],
	[AC_MSG_ERROR([Your compiler "$CC" doesn't support the C11 standard.])])

AC_PREPROC_IFELSE([AC_LANG_SOURCE(
				[[#define _POSIX_C_SOURCE 200809L
				#include <unistd.h>
				#ifdef _POSIX_VERSION
				#if _POSIX_VERSION != 200809L
				#error "_POSIX_VERSION != 200809L"
				#endif
				#endif]])],
				[AC_DEFINE([_POSIX_C_SOURCE], [200809L], [Define POSIX version])],
				[AC_MSG_FAILURE([Implementation must conform to the POSIX.1-2008 standard])])

AC_DEFINE([COPYRIGHT_YEAR], [m4_esyscmd([date +%Y])], [year in copyright message])

AC_CHECK_HEADERS([stdint.h strings.h SDL2/SDL.h])

AC_SEARCH_LIBS([atan2f], [m], [],
			[AC_MSG_ERROR([libm not found - install libc devel package.])])

AC_SEARCH_LIBS([SDL_Init], [SDL2], [],
			[AC_MSG_ERROR([libSDL2 not found - install SDL2 devel package.])])

AC_SEARCH_LIBS([Mix_OpenAudio], [SDL2_mixer], [],
			[AC_MSG_ERROR([libSDL2_Mixer not found - install SDL2-Mixer devel package.])])

AC_SEARCH_LIBS([png_read_image], [png], [],
			[AC_MSG_ERROR([libpng not found - install PNG devel package.])])

AC_SEARCH_LIBS([deflate], [z], [],
			[AC_MSG_ERROR([libz not found - install ZIP devel package.])])


AC_CHECK_HEADER_STDBOOL
AC_C_INLINE
AC_TYPE_INT16_T
AC_TYPE_INT32_T
AC_TYPE_INT8_T
AC_TYPE_SIZE_T
AC_TYPE_SSIZE_T
AC_TYPE_UINT16_T
AC_TYPE_UINT32_T
AC_TYPE_UINT64_T
AC_TYPE_UINT8_T

# Checks for library functions.
AC_FUNC_MALLOC
AC_FUNC_REALLOC
AC_FUNC_STRTOD
AC_CHECK_FUNCS([localeconv memset pow sqrt strcasecmp strchr strdup strrchr strtoul])

AC_OUTPUT

