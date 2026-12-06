extern unsigned char *payload(void*);extern void update(void*);
void RemainingCore48_00068820(unsigned char *panel){if(panel[8]==4){if(payload(*(void **)(panel+16))[9]&1)return;}update(panel+132);}
