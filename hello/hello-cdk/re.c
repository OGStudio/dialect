#include <cdk.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define var __auto_type

#define DIALECT_IMPLEMENTATION
#define DIALECT_STD_FUN_IMPLEMENTATION
#include "dialect.h"

#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include <DialectController.h>
#include <registerOneliners.h>

void otherLogStateChanges(
    DialectContext* dc,
    const char* prefix
) {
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

void hcLogStateChanges(DialectContext* dc) {
    otherLogStateChanges(dc, "HC");
}

// Should functions
DialectContext* shouldChangeDidLaunch(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didSetup &&
        !c->didLaunch
    ) {
        c->didLaunch = true;
        c->recentField = F.didLaunch;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeError(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didDestroyScreen &&
        !c->didCreateScreen
    ) {
        free(c->error);
        c->error = strdup("Could not initialize the terminal screen.");
        c->recentField = F.error;
        return dc;
    }

    if (
        c->recentField == F.didDestroyScreen &&
        c->didCreateScreen &&
        !c->didReadInput
    ) {
        free(c->error);
        c->error = strdup("Could not create or read the terminal UI.");
        c->recentField = F.error;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeIsRunning(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didCreateTxt &&
        c->didCreateTxt
    ) {
        c->isRunning = true;
        c->recentField = F.isRunning;
        return dc;
    }

    if (
        c->recentField == F.inputKey &&
        c->inputKey == KEY_ESC
    ) {
        c->isRunning = false;
        c->recentField = F.isRunning;
        return dc;
    }

    if (
        c->recentField == F.inputKey &&
        c->inputKey == ERR
    ) {
        c->isRunning = false;
        c->recentField = F.isRunning;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeWillCreateScreen(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (c->recentField == F.didLaunch) {
        c->willCreateScreen = true;
        c->recentField = F.willCreateScreen;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeWillCreateTxt(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didCreateScreen &&
        c->didCreateScreen
    ) {
        c->willCreateTxt = true;
        c->recentField = F.willCreateTxt;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeWillDestroyScreen(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (c->recentField == F.didDestroyTxt) {
        c->willDestroyScreen = true;
        c->recentField = F.willDestroyScreen;
        return dc;
    }

    if (
        c->recentField == F.willTerminate &&
        !c->didCreateTxt
    ) {
        c->willDestroyScreen = true;
        c->recentField = F.willDestroyScreen;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeWillDestroyTxt(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.willTerminate &&
        c->didCreateTxt
    ) {
        c->willDestroyTxt = true;
        c->recentField = F.willDestroyTxt;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

DialectContext* shouldChangeWillTerminate(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didCreateScreen &&
        !c->didCreateScreen
    ) {
        c->willTerminate = true;
        c->recentField = F.willTerminate;
        return dc;
    }

    if (
        c->recentField == F.didCreateTxt &&
        !c->didCreateTxt
    ) {
        c->willTerminate = true;
        c->recentField = F.willTerminate;
        return dc;
    }

    if (c->recentField == F.didReadInput) {
        c->willTerminate = true;
        c->recentField = F.willTerminate;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

// Component
typedef struct {
    DialectController* ctrl;
} HCComponent;

HCComponent* hcComponent(void) {
    static HCComponent cmp;
    return &cmp;
}

void hcSet(
    int field,
    DialectValue value
) {
    var ctrl = hcComponent()->ctrl;
    dialectControllerSet(ctrl, field, value);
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

void hcWillCreateScreen(DialectContext* dc) {
    (void)dc;
    var screen = initCDKScreen(NULL);
    hcVM()->screen = screen;
    hcSet(F.didCreateScreen, dialectValueBool(screen != NULL));
}

void hcWillCreateTxt(DialectContext* dc) {
    (void)dc;
    var vm = hcVM();
    const char* message[] = {"</B>Hello, World!<!B>"};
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
    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    dialectControllerRegisterFunction(ctrl, shouldChangeError);
    dialectControllerRegisterFunction(ctrl, shouldChangeIsRunning);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateScreen);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyScreen);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillTerminate);
    // Debug print
    dialectControllerRegisterCallback(ctrl, hcLogStateChanges);

    // Oneliners
    const DialectOneliner oneliners[] = {
        {F.error, hcReportError},
        {F.willCreateScreen, hcWillCreateScreen},
        {F.willCreateTxt, hcWillCreateTxt},
        {F.willDestroyScreen, hcWillDestroyScreen},
        {F.willDestroyTxt, hcWillDestroyTxt},
    };
    dialectRegisterOneliners(ctrl, oneliners, sizeof(oneliners) / sizeof(oneliners[0]));

    dialectControllerSet(ctrl, F.didSetup, dialectValueBool(true));

    if (c->isRunning) {
        var vm = hcVM();
        curs_set(0);
        set_escdelay(50);
        refreshCDKScreen(vm->screen);
        do {
            int key = getchCDKObject(ObjOf(vm->label), NULL);
            hcSet(F.inputKey, dialectValueInt(key));
        } while (c->isRunning);
        hcSet(F.didReadInput, dialectValueBool(c->inputKey != ERR));
    }

    int status = c->didReadInput ? EXIT_SUCCESS : EXIT_FAILURE;

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return status;
}
