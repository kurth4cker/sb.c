// SPDX-License-Identifier: ISC
// SPDX-FileCopyrightText: 2025 kurth4cker <kurth4cker@gmail.com>
// SPDX-FileCopyrightText: 2026 kurth4cker <kurth4cker@disroot.org>

#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "sb.h"

static bool sb_malloc_internal_init_if_needed(struct sb *sb)
{
    if (sb->data != NULL) {
        return true;
    }
    const size_t initial_capacity = 16;
    sb->data = calloc(initial_capacity, sizeof(*sb->data));
    if (sb->data == NULL) {
        return false;
    }
    sb->capacity = initial_capacity;
    return true;
}

static bool sb_malloc_internal_reserve(struct sb *sb, size_t extra_space)
{
    assert(sb->data != NULL);
    assert(sb->capacity > 0);
    size_t new_capacity = sb->capacity;
    while (new_capacity < sb->used_size + extra_space) {
        new_capacity *= 2;
    }

    if (new_capacity > sb->capacity) {
        char *data = realloc(sb->data, sizeof(*data) * new_capacity);
        if (data == NULL) {
            return false;
        }
        sb->data = data;
        sb->capacity = new_capacity;
    }
    return true;
}

void sb_malloc_destroy(struct sb *sb)
{
    sb->capacity = 0;
    if (sb->data != NULL) {
        free(sb->data);
    }
}

bool sb_malloc_append_char(struct sb *sb, int ch)
{
    if (!sb_malloc_internal_init_if_needed(sb) || !sb_malloc_internal_reserve(sb, 1)) {
        return false;
    }
    sb->data[sb->used_size] = ch;
    sb->used_size++;
    return true;
}

bool sb_malloc_append_null(struct sb *sb)
{
    return sb_malloc_append_char(sb, '\0');
}

bool sb_malloc_append_str(struct sb *sb, const char *str)
{
    const size_t str_len = strlen(str);
    for (size_t i = 0; i < str_len; i++) {
        if (!sb_malloc_append_char(sb, str[i])) {
            return false;
        }
    }
    return true;
}

bool sb_malloc_concat(struct sb *sb, const struct sb *src)
{
    if (!sb_malloc_internal_init_if_needed(sb) || !sb_malloc_internal_reserve(sb, src->used_size)) {
        return false;
    }
    memcpy(sb->data + sb->used_size, src->data, src->used_size);
    sb->used_size += src->used_size;
    return true;
}

char *sb_malloc_cstr(const struct sb *sb)
{
    char *str = malloc(sizeof(*str) * (sb->used_size + 1));
    if (str == NULL) {
        return NULL;
    }
    memcpy(str, sb->data, sb->used_size);
    str[sb->used_size] = '\0';
    return str;
}

void sb_reset(struct sb *sb)
{
    sb->used_size = 0;
}
