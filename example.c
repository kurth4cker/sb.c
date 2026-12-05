// SPDX-License-Identifier: ISC
// SPDX-FileCopyrightText: 2025 kurth4cker <kurth4cker@gmail.com>

#include <string.h>
#include <assert.h>
#include <stdlib.h>

#include "sb.h"

int main(void)
{
    {
        Sb sb = { 0 };
        sb_malloc_append_str(&sb, "hello");
        sb_malloc_append_char(&sb, ' ');
        sb_malloc_append_str(&sb, "world");

        char *str = sb_malloc_cstr(&sb);
        assert(strcmp(str, "hello world") == 0);
        free(str);

        sb_reset(&sb);
        assert(sb.used_size == 0);
        sb_malloc_append_str(&sb, "bye world");
        str = sb_malloc_cstr(&sb);
        assert(strcmp(str, "bye world") == 0);
        free(str);
        sb_malloc_destroy(&sb);
    }
    {
        Sb hello = { 0 };
        sb_malloc_append_str(&hello, "hello");
        Sb world = { 0 };
        sb_malloc_append_str(&world, "world");

        Sb sb = { 0 };
        sb_malloc_concat(&sb, &hello);
        sb_malloc_append_char(&sb, ' ');
        sb_malloc_concat(&sb, &world);

        char *str = sb_malloc_cstr(&sb);
        assert(strcmp(str, "hello world") == 0);
        free(str);
        sb_malloc_destroy(&sb);
        sb_malloc_destroy(&hello);
        sb_malloc_destroy(&world);
    }

    {
        Sb sb = { 0 };
        const char *greeting = "hello world";
        sb_malloc_append_str(&sb, greeting);
        sb_malloc_append_null(&sb);
        assert(strlen(greeting) + 1 == sb.used_size);
        assert(strcmp(sb.data, greeting) == 0);
        sb_malloc_destroy(&sb);
    }
}
