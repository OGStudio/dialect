#ifndef DIALECT_H
#define DIALECT_H

#include <DialectContext.h>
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
    int didReadInput;
    int didSetup;
    int error;
    int inputKey;
    int isRunning;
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
    bool didReadInput;
    bool didSetup;
    char* error;
    int inputKey;
    bool isRunning;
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
    .didReadInput = 6,
    .didSetup = 7,
    .error = 8,
    .inputKey = 9,
    .isRunning = 10,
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
    if (field == F.didReadInput) {
        return "didReadInput";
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
    else if (field == F.didReadInput) {
        return dialectValueBool(c->didReadInput);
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
    else if (field == F.didReadInput) {
        c->didReadInput = value.as.boolean;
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

#endif // DIALECT_IMPLEMENTATION

#endif // DIALECT_H
