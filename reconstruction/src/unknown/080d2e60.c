typedef unsigned int u32;
extern void PopulateEligibleMissionQueue(u32 refresh);


/* The original entry explicitly requests progress/offer/queue refresh first. */
void RefreshEligibleMissionQueue(void)
{
    PopulateEligibleMissionQueue(1);
}
