#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include "commands.h"

#define VERSION "0.2.0"

static void print_usage(void) {
    printf("ohbobidft -- personal diary v%s\n", VERSION);
    printf("Usage:\n");
    printf("  ohbobidft              Show entries grid (default)\n");
    printf("  ohbobidft ne           New entry (default: tomorrow)\n");
    printf("  ohbobidft ne -w        New entries for the week\n");
    printf("  ohbobidft ne -d DATE   New entry for DATE\n");
    printf("  ohbobidft se           Show entries grid\n");
    printf("  ohbobidft se -d DATE   Show grid starting at DATE\n");
    printf("  ohbobidft ee           Edit existing entry\n");
    printf("  ohbobidft ee -d DATE   Edit entry for DATE\n");
    printf("  ohbobidft -h, --help   Show this help\n");
    printf("  ohbobidft -v, --version Show version\n");
    printf("\nData directory: %s\n", storage_dir());
}

int main(int argc, char *argv[]) {
    if (!storage_init()) {
        fprintf(stderr, "error: could not initialize data storage\n");
        return 1;
    }

    if (argc < 2) {
        return cmd_se(argc, argv);
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_usage();
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
        printf("ohbobidft (diary) v%s\n", VERSION);
        return 0;
    }

    if (strcmp(argv[1], "ne") == 0) {
        return cmd_ne(argc, argv);
    }

    if (strcmp(argv[1], "se") == 0) {
        return cmd_se(argc, argv);
    }

    if (strcmp(argv[1], "ee") == 0) {
        return cmd_ee(argc, argv);
    }

    print_usage();
    return 1;
}
