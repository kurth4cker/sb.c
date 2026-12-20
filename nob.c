// SPDX-License-Identifier: ISC
// SPDX-FileCopyrightText: 2025 kurth4cker <kurth4cker@gmail.com>

#include <stdlib.h>

#define NOB_EXPERIMENTAL_DELETE_OLD
#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

static void
cc(Nob_Cmd *cmd)
{
    const char *cc = getenv("CC");
    if (cc == NULL) {
        #if defined(__unix__) || defined(__APPLE__)
            cc = "cc";
        #elif defined(_WIN32)
            cc = "cl";
        #endif
    }
    nob_cmd_append(cmd, cc);
}

static void
cflags_development(Nob_Cmd *cmd)
{
    #if defined(__unix__) || defined(__APPLE__)
        nob_cmd_append(cmd, "-g");
        nob_cmd_append(cmd, "-Wall", "-Wextra", "-Werror");
    #elif defined(_WIN32)
        nob_cmd_append(cmd, "/nologo", "/std:c17");
        nob_cmd_append(cmd, "/W4");
    #endif
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    bool test = false;
    bool compliance = false;
    // bool help = false;

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "test") == 0 || strcmp(argv[i], "check") == 0) {
            test = true;
        } else if (strcmp(argv[i], "compliance") == 0) {
            compliance = true;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "help") == 0) {
            // help = true;
        }
    }

    Nob_Cmd cmd = { 0 };

    const char *c_stds[] = {
        "-std=c99",
        "-std=c11",
        "-std=c17",
        "-std=c23",
    };
    for (int i = 0; i == 0 || compliance && i < sizeof(c_stds)/sizeof(*c_stds); i++) {
        cc(&cmd);
        cflags_development(&cmd);
        nob_cmd_append(&cmd, c_stds[i], "-pedantic");
        nob_cc_output(&cmd, "example");
        nob_cc_inputs(&cmd, "sb.c", "example.c");
        if (!nob_cmd_run_sync_and_reset(&cmd)) {
            exit(EXIT_FAILURE);
        }
    }

    if (test) {
        nob_cmd_append(&cmd, "./example");
        if (!nob_cmd_run_sync_and_reset(&cmd)) {
            exit(EXIT_FAILURE);
        }
    }
}
