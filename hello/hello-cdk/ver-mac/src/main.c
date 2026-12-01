#include <cdk.h>
#include <DialectController.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define var __auto_type

// Component
typedef struct {
    DialectController* ctrl;
} HCComponent;

HCComponent* hcComponent(void) {
    static HCComponent cmp;
    return &cmp;
}

// Handwritten callbacks used by hcRegisterEffects.
void hcReportError(DialectContext* dc);
void hcResetLabelText(DialectContext* dc);
void hcWillCreateScreen(DialectContext* dc);
void hcWillCreateTxt(DialectContext* dc);
void hcWillDestroyScreen(DialectContext* dc);
void hcWillDestroyTxt(DialectContext* dc);

#define DIALECT_IMPLEMENTATION
#define DIALECT_STD_FUN_IMPLEMENTATION
#include "dialect.h"

#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include <DialectController.h>
#include <registerOneliners.h>

void hcLogStateChanges(DialectContext* dc) {
    char *prefix = "HC";
    int key = dc->recentField(dc);
    var value = dc->field(dc, key);
    char number[sizeof(int) * CHAR_BIT + 2];
    const char* text = "";
    if (value.kind == D_VALUE_BOOL) {
        text = value.as.boolean ? "true" : "false";
    }
    else if (value.kind == D_VALUE_INT) {
        snprintf(number, sizeof(number), "%d", value.as.integer);
        text = number;
    }
    else if (value.kind == D_VALUE_STRING) {
        text = value.as.str;
    }
    fprintf(
        stderr,
        "ИГР %s k/v: '%s'/'%s'\n",
        prefix,
        dialectFString(key),
        text ? text : ""
    );
    dialectValueFree(&value);
}

// VM
typedef struct {
    CDKLABEL* label;
    CDKSCREEN* screen;
} HCVM;

HCVM* hcVM(void) {
    static HCVM vm;
    return &vm;
}

// Effects
void hcReportError(DialectContext* dc) {
    var c = (const HCContext*)dc;
    fprintf(stderr, "%s\n", c->error);
}

void hcResetLabelText(DialectContext* dc) {
    var c = (const HCContext*)dc;
    const char* message[] = {c->labelText};
    setCDKLabelMessage(hcVM()->label, message, 1);
}

void hcWillCreateScreen(DialectContext* dc) {
    (void)dc;
    var screen = initCDKScreen(NULL);
    hcVM()->screen = screen;
    hcSet(F.didCreateScreen, dialectValueBool(screen != NULL));
}

void hcWillCreateTxt(DialectContext* dc) {
    (void)dc;
    var vm = hcVM();
    // Reserve room for the longer message in the fixed-width label window.
    const char* message[] = {"                 "};
    var label = newCDKLabel(
        vm->screen,
        CENTER,
        CENTER,
        message,
        1,
        false,
        false
    );
    vm->label = label;
    hcSet(F.didCreateTxt, dialectValueBool(label != NULL));
}

void hcWillDestroyScreen(DialectContext* dc) {
    var c = (const HCContext*)dc;
    if (c->didCreateScreen) {
        destroyCDKScreen(hcVM()->screen);
    }
    endCDK();
    hcSet(F.didDestroyScreen, dialectValueBool(true));
}

void hcWillDestroyTxt(DialectContext* dc) {
    (void)dc;
    var label = hcVM()->label;
    eraseCDKLabel(label);
    destroyCDKLabel(label);
    hcSet(F.didDestroyTxt, dialectValueBool(true));
}

int main(void) {
    var c = hcContextCreate();
    var dc = (DialectContext *)c;
    hcComponent()->ctrl = dialectControllerCreate(dc);
    var ctrl = hcComponent()->ctrl;
    hcRegisterShoulds(ctrl);
    // Debug print
    dialectControllerRegisterCallback(ctrl, hcLogStateChanges);

    hcRegisterEffects(ctrl);

    hcSet(F.didSetup, dialectValueBool(true));

    if (c->isRunning) {
        var vm = hcVM();
        curs_set(0);
        set_escdelay(50);
        refreshCDKScreen(vm->screen);
        do {
            int key = getchCDKObject(ObjOf(vm->label), NULL);
            hcSet(F.inputKey, dialectValueInt(key));
        } while (c->isRunning);
    }

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return EXIT_SUCCESS;
}
