#ifndef HELLO_CDK_DIALECT_H
#define HELLO_CDK_DIALECT_H

struct DialectContext DialectContext;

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

#endif // HELLO_CDK_DIALECT_H
