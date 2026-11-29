#define _XOPEN_SOURCE_EXTENDED 1
#include <cdk.h>

#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

typedef struct {
    const wchar_t* countFormat;
    const wchar_t* greeting;
    const wchar_t* help;
    const wchar_t* increment;
    const wchar_t* language;
    const wchar_t* mouseHelp;
    const wchar_t* prompt;
} CounterText;

const CounterText COUNTER_TEXT_CHINESE = {
    .countFormat = L"计数：%lu",
    .greeting = L"你好，世界！",
    .help = L"Tab 切换   回车或空格确认   Esc 退出",
    .increment = L"增加",
    .language = L"English",
    .mouseHelp = L"点击按钮，或用 Tab 切换、回车或空格确认   Esc 退出",
    .prompt = L"按下增加按钮开始计数",
};

const CounterText COUNTER_TEXT_ENGLISH = {
    .countFormat = L"Count: '%lu'",
    .greeting = L"Hello, World!",
    .help = L"Tab to switch buttons   Enter/Space to select   Esc to quit",
    .increment = L"Increment",
    .language = L"Language",
    .mouseHelp = L"Click or use Tab and Enter/Space   Esc to quit",
    .prompt = L"Press the button to count",
};

void drawCenteredText(
    WINDOW* window,
    int row,
    const wchar_t* text
) {
    int columns = getmaxx(window);
    int width = 0;
    int length = 0;
    while (text[length] != L'\0') {
        int characterWidth = wcwidth(text[length]);
        if (characterWidth < 0 || width + characterWidth > columns) {
            break;
        }
        width += characterWidth;
        length++;
    }
    mvwaddnwstr(window, row, (columns - width) / 2, text, length);
}

void drawCounterButton(
    CDKBUTTON* button,
    const wchar_t* text,
    bool focused
) {
    WINDOW* window = button->win;
    wattrset(window, focused ? A_REVERSE : A_NORMAL);
    mvwhline(window, 1, 1, ' ', getmaxx(window) - 2);
    drawCenteredText(window, 1, text);
    wattrset(window, A_NORMAL);
    touchwin(window);
    wnoutrefresh(window);
}

int runCounter(CDKSCREEN* screen) {
    WINDOW* window = screen->window;
    const char buttonSpace[] = "         ";
    int buttonWidth = (int)sizeof(buttonSpace) - 1 + 2;
    int gap = 3;
    int left = (getmaxx(window) - (2 * buttonWidth + gap)) / 2;
    int top = getmaxy(window) / 2 - 4;
    if (getmaxx(window) < 2 * buttonWidth + gap || top + 8 >= getmaxy(window)) {
        return EXIT_FAILURE;
    }

    // CDK supplies the border and input. Wide curses draws the text inside it.
    CDKBUTTON* buttons[] = {
        newCDKButton(screen, left, top + 4, buttonSpace, NULL, TRUE, FALSE),
        newCDKButton(screen, left + buttonWidth + gap, top + 4, buttonSpace, NULL, TRUE, FALSE),
    };
    if (buttons[0] == NULL || buttons[1] == NULL) {
        return EXIT_FAILURE;
    }

    bool mouseEnabled = mousemask(BUTTON1_CLICKED, NULL) != 0;
    bool chinese = false;
    unsigned long count = 0;
    int focused = 0;
    refreshCDKScreen(screen);

    while (true) {
        const CounterText* text = chinese ? &COUNTER_TEXT_CHINESE : &COUNTER_TEXT_ENGLISH;
        wchar_t countText[64];
        const wchar_t* status = text->prompt;
        if (count != 0) {
            swprintf(countText, sizeof(countText) / sizeof(countText[0]), text->countFormat, count);
            status = countText;
        }

        werase(window);
        wattron(window, A_BOLD);
        drawCenteredText(window, top, text->greeting);
        wattroff(window, A_BOLD);
        drawCenteredText(window, top + 2, status);
        drawCenteredText(window, top + 8, mouseEnabled ? text->mouseHelp : text->help);
        wnoutrefresh(window);
        drawCounterButton(buttons[0], text->increment, focused == 0);
        drawCounterButton(buttons[1], text->language, focused == 1);
        doupdate();

        int key = getchCDKObject(ObjOf(buttons[focused]), NULL);
        if (key == KEY_MOUSE) {
            MEVENT event;
            if (getmouse(&event) != OK || (event.bstate & BUTTON1_CLICKED) == 0) {
                continue;
            }
            if (wenclose(buttons[0]->win, event.y, event.x)) {
                focused = 0;
            } else if (wenclose(buttons[1]->win, event.y, event.x)) {
                focused = 1;
            } else {
                continue;
            }
            key = KEY_ENTER;
        } else if (key == '\t' || key == KEY_BTAB) {
            focused = 1 - focused;
            continue;
        }

        CDKBUTTON* button = buttons[focused];
        int result = injectCDKButton(button, (chtype)key);
        if (button->exitType == vESCAPE_HIT || button->exitType == vERROR) {
            return button->exitType == vESCAPE_HIT ? EXIT_SUCCESS : EXIT_FAILURE;
        }
        if (result == 0) {
            if (focused == 0) {
                count += count == 7 ? 10 : 1;
            } else {
                chinese = !chinese;
            }
        }
    }
}

int main(void) {
    setlocale(LC_CTYPE, "");
    if (MB_CUR_MAX == 1) {
        const char* locale = setlocale(LC_CTYPE, "C.UTF-8");
        if (locale == NULL) {
            locale = setlocale(LC_CTYPE, "en_US.UTF-8");
        }
        // CDK reloads the locale from the environment when it initializes curses.
        if (locale == NULL || setenv("LC_ALL", locale, 1) != 0) {
            fputs("Could not initialize a UTF-8 locale.\n", stderr);
            return EXIT_FAILURE;
        }
    }

    CDKSCREEN* screen = initCDKScreen(NULL);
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
