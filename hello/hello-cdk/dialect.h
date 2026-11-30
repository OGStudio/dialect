#ifndef DIALECT_H
#define DIALECT_H

#include <DialectContext.h>

extern const struct HCFields {
    DialectFieldName didCreateScr;
    DialectFieldName didCreateTxt;
    DialectFieldName didDestroyScr;
    DialectFieldName didLaunch;
    DialectFieldName didSetup;
    DialectFieldName willCreateScr;
    DialectFieldName willCreateTxt;
    DialectFieldName willDestroyScr;
    DialectFieldName willTerminate;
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

    DialectFieldName recentField;
} HCContext;

// Forward declarations of "methods"

DialectContext* hcContextCopy(const DialectContext* dc);
HCContext* hcContextCreate(void);
void hcContextDestroy(HCContext* c);
void hcContextDestroyBase(DialectContext* dc);
DialectValue hcContextField(
    const DialectContext* dc,
    const DialectFieldName name
);
const char* hcContextRecentField(const DialectContext* dc);
void hcContextSetField(
    DialectContext* dc,
    const DialectFieldName name,
    DialectValue value
);
void hcContextSetRecentField(
    DialectContext* dc,
    const DialectFieldName name
);

#if defined(DIALECT_IMPLEMENTATION)

const struct HCFields F = {
    .didCreateScr = "didCreateScr",
    .didCreateTxt = "didCreateTxt",
    .didDestroyScr = "didDestroyScr",
    .didLaunch = "didLaunch",
    .didSetup = "didSetup",
    .willCreateScr = "willCreateScr",
    .willCreateTxt = "willCreateTxt",
    .willDestroyScr = "willDestroyScr",
    .willTerminate = "willTerminate",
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
    const DialectFieldName name
) {
    var c = (const HCContext*)dc;

    if (strcmp(name, F.didCreateScr) == 0) {
        return dialectValueBool(c->didCreateScr);
    }
    else if (strcmp(name, F.didCreateTxt) == 0) {
        return dialectValueBool(c->didCreateTxt);
    }
    else if (strcmp(name, F.didDestroyScr) == 0) {
        return dialectValueBool(c->didDestroyScr);
    }
    else if (strcmp(name, F.didLaunch) == 0) {
        return dialectValueBool(c->didLaunch);
    }
    else if (strcmp(name, F.didSetup) == 0) {
        return dialectValueBool(c->didSetup);
    }
    else if (strcmp(name, F.willCreateScr) == 0) {
        return dialectValueBool(c->willCreateScr);
    }
    else if (strcmp(name, F.willCreateTxt) == 0) {
        return dialectValueBool(c->willCreateTxt);
    }
    else if (strcmp(name, F.willDestroyScr) == 0) {
        return dialectValueBool(c->willDestroyScr);
    }
    else if (strcmp(name, F.willTerminate) == 0) {
        return dialectValueBool(c->willTerminate);
    }

    return dialectValueString("unknown-field-name");
}

const char* hcContextRecentField(const DialectContext* dc) {
    return ((const HCContext*)dc)->recentField;
}

void hcContextSetField(
    DialectContext* dc,
    const DialectFieldName name,
    DialectValue value
) {
    var c = (HCContext*)dc;

    if (strcmp(name, F.didCreateScr) == 0) {
        c->didCreateScr = value.as.boolean;
    }
    else if (strcmp(name, F.didCreateTxt) == 0) {
        c->didCreateTxt = value.as.boolean;
    }
    else if (strcmp(name, F.didDestroyScr) == 0) {
        c->didDestroyScr = value.as.boolean;
    }
    else if (strcmp(name, F.didLaunch) == 0) {
        c->didLaunch = value.as.boolean;
    }
    else if (strcmp(name, F.didSetup) == 0) {
        c->didSetup = value.as.boolean;
    }
    else if (strcmp(name, F.willCreateScr) == 0) {
        c->willCreateScr = value.as.boolean;
    }
    else if (strcmp(name, F.willCreateTxt) == 0) {
        c->willCreateTxt = value.as.boolean;
    }
    else if (strcmp(name, F.willDestroyScr) == 0) {
        c->willDestroyScr = value.as.boolean;
    }
    else if (strcmp(name, F.willTerminate) == 0) {
        c->willTerminate = value.as.boolean;
    }
}

void hcContextSetRecentField(
    DialectContext* dc,
    const DialectFieldName name
) {
    dialectFieldNameAssign(((HCContext*)dc)->recentField, name);
}

#endif // DIALECT_IMPLEMENTATION

#endif // DIALECT_H
