/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080998CC.c
 * Original SHA-256: a0fa7d7e30e3bc0174b7850e2348ce872120468818a85396a13288d391e807b2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* Target: 28 bytes at 080998CC. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Tree Tree;
typedef struct Node Node;
typedef int (*VisitFunction)(u32, u32);

typedef struct {
    u8 unknown_00[24];
    Tree *tree;
} Owner;

typedef struct {
    VisitFunction visit;
    u32 argument;
} VisitContext;

extern int func_0809AC00(Node *, const VisitContext *);
extern void func_080C7D18(Tree *, int (*)(Node *, const VisitContext *),
                          const VisitContext *);

void func_080998CC(Owner *owner, u32 argument, VisitFunction visit)
{
    VisitContext context;

    context.visit = visit;
    context.argument = argument;
    func_080C7D18(owner->tree, func_0809AC00, &context);
}
