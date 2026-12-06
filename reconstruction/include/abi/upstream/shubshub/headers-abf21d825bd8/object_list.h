#ifndef GUARD_OBJECT_LIST_H /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; include/object_list.h; SHA256 5caf34cfd3339b501feb0c13cfd494c0f68248e81bd3a15987fafab1d54e977e; original notices retained. */
#define GUARD_OBJECT_LIST_H

#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h"

typedef struct {
    void *value;
} ListValue;

typedef struct ListNode {
    ListValue object;
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

typedef struct ListContext {
    void *owner;
    ListNode *head;
} ListContext;

typedef u32 (*ListCallback)(ListNode *node, void *payload);

void *func_080C7B74(const ListValue *object);
void func_080C7CC0(ListContext *context, ListCallback callback, void *payload);

#endif
