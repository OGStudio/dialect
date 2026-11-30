#ifndef DIALECT_H
#define DIALECT_H

#include <DialectContext.h>

extern const struct {
    int didCreateScr;
    int didCreateTxt;
    int didDestroyScr;
    int didLaunch;
    int didSetup;
    int willCreateScr;
    int willCreateTxt;
    int willDestroyScr;
    int willTerminate;
} F;

// State

typedef struct {
    DialectContext base;

    bool didCreateScr;
    bool didCreateTxt;
    bool didDestroyScr;
    bool didLaunch;
    bool didSetup;
    bool willCreateScr;
    bool willCreateTxt;
    bool willDestroyScr;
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

__typeof__(F) F = {
    .didCreateScr = 1,
    .didCreateTxt = 2,
    .didDestroyScr = 3,
    .didLaunch = 4,
    .didSetup = 5,
    .willCreateScr = 6,
    .willCreateTxt = 7,
    .willDestroyScr = 8,
    .willTerminate = 9,
};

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

    if (field == F.didCreateScr) {
        return dialectValueBool(c->didCreateScr);
    }
    else if (field == F.didCreateTxt) {
        return dialectValueBool(c->didCreateTxt);
    }
    else if (field == F.didDestroyScr) {
        return dialectValueBool(c->didDestroyScr);
    }
    else if (field == F.didLaunch) {
        return dialectValueBool(c->didLaunch);
    }
    else if (field == F.didSetup) {
        return dialectValueBool(c->didSetup);
    }
    else if (field == F.willCreateScr) {
        return dialectValueBool(c->willCreateScr);
    }
    else if (field == F.willCreateTxt) {
        return dialectValueBool(c->willCreateTxt);
    }
    else if (field == F.willDestroyScr) {
        return dialectValueBool(c->willDestroyScr);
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

    if (field == F.didCreateScr) {
        c->didCreateScr = value.as.boolean;
    }
    else if (field == F.didCreateTxt) {
        c->didCreateTxt = value.as.boolean;
    }
    else if (field == F.didDestroyScr) {
        c->didDestroyScr = value.as.boolean;
    }
    else if (field == F.didLaunch) {
        c->didLaunch = value.as.boolean;
    }
    else if (field == F.didSetup) {
        c->didSetup = value.as.boolean;
    }
    else if (field == F.willCreateScr) {
        c->willCreateScr = value.as.boolean;
    }
    else if (field == F.willCreateTxt) {
        c->willCreateTxt = value.as.boolean;
    }
    else if (field == F.willDestroyScr) {
        c->willDestroyScr = value.as.boolean;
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
