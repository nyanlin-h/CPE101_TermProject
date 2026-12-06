// Parinwat Buarungsri
// 69070503483
#ifndef SIM_H
#define SIM_H
#include "interfaces_assumed.h"

typedef enum { LEARNER_GOOD, LEARNER_HARD, LEARNER_ERRATIC } LearnerType;

// fake learner on a fresh deck, doesnt touch the real deck
void sim_run(LearnerType type, int ncards, int days, const char *logpath);

#endif
