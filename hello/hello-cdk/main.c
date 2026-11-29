#ifndef __APPLE__
#define _POSIX_C_SOURCE 200809L
#endif

#include <cdk.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef __APPLE__
#include <mach/mach_time.h>
#else
#include <time.h>
#endif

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

double monotonicSeconds(void) {
#ifdef __APPLE__
    mach_timebase_info_data_t timebase;
    mach_timebase_info(&timebase);
    return (double)mach_absolute_time() * timebase.numer / timebase.denom / 1e9;
#else
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)now.tv_sec + now.tv_nsec / 1e9;
#endif
}

int runCounter(CDKSCREEN* screen) {
    const int timeoutSeconds = 5;
    int secondsLeft = timeoutSeconds;
    char timerText[32];
    snprintf(timerText, sizeof(timerText), "Time left: %ds", secondsLeft);
    const char* timerMessage[] = {timerText};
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
    CDKLABEL* timer = newCDKLabel(screen, CENTER, top + 7, timerMessage, 1, false, false);
    CDKLABEL* help = newCDKLabel(screen, CENTER, top + 8, keys, 1, false, false);
    if (counter.label == NULL || button == NULL || timer == NULL || help == NULL) {
        return EXIT_FAILURE;
    }

    nodelay(button->win, true);
    set_escdelay(50);
    refreshCDKScreen(screen);
    double lastInput = monotonicSeconds();
    while (button->exitType != vESCAPE_HIT && button->exitType != vERROR) {
        double elapsed = monotonicSeconds() - lastInput;
        if (elapsed >= timeoutSeconds) {
            return EXIT_SUCCESS;
        }
        int remaining = timeoutSeconds - (int)elapsed;
        if (remaining != secondsLeft) {
            secondsLeft = remaining;
            snprintf(timerText, sizeof(timerText), "Time left: %ds", secondsLeft);
            setCDKLabelMessage(timer, timerMessage, 1);
        }

        int key = getchCDKObject(ObjOf(button), NULL);
        if (key == ERR) {
            napms(10);
            continue;
        }
        lastInput = monotonicSeconds();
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
