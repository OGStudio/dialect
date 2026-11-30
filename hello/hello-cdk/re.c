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
    var key = dc->recentField(dc);
    var value = dc->field(dc, key);
    const char* text = 
        value.kind == D_VALUE_BOOL
        ? (value.as.boolean ? "true" : "false")
        : value.as.str;
    fprintf(
        stderr,
        "ИГР %s k/v: '%s'/'%s'\n",
        prefix,
        key,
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
        strcmp(c->recentField, F.didSetup) == 0 &&
        !c->didLaunch
    ) {
        c->didLaunch = true;
        dialectFieldNameAssign(c->recentField, F.didLaunch);
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillCreateScr(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (strcmp(c->recentField, F.didLaunch) == 0) {
        c->willCreateScr = true;
        dialectFieldNameAssign(c->recentField, F.willCreateScr);
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillCreateTxt(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        strcmp(c->recentField, F.didCreateScr) == 0 &&
        c->didCreateScr
    ) {
        c->willCreateTxt = true;
        dialectFieldNameAssign(c->recentField, F.willCreateTxt);
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillDestroyScr(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (strcmp(c->recentField, F.willTerminate) == 0) {
        c->willDestroyScr = true;
        dialectFieldNameAssign(c->recentField, F.willDestroyScr);
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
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
    const DialectFieldName name,
    DialectValue value
) {
    var ctrl = hcComponent()->ctrl;
    dialectControllerSet(ctrl, name, value);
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
void hcWillCreateScr(DialectContext* dc) {
    (void)dc;
    var screen = initCDKScreen(NULL);
    hcVM()->screen = screen;
    hcSet(F.didCreateScr, dialectValueBool(screen != NULL));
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

void hcWillDestroyScr(DialectContext* dc) {
    var c = (const HCContext*)dc;
    if (c->didCreateScr) {
        destroyCDKScreen(hcVM()->screen);
    }
    endCDK();
    hcSet(F.didDestroyScr, dialectValueBool(true));
}

int main(void) {
    printf("Hello, world\n");

    var c = hcContextCreate();
    var dc = (DialectContext *)c;
    hcComponent()->ctrl = dialectControllerCreate(dc);
    var ctrl = hcComponent()->ctrl;
    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateScr);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyScr);
    // Debug print
    dialectControllerRegisterCallback(ctrl, hcLogStateChanges);

    // Oneliners
    const DialectOneliner oneliners[] = {
        {"willCreateScr", hcWillCreateScr},
        {"willCreateTxt", hcWillCreateTxt},
        {"willDestroyScr", hcWillDestroyScr},
    };
    dialectRegisterOneliners(ctrl, oneliners, sizeof(oneliners) / sizeof(oneliners[0]));

    dialectControllerSet(ctrl, F.didSetup, dialectValueBool(true));

    // TODO Future main loop place

    dialectControllerSet(ctrl, F.willTerminate, dialectValueBool(true));

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return EXIT_SUCCESS;
}
