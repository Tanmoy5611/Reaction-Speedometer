#ifndef LANDER_H
#define LANDER_H

#include <stdint.h>

typedef struct {
    float distance;
    float speed;
    uint16_t fuel;
    uint8_t burst;
} LanderStatus;

extern LanderStatus lander;

void initLander(void);
void setupTimer(void);
void setupButton(void);
void updatePhysics(void);
void showParameters(void);
void logStatus(void);

#endif