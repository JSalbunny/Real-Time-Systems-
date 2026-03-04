#include <stdio.h>
#include "../EEPROM_Handler/EEPROM_Handler.h"
#include "../LCD/lcd.h"


typedef enum {
    S_initial,
    S_clock_h,
    S_clock_m,
    S_clock_alarm,
    S_clock_alarm_h,
    S_clock_alarm_m,
    S_clock_alarm_s,
    S_Temperature,
    S_Temperature_thres,
    S_Luminosity,
    S_Luminosity_thres,
    S_Alarm,
    S_final
} States;

typedef enum{
    S1_Event,
    S2_Event
} Events;

typedef struct {
    struct configuration *conf;
    volatile uint8_t* h;
    volatile uint8_t* m;
    States current_state;
} Conf_state_machine;


void initialize_state_machine(Conf_state_machine* state_machine,
                              struct configuration *conf,
                              volatile uint8_t* h, volatile uint8_t* m);
void transition(Conf_state_machine* machine, Events event);
