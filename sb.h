// SPDX-License-Identifier: ISC
// SPDX-FileCopyrightText: 2025 kurth4cker <kurth4cker@gmail.com>

/* Release notes:
    - 0.3.0-dev:
        Deprecated:
            - Sb: Use 'struct sb' instead. Or typedef yourself.
    - v0.2.0:
        Added functions:
            - sb_append_null()
            - sb_reset()

    - v0.1.0: Basic functionality.
*/

// TODO: add header documentation

#ifndef SB_H_INCLUDED
#define SB_H_INCLUDED

#ifndef __has_c_attribute
#   define __has_c_attribute(x) 0
#endif

#if __has_c_attribute(deprecated)
#   if defined(__STDC__) && __STDC_VERSION__ == 202311L
#       define sb_attr_deprecated [[deprecated]]
#       define sb_attr_deprecated_msg(x) [[deprecated(x)]]
#   endif
#endif
#ifndef sb_attr_deprecated
#   define sb_attr_deprecated
#   define sb_attr_deprecated_msg(x)
#endif

#include <stdarg.h>
#include <stddef.h>
#include <stdbool.h>

// Main structure. Zero initialization is valid. So you can directly use it
// with all functions.
struct sb {
    char *data;
    size_t used_size, capacity;
};

sb_attr_deprecated_msg("Use 'struct sb' instead")
typedef struct sb Sb;

// Append given char.
bool sb_malloc_append_char(struct sb *sb, int ch);

// Append given string. Note that there is no trailing null is appended to Sb.
bool sb_malloc_append_str(struct sb *sb, const char *str);
bool sb_malloc_concat(struct sb *dest, const struct sb *src);

// Return a dynamically allocated C string representation of Sb.
char *sb_malloc_cstr(const struct sb *sb);

// Free internal data structures. (sb.data)
//
//     struct sb sb = { 0 };
//     // ...
//     sb_destroy(&sb);
void sb_malloc_destroy(struct sb *sb);

// Reset size to zero.
void sb_reset(struct sb *sb);

// Append null to the sb. You can now use sb.data as a C string.
bool sb_malloc_append_null(struct sb *sb);

#endif // SB_H_INCLUDED
