#ifndef DIALECT_H
#define DIALECT_H

#include <cdk.h>
#include <DialectContext.h>
#include <DialectController.h>
#include <registerOneliners.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    D_VALUE_BOOL,
    D_VALUE_INT,
    D_VALUE_STRING,
} DialectValueKind;

struct DialectValue {
    DialectValueKind kind;
    union {
        bool boolean;
        int integer;
        char* str; // owned copy when kind == D_VALUE_STRING
    } as;
};

#define DIALECT_STD_FUN_IMPLEMENTATION_BOOL
#define DIALECT_STD_FUN_IMPLEMENTATION_INT
#define DIALECT_STD_FUN_IMPLEMENTATION_STRING
#include <dialectStdFun.h>

// F declaration

extern const struct {
    int didCreateScreen;
    int didCreateTxt;
    int didDestroyScreen;
    int didDestroyTxt;
    int didLaunch;
    int didSetup;
    int error;
    int inputKey;
    int isRunning;
    int labelText;
    int willCreateScreen;
    int willCreateTxt;
    int willDestroyScreen;
    int willDestroyTxt;
    int willTerminate;
} F;

const char* dialectFString(int field);

// State

typedef struct {
    DialectContext base;

    bool didCreateScreen;
    bool didCreateTxt;
    bool didDestroyScreen;
    bool didDestroyTxt;
    bool didLaunch;
    bool didSetup;
    char* error;
    int inputKey;
    bool isRunning;
    char* labelText;
    bool willCreateScreen;
    bool willCreateTxt;
    bool willDestroyScreen;
    bool willDestroyTxt;
    bool willTerminate;

    int recentField;
} HCContext;

// Forward declarations of "methods"

DialectContext* hcContextCopy(const DialectContext* dc);
HCContext* hcContextCreate(void);
void hcContextDestroy(HCContext* c);
void hcContextDestroyBase(DialectContext* dc);
DialectValue hcContextField(
    const DialectContext* dc,
    int field
);
int hcContextRecentField(const DialectContext* dc);
void hcContextSetField(
    DialectContext* dc,
    int field,
    DialectValue value
);
void hcContextSetRecentField(
    DialectContext* dc,
    int field
);

void hcRegisterEffects(DialectController* ctrl);
void hcRegisterShoulds(DialectController* ctrl);
void hcSet(
    int field,
    DialectValue value
);

DialectContext* shouldChangeDidLaunch(DialectContext* dc);
DialectContext* shouldChangeError(DialectContext* dc);
DialectContext* shouldChangeIsRunning(DialectContext* dc);
DialectContext* shouldChangeLabelText(DialectContext* dc);
DialectContext* shouldChangeWillCreateScreen(DialectContext* dc);
DialectContext* shouldChangeWillCreateTxt(DialectContext* dc);
DialectContext* shouldChangeWillDestroyScreen(DialectContext* dc);
DialectContext* shouldChangeWillDestroyTxt(DialectContext* dc);
DialectContext* shouldChangeWillTerminate(DialectContext* dc);

#if defined(DIALECT_IMPLEMENTATION)

void dialectValueFree(DialectValue* v) {
    if (
        v != NULL &&
        v->kind == D_VALUE_STRING
    ) {
        free(v->as.str);
        v->as.str = NULL;
    }
}

// F implementation

__typeof__(F) F = {
    .didCreateScreen = 1,
    .didCreateTxt = 2,
    .didDestroyScreen = 3,
    .didDestroyTxt = 4,
    .didLaunch = 5,
    .didSetup = 6,
    .error = 7,
    .inputKey = 8,
    .isRunning = 9,
    .labelText = 10,
    .willCreateScreen = 11,
    .willCreateTxt = 12,
    .willDestroyScreen = 13,
    .willDestroyTxt = 14,
    .willTerminate = 15,
};

