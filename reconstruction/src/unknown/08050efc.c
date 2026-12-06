struct MenuEntryContext {unsigned char observed[152];unsigned char state;};
extern void InitializeEntryText(void *);
extern void InitializeEntryRows(void *);

void EnterMenuContentStateTwo(struct MenuEntryContext *ctx) {
 ctx->state=2;
 InitializeEntryText(ctx);
 InitializeEntryRows(ctx);
}
