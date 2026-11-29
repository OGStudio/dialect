#include <cdk.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int runCounter(CDKSCREEN* screen) {
    unsigned long count = 0;
    char countText[64] = "<C>Press the button to count";
    const char* message[] = {"<C></B>Hello, World!<!B>", "", countText};
    bool mouseEnabled = mousemask(BUTTON1_CLICKED, NULL) != 0;
    const char* keys[] = {
        mouseEnabled ? "Click or press Enter/Space to increment   Esc to quit"
                     : "Enter or Space to increment   Esc to quit"
    };
    int top = getmaxy(stdscr) / 2 - 4;

    CDKLABEL* label = newCDKLabel(screen, CENTER, top, message, 3, FALSE, FALSE);
    CDKBUTTON* button = newCDKButton(screen, CENTER, top + 4, "Increment", NULL, TRUE, FALSE);
    CDKLABEL* help = newCDKLabel(screen, CENTER, top + 8, keys, 1, FALSE, FALSE);
    if (label == NULL || button == NULL || help == NULL) {
        return EXIT_FAILURE;
    }

    refreshCDKScreen(screen);
    while (button->exitType != vESCAPE_HIT && button->exitType != vERROR) {
        int key = getchCDKObject(ObjOf(button), NULL);
        if (key == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) != OK || (event.bstate & BUTTON1_CLICKED) == 0 ||
                !wenclose(button->win, event.y, event.x)) {
                continue;
            }
            key = KEY_ENTER;
        }

        if (injectCDKButton(button, (chtype)key) == 0) {
            count += count == 7 ? 10 : 1;
            snprintf(countText, sizeof(countText), "<C>Count: '%lu'", count);
            setCDKLabelMessage(label, message, 3);
        }
    }

    return button->exitType == vESCAPE_HIT ? EXIT_SUCCESS : EXIT_FAILURE;
}

int main(void) {
    CDKSCREEN* screen = initCDKScreen(initscr());
    if (screen == NULL) {
        endCDK();
        fputs("Could not initialize the terminal screen.\n", stderr);
        return EXIT_FAILURE;
    }

    curs_set(0);
    int status = runCounter(screen);
    mousemask(0, NULL);
    destroyCDKScreenObjects(screen);
    destroyCDKScreen(screen);
    endCDK();

    if (status != EXIT_SUCCESS) {
        fputs("Could not create or read the terminal UI.\n", stderr);
    }
    return status;
}