const char* dialectFString(int field) {
    if (field == F.didCreateScreen) {
        return "didCreateScreen";
    }
    if (field == F.didCreateTxt) {
        return "didCreateTxt";
    }
    if (field == F.didDestroyScreen) {
        return "didDestroyScreen";
    }
    if (field == F.didDestroyTxt) {
        return "didDestroyTxt";
    }
    if (field == F.didLaunch) {
        return "didLaunch";
    }
    if (field == F.didSetup) {
        return "didSetup";
    }
    if (field == F.error) {
        return "error";
    }
    if (field == F.inputKey) {
        return "inputKey";
    }
    if (field == F.isRunning) {
        return "isRunning";
    }
    if (field == F.labelText) {
        return "labelText";
    }
    if (field == F.willCreateScreen) {
        return "willCreateScreen";
    }
    if (field == F.willCreateTxt) {
        return "willCreateTxt";
    }
    if (field == F.willDestroyScreen) {
        return "willDestroyScreen";
    }
    if (field == F.willDestroyTxt) {
        return "willDestroyTxt";
    }
    if (field == F.willTerminate) {
        return "willTerminate";
    }
    if (field == DIALECT_CONTEXT_RECENT_FIELD_NONE) {
        return "none";
    }

    return "unknown-field-name";
}

// Implementation of "methods"

DialectContext* hcContextCopy(const DialectContext* dc) {
    var orig = (const HCContext*)dc;
    var copy = hcContextCreate();
    *copy = *orig;
    copy->didLaunch = orig->didLaunch;
    copy->didSetup = orig->didSetup;
    copy->error = orig->error != NULL ? strdup(orig->error) : NULL;
    copy->labelText = orig->labelText != NULL ? strdup(orig->labelText) : NULL;
    return (DialectContext *)copy;
}

HCContext* hcContextCreate(void) {
    var inst = (HCContext*)malloc(sizeof(HCContext));
    if (inst == NULL) {
        abort();
    }

    *inst = (HCContext){
        .base = {
            .copy = hcContextCopy,
            .destroy = hcContextDestroyBase,
            .field = hcContextField,
            .recentField = hcContextRecentField,
            .setField = hcContextSetField,
            .setRecentField = hcContextSetRecentField,
        },
        .recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE,
    };

    return inst;
}

void hcContextDestroy(HCContext* c) {
    free(c->error);
    free(c->labelText);
    free(c);
}

void hcContextDestroyBase(DialectContext* dc) {
    hcContextDestroy((HCContext*)dc);
}

DialectValue hcContextField(
    const DialectContext* dc,
    int field
) {
    var c = (const HCContext*)dc;

    if (field == F.didCreateScreen) {
        return dialectValueBool(c->didCreateScreen);
    }
    else if (field == F.didCreateTxt) {
        return dialectValueBool(c->didCreateTxt);
    }
    else if (field == F.didDestroyScreen) {
        return dialectValueBool(c->didDestroyScreen);
    }
    else if (field == F.didDestroyTxt) {
        return dialectValueBool(c->didDestroyTxt);
    }
    else if (field == F.didLaunch) {
        return dialectValueBool(c->didLaunch);
    }
    else if (field == F.didSetup) {
        return dialectValueBool(c->didSetup);
    }
    else if (field == F.error) {
        return dialectValueString(c->error);
    }
    else if (field == F.inputKey) {
        return dialectValueInt(c->inputKey);
    }
    else if (field == F.isRunning) {
        return dialectValueBool(c->isRunning);
    }
    else if (field == F.labelText) {
        return dialectValueString(c->labelText);
    }
    else if (field == F.willCreateScreen) {
        return dialectValueBool(c->willCreateScreen);
    }
    else if (field == F.willCreateTxt) {
        return dialectValueBool(c->willCreateTxt);
    }
    else if (field == F.willDestroyScreen) {
        return dialectValueBool(c->willDestroyScreen);
    }
    else if (field == F.willDestroyTxt) {
        return dialectValueBool(c->willDestroyTxt);
    }
    else if (field == F.willTerminate) {
        return dialectValueBool(c->willTerminate);
    }

    return dialectValueString("unknown-field-name");
}

int hcContextRecentField(const DialectContext* dc) {
    return ((const HCContext*)dc)->recentField;
}

