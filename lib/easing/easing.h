//
// This is free and unencumbered software released into the public domain.
//
// Anyone is free to copy, modify, publish, use, compile, sell, or
// distribute this software, either in source code form or as a compiled
// binary, for any purpose, commercial or non-commercial, and by any
// means.
//
// In jurisdictions that recognize copyright laws, the author or authors
// of this software dedicate any and all copyright interest in the
// software to the public domain. We make this dedication for the benefit
// of the public at large and to the detriment of our heirs and
// successors. We intend this dedication to be an overt act of
// relinquishment in perpetuity of all present and future rights to this
// software under copyright law.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
// EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
// IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
// OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
// ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
// OTHER DEALINGS IN THE SOFTWARE.
//
//
// For more information, please refer to <https://unlicense.org>
//

// ChangeLog:
//  - code style

#ifndef AH_EASING_H
#define AH_EASING_H

#if defined(__LP64__) && !defined(AH_EASING_USE_DBL_PRECIS)
#define AH_EASING_USE_DBL_PRECIS
#endif

#ifdef AH_EASING_USE_DBL_PRECIS
#define AH_FLOAT_TYPE double
#else
#define AH_FLOAT_TYPE float
#endif
typedef AH_FLOAT_TYPE easing_t;

#if defined __cplusplus
extern "C" {
#endif

typedef easing_t (*easing_fn_t)(easing_t);

// Linear interpolation (no easing)
easing_t easing_interpolation(easing_t p);

// Quadratic easing; p^2
easing_t easing_quad_in(easing_t p);
easing_t easing_quad_out(easing_t p);
easing_t easing_quad_inout(easing_t p);

// Cubic easing; p^3
easing_t easing_cubic_in(easing_t p);
easing_t easing_cubic_out(easing_t p);
easing_t easing_cubic_inout(easing_t p);

// Quartic easing; p^4
easing_t easing_quartic_in(easing_t p);
easing_t easing_quartic_out(easing_t p);
easing_t easing_quartic_inout(easing_t p);

// Quintic easing; p^5
easing_t easing_quintic_in(easing_t p);
easing_t easing_quintic_out(easing_t p);
easing_t easing_quintic_inout(easing_t p);

// Sine wave easing; sin(p * PI/2)
easing_t easing_sine_in(easing_t p);
easing_t easing_sine_out(easing_t p);
easing_t easing_sine_inout(easing_t p);

// Circular easing; sqrt(1 - p^2)
easing_t easing_circular_in(easing_t p);
easing_t easing_circular_out(easing_t p);
easing_t easing_circular_inout(easing_t p);

// Exponential easing, base 2
easing_t easing_exponential_in(easing_t p);
easing_t easing_exponential_out(easing_t p);
easing_t easing_exponential_inout(easing_t p);

// Exponentially-damped sine wave easing
easing_t easing_elastic_in(easing_t p);
easing_t easing_elastic_out(easing_t p);
easing_t easing_elastic_inout(easing_t p);

// Overshooting cubic easing; 
easing_t easing_back_in(easing_t p);
easing_t easing_back_out(easing_t p);
easing_t easing_back_inout(easing_t p);

// Exponentially-decaying bounce easing
easing_t easing_bounce_in(easing_t p);
easing_t easing_bounce_out(easing_t p);
easing_t easing_bounce_inout(easing_t p);

#ifdef __cplusplus
}
#endif

#endif
