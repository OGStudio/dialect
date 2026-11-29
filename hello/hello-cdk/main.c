#include <cdk.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

const char GREETING[] = "<C></B>Hello, World!<!B>";

struct {
    unsigned long count;
    CDKLABEL* label;
} counter;

void incrementCounter(CDKBUTTON* button) {
    (void)button;
    counter.count += counter.count == 7 ? 10 : 1;
    char countText[64];
    snprintf(countText, sizeof(countText), "<C>Count: '%lu'", counter.count);
    const char* message[] = {GREETING, "", countText};
    setCDKLabelMessage(counter.label, message, 3);
}

int runCounter(CDKSCREEN* screen) {
    const char* message[] = {GREETING, "", "<C>Press the button to count"};
    bool mouseEnabled = mousemask(BUTTON1_CLICKED, NULL) != 0;
    const char* keys[] = {
        mouseEnabled ? "Click or press Enter/Space to increment   Esc to quit"
                     : "Enter or Space to increment   Esc to quit"
    };
    int top = getmaxy(stdscr) / 2 - 4;

    counter.count = 0;
    counter.label = newCDKLabel(screen, CENTER, top, message, 3, false, false);
    CDKBUTTON* button = newCDKButton(screen, CENTER, top + 4, "Increment", incrementCounter, true, false);
    CDKLABEL* help = newCDKLabel(screen, CENTER, top + 8, keys, 1, false, false);
    if (counter.label == NULL || button == NULL || help == NULL) {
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

        injectCDKButton(button, (chtype)key);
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
