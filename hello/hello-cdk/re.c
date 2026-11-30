#include <cdk.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DIALECT_CONTEXT_IMPLEMENTATION
#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include <DialectContext.h>
#include <DialectController.h>
#include <registerOneliners.h>

#define var __auto_type

#define DIALECT_IMPLEMENTATION
#include "dialect.h"

void otherLogStateChanges(
    DialectContext* dc,
    const char* prefix
) {
    int key = dc->recentField(dc);
    var value = dc->field(dc, key);
    const char* text = 
        value.kind == D_VALUE_BOOL
        ? (value.as.boolean ? "true" : "false")
        : value.as.str;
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
    if (c->recentField == F.willTerminate) {
        c->willDestroyScreen = true;
        c->recentField = F.willDestroyScreen;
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
    int inputKey;
    CDKLABEL* label;
    CDKSCREEN* screen;
} HCVM;

HCVM* hcVM(void) {
    static HCVM vm;
    return &vm;
}

// Effects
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

int main(void) {
    printf("Hello, world\n");

    var c = hcContextCreate();
    var dc = (DialectContext *)c;
    hcComponent()->ctrl = dialectControllerCreate(dc);
    var ctrl = hcComponent()->ctrl;
    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateScreen);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyScreen);
    // Debug print
    dialectControllerRegisterCallback(ctrl, hcLogStateChanges);

    // Oneliners
    const DialectOneliner oneliners[] = {
        {F.willCreateScreen, hcWillCreateScreen},
        {F.willCreateTxt, hcWillCreateTxt},
        {F.willDestroyScreen, hcWillDestroyScreen},
    };
    dialectRegisterOneliners(ctrl, oneliners, sizeof(oneliners) / sizeof(oneliners[0]));

    dialectControllerSet(ctrl, F.didSetup, dialectValueBool(true));

    // TODO Future main loop place

    dialectControllerSet(ctrl, F.willTerminate, dialectValueBool(true));

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return EXIT_SUCCESS;
}
