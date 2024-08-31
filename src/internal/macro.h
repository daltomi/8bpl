/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

//////////////////////////////////////////////////

typedef uint8_t bit_t;

#define BIT(b)        (1U << (b))
#define SET_BIT(v, b) ((v) |= (b))
#define CLR_BIT(v, b) ((v) &= ~(b))
#define TGL_BIT(v, b) ((v) ^= (b))
#define CHK_BIT(v, b) ((v) & (b))
#define NOT_BIT(v, b) (!CHK_BIT((v),(b)))


#define ASSERT(Test)                                                         \
do {                                                                         \
    if (!(Test)) {                                                           \
        fprintf (stderr, "Assertion \"%s\" failed in file %s at line %d\n",  \
                 #Test, __FILE__, __LINE__);                                 \
        _Exit(EXIT_FAILURE);                                                 \
    }                                                                        \
} while (0)

#ifdef DEBUG
#define ASSERT_DBG(Test) ASSERT((Test))

#define ASSERT_MESSAGE_DBG(Test,...)    \
do {                                    \
    if (!(Test)) {                      \
        WARNING_DBG(__VA_ARGS__);       \
    }                                   \
    ASSERT((Test));                     \
} while (0)

#else

#define ASSERT_DBG(Test)

#define ASSERT_MESSAGE_DBG(Test,...)

#endif //DEBUG

#define ASSERT_MESSAGE(Test,...)    \
do {                                \
    if (!(Test)) {                  \
        WARNING(__VA_ARGS__);       \
    }                               \
    ASSERT((Test));                 \
} while (0)


#define SHOW_MESSAGE(Mesg, ...) (fprintf(stderr,"" Mesg "",##__VA_ARGS__))
#define SHOW_MESSAGE_HEADER     (fprintf(stderr,"\n"))
//#define SHOW_MESSAGE_HEADER     (fprintf(stderr,"\n%s\n","------------------"))

#define WARNING(...)                              \
do {                                              \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Warning:\n" __VA_ARGS__);         \
  SHOW_MESSAGE_HEADER;                            \
} while (0)

#define MESSAGE(...)                              \
do {                                              \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Message:\n" __VA_ARGS__);         \
  SHOW_MESSAGE_HEADER;                            \
} while (0)


#define STOP(...)                                 \
do {                                              \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Stop:\n" __VA_ARGS__);            \
  SHOW_MESSAGE_HEADER;                            \
  ASSERT(0);                                      \
} while (0)


#ifdef DEBUG
#define WARNING_DBG(...)                          \
do {                                              \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Debug - Warning:\n" __VA_ARGS__); \
  SHOW_MESSAGE_HEADER;                            \
} while (0)

#define MESSAGE_DBG(...)                          \
do {                                              \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Debug - Message:\n" __VA_ARGS__); \
  SHOW_MESSAGE_HEADER;                            \
} while (0)

#define STOP_DBG(...)                             \
 do {                                             \
  SHOW_MESSAGE_HEADER;                            \
  SHOW_MESSAGE("Debug - Stop:\n" __VA_ARGS__);    \
  SHOW_MESSAGE_HEADER;                            \
  ASSERT_DBG(0);                                  \
} while (0)

#else

#define WARNING_DBG(...)

#define MESSAGE_DBG(...)

#define STOP_DBG(...)

#endif

#define CRITICAL_CALL(function)                \
{                                              \
    if (!function) {                           \
        STOP("CRITICAL_CALL(%s)", #function);  \
    }                                          \
}


