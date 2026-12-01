#include <cdk.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    CDKSCREEN* screen = initCDKScreen(NULL);
    if (screen == NULL) {
        endCDK();
        fputs("Could not initialize the terminal screen.\n", stderr);
        return EXIT_FAILURE;
    }

    const char* message[] = {"</B>Hello, World!<!B>"};
    CDKLABEL* label = newCDKLabel(screen, CENTER, CENTER, message, 1, false, false);
    int key = ERR;
    if (label != NULL) {
        curs_set(0);
        set_escdelay(50);
        refreshCDKScreen(screen);
        do {
            key = getchCDKObject(ObjOf(label), NULL);
        } while (key != KEY_ESC && key != ERR);
    }

    destroyCDKScreenObjects(screen);
    destroyCDKScreen(screen);
    endCDK();

    if (key == ERR) {
        fputs("Could not create or read the terminal UI.\n", stderr);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