void hcContextSetField(
    DialectContext* dc,
    int field,
    DialectValue value
) {
    var c = (HCContext*)dc;

    if (field == F.didCreateScreen) {
        c->didCreateScreen = value.as.boolean;
    }
    else if (field == F.didCreateTxt) {
        c->didCreateTxt = value.as.boolean;
    }
    else if (field == F.didDestroyScreen) {
        c->didDestroyScreen = value.as.boolean;
    }
    else if (field == F.didDestroyTxt) {
        c->didDestroyTxt = value.as.boolean;
    }
    else if (field == F.didLaunch) {
        c->didLaunch = value.as.boolean;
    }
    else if (field == F.didSetup) {
        c->didSetup = value.as.boolean;
    }
    else if (field == F.error) {
        var error = value.as.str != NULL ? strdup(value.as.str) : NULL;
        free(c->error);
        c->error = error;
    }
    else if (field == F.inputKey) {
        c->inputKey = value.as.integer;
    }
    else if (field == F.isRunning) {
        c->isRunning = value.as.boolean;
    }
    else if (field == F.labelText) {
        var text = value.as.str != NULL ? strdup(value.as.str) : NULL;
        free(c->labelText);
        c->labelText = text;
    }
    else if (field == F.willCreateScreen) {
        c->willCreateScreen = value.as.boolean;
    }
    else if (field == F.willCreateTxt) {
        c->willCreateTxt = value.as.boolean;
    }
    else if (field == F.willDestroyScreen) {
        c->willDestroyScreen = value.as.boolean;
    }
    else if (field == F.willDestroyTxt) {
        c->willDestroyTxt = value.as.boolean;
    }
    else if (field == F.willTerminate) {
        c->willTerminate = value.as.boolean;
    }
}

void hcContextSetRecentField(
    DialectContext* dc,
    int field
) {
    ((HCContext*)dc)->recentField = field;
}

void hcSet(
    int field,
    DialectValue value
) {
    var ctrl = hcComponent()->ctrl;
    dialectControllerSet(ctrl, field, value);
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
        c->inputKey != KEY_ESC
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

DialectContext* shouldChangeLabelText(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        c->recentField == F.didCreateTxt &&
        c->didCreateTxt
    ) {
        free(c->labelText);
        c->labelText = strdup("<C></B>Hello, World!<!B>");
        c->recentField = F.labelText;
        return dc;
    }

    if (
        c->recentField == F.inputKey &&
        c->isRunning &&
        c->inputKey != KEY_ESC &&
        c->inputKey != ERR &&
        strstr(c->labelText, "Press ESC to quit") == NULL
    ) {
        free(c->labelText);
        c->labelText = strdup("<C>Press ESC to quit");
        c->recentField = F.labelText;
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

    if (
        c->recentField == F.isRunning &&
        !c->isRunning
    ) {
        c->willTerminate = true;
        c->recentField = F.willTerminate;
        return dc;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return dc;
}

void hcRegisterEffects(DialectController* ctrl) {
    const DialectOneliner oneliners[] = {
        {F.error, hcReportError},
        {F.labelText, hcResetLabelText},
        {F.willCreateScreen, hcWillCreateScreen},
        {F.willCreateTxt, hcWillCreateTxt},
        {F.willDestroyScreen, hcWillDestroyScreen},
        {F.willDestroyTxt, hcWillDestroyTxt},
    };
    dialectRegisterOneliners(ctrl, oneliners, sizeof(oneliners) / sizeof(oneliners[0]));
}

void hcRegisterShoulds(DialectController* ctrl) {
    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    dialectControllerRegisterFunction(ctrl, shouldChangeError);
    dialectControllerRegisterFunction(ctrl, shouldChangeIsRunning);
    dialectControllerRegisterFunction(ctrl, shouldChangeLabelText);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateScreen);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillCreateTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyScreen);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillDestroyTxt);
    dialectControllerRegisterFunction(ctrl, shouldChangeWillTerminate);
}

#endif // DIALECT_IMPLEMENTATION

#endif // DIALECT_H
