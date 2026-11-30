#ifndef DIALECT_H
#define DIALECT_H

#include <DialectContext.h>

// F declaration

extern const struct {
    int didCreateScreen;
    int didCreateTxt;
    int didDestroyScreen;
    int didLaunch;
    int didSetup;
    int willCreateScreen;
    int willCreateTxt;
    int willDestroyScreen;
    int willTerminate;
} F;

const char* dialectFString(int field);

// State

typedef struct {
    DialectContext base;

    bool didCreateScreen;
    bool didCreateTxt;
    bool didDestroyScreen;
    bool didLaunch;
    bool didSetup;
    bool willCreateScreen;
    bool willCreateTxt;
    bool willDestroyScreen;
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

// F implementation

__typeof__(F) F = {
    .didCreateScreen = 1,
    .didCreateTxt = 2,
    .didDestroyScreen = 3,
    .didLaunch = 4,
    .didSetup = 5,
    .willCreateScreen = 6,
    .willCreateTxt = 7,
    .willDestroyScreen = 8,
    .willTerminate = 9,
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
    if (field == F.didLaunch) {
        return "didLaunch";
    }
    if (field == F.didSetup) {
        return "didSetup";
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
    else if (field == F.didLaunch) {
        return dialectValueBool(c->didLaunch);
    }
    else if (field == F.didSetup) {
        return dialectValueBool(c->didSetup);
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
    else if (field == F.didLaunch) {
        c->didLaunch = value.as.boolean;
    }
    else if (field == F.didSetup) {
        c->didSetup = value.as.boolean;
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
