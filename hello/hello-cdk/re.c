#include <cdk.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DIALECT_CONTEXT_IMPLEMENTATION
#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include "../../core/c/DialectContext.h"
#include "../../core/c/DialectController.h"
#include "../../core/c/registerOneliners.h"

#define var __auto_type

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

// HCContext "methods" forward declaration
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

// HCContext "methods" implementation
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

    if (strcmp(name, "didCreateScr") == 0) {
        return dialectValueBool(c->didCreateScr);
    }
    else if (strcmp(name, "didCreateTxt") == 0) {
        return dialectValueBool(c->didCreateTxt);
    }
    else if (strcmp(name, "didDestroyScr") == 0) {
        return dialectValueBool(c->didDestroyScr);
    }
    else if (strcmp(name, "didLaunch") == 0) {
        return dialectValueBool(c->didLaunch);
    }
    else if (strcmp(name, "didSetup") == 0) {
        return dialectValueBool(c->didSetup);
    }
    else if (strcmp(name, "willCreateScr") == 0) {
        return dialectValueBool(c->willCreateScr);
    }
    else if (strcmp(name, "willCreateTxt") == 0) {
        return dialectValueBool(c->willCreateTxt);
    }
    else if (strcmp(name, "willDestroyScr") == 0) {
        return dialectValueBool(c->willDestroyScr);
    }
    else if (strcmp(name, "willTerminate") == 0) {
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

    if (strcmp(name, "didCreateScr") == 0) {
        c->didCreateScr = value.as.boolean;
    }
    else if (strcmp(name, "didCreateTxt") == 0) {
        c->didCreateTxt = value.as.boolean;
    }
    else if (strcmp(name, "didDestroyScr") == 0) {
        c->didDestroyScr = value.as.boolean;
    }
    else if (strcmp(name, "didLaunch") == 0) {
        c->didLaunch = value.as.boolean;
    }
    else if (strcmp(name, "didSetup") == 0) {
        c->didSetup = value.as.boolean;
    }
    else if (strcmp(name, "willCreateScr") == 0) {
        c->willCreateScr = value.as.boolean;
    }
    else if (strcmp(name, "willCreateTxt") == 0) {
        c->willCreateTxt = value.as.boolean;
    }
    else if (strcmp(name, "willDestroyScr") == 0) {
        c->willDestroyScr = value.as.boolean;
    }
    else if (strcmp(name, "willTerminate") == 0) {
        c->willTerminate = value.as.boolean;
    }
}

void hcContextSetRecentField(
    DialectContext* dc,
    const DialectFieldName name
) {
    dialectFieldNameAssign(((HCContext*)dc)->recentField, name);
}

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
        strcmp(c->recentField, "didSetup") == 0 &&
        !c->didLaunch
    ) {
        c->didLaunch = true;
        dialectFieldNameAssign(c->recentField, "didLaunch");
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillCreateScr(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (strcmp(c->recentField, "didLaunch") == 0) {
        c->willCreateScr = true;
        dialectFieldNameAssign(c->recentField, "willCreateScr");
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillCreateTxt(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        strcmp(c->recentField, "didCreateScr") == 0 &&
        c->didCreateScr
    ) {
        c->willCreateTxt = true;
        dialectFieldNameAssign(c->recentField, "willCreateTxt");
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

DialectContext* shouldChangeWillDestroyScr(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (strcmp(c->recentField, "willTerminate") == 0) {
        c->willDestroyScr = true;
        dialectFieldNameAssign(c->recentField, "willDestroyScr");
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
    DialectFieldName name,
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
    hcSet("didCreateScr", dialectValueBool(screen != NULL));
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
    hcSet("didCreateTxt", dialectValueBool(label != NULL));
}

void hcWillDestroyScr(DialectContext* dc) {
    var c = (const HCContext*)dc;
    if (c->didCreateScr) {
        destroyCDKScreen(hcVM()->screen);
    }
    endCDK();
    hcSet("didDestroyScr", dialectValueBool(true));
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

    dialectControllerSet(ctrl, "didSetup", dialectValueBool(true));

    // TODO Future main loop place

    dialectControllerSet(ctrl, "willTerminate", dialectValueBool(true));

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return EXIT_SUCCESS;
}
