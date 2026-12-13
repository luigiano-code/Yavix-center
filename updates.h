#ifndef UPDATES_H
#define UPDATES_H

#define MAX_UPDATES 500

extern char updates[MAX_UPDATES][512];
extern int updates_count;

void check_updates(void);

#endif
