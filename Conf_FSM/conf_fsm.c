#include "conf_fsm.h"
#include "../mcc_generated_files/device_config.h"
#include <xc.h>

void init_conf_mode(Conf_state_machine* machine){
    char buff[17];
    LCDcmd(0x80);
    while(LCDbusy());
    machine->conf->CLKH = *(machine->h);
    machine->conf->CLKM = *(machine->m);
    sprintf(buff, "%02d:%02d:%02d", machine->conf->CLKH, machine->conf->CLKM, 0);
    LCDstr(buff);
    while(LCDbusy());
    LCDpos(0, 11);
    char alarm = machine->conf->ALAF == 0 ? 'a' : 'A'; 
    sprintf(buff, "CTL %c", alarm);
    LCDstr(buff);
    while(LCDbusy());
    LCDcmd(0xc0);
    while(LCDbusy());
    sprintf(buff, "%02dC", machine->conf->ALAT);
    LCDstr(buff);
    while(LCDbusy());
    LCDpos(1, 14);
    sprintf(buff, "L%01d", machine->conf->ALAL);
    LCDstr(buff); 
    while(LCDbusy());
    LCDcmd(0x80);
    while(LCDbusy());
    LCDcmd(0x0F);
    while(LCDbusy());
    LCDcmd(0x14);
    while(LCDbusy());
}

void initialize_state_machine(Conf_state_machine* state_machine, 
                              struct configuration *conf,
                              volatile uint8_t* h, volatile uint8_t* m){
    state_machine->current_state = S_initial;
    state_machine->h = h;
    state_machine->m = m;
    state_machine->conf = conf;
}

void transition(Conf_state_machine* machine, Events event){
    char buff[17];
    switch(machine->current_state){
        case S_initial:
            if(event == S1_Event){
                init_conf_mode(machine);
                machine->current_state = S_clock_h;
            }
            break;
        case S_clock_h:
            if(event == S1_Event){
                LCDpos(0, 4);
                while(LCDbusy());
                machine->current_state = S_clock_m;
            }
            else if(event == S2_Event){
                if(++machine->conf->CLKH == 24){
                    machine->conf->CLKH = 0;
                }
                LCDpos(0,0);
                sprintf(buff, "%02d", machine->conf->CLKH);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,1);
            }
            break;
        case S_clock_m:
            if(event == S1_Event){
                LCDpos(0,11);
                while(LCDbusy());
                machine->current_state = S_clock_alarm;
            }
            else if(event == S2_Event){
                if(++machine->conf->CLKM == 60){
                    machine->conf->CLKM = 0;
                }
                    LCDpos(0,3);
                    sprintf(buff, "%02d", machine->conf->CLKM);
                    LCDstr(buff);
                    while(LCDbusy());
                    LCDpos(0,4);
            }
            break;
        case S_clock_alarm:
            if(event == S1_Event){
                LCDpos(0,12);
                while(LCDbusy());
                machine->current_state = S_Temperature;
            }
            else if(event == S2_Event){
                LCDpos(0,0);
                sprintf(buff, "%02d:%02d:%02d", machine->conf->ALAH,
                                                machine->conf->ALAM,
                                                machine->conf->ALAS);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,1);
                machine->current_state = S_clock_alarm_h;
            }
            break;
        case S_clock_alarm_h:
            if(event == S1_Event){
                LCDpos(0,4);
                while(LCDbusy());
                machine->current_state = S_clock_alarm_m;
            }
            else if(event == S2_Event){
                if(++machine->conf->ALAH == 24){
                    machine->conf->ALAH = 0;
                }
                LCDpos(0,0);
                sprintf(buff, "%02d", machine->conf->ALAH);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,1);
            }
            break;
        case S_clock_alarm_m:
            if(event == S1_Event){
                LCDpos(0,7);
                while(LCDbusy());
                machine->current_state = S_clock_alarm_s;
            }
            else if(event == S2_Event){
                if(++machine->conf->ALAM == 60){
                    machine->conf->ALAM = 0;
                }
                LCDpos(0,3);
                sprintf(buff, "%02d", machine->conf->ALAM);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,4);
            }
            break;
        case S_clock_alarm_s:
            if(event == S1_Event){
                LCDpos(0,0);
                sprintf(buff, "%02d:%02d:%02d", 
                                              machine->conf->CLKH,
                                              machine->conf->CLKM,
                                              0);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,11);
                while(LCDbusy());
                machine->current_state = S_clock_alarm;
            }
            else if(event == S2_Event){
                if(++machine->conf->ALAS == 60){
                    machine->conf->ALAS = 0;
                }
                LCDpos(0,6);
                sprintf(buff, "%02d", machine->conf->ALAS);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(0,7);
            }
            break;
        case S_Temperature:
            if(event == S1_Event){
                LCDpos(0, 13);
                machine->current_state = S_Luminosity;
            }
            else if(event == S2_Event){
                LCDcmd(0xc0);
                while(LCDbusy());
                LCDpos(1,1);
                machine->current_state = S_Temperature_thres;
            }
            break;
        case S_Temperature_thres:
            if(event == S1_Event){
                LCDcmd(0x80);
                while(LCDbusy());
                LCDpos(0,12);
                machine->current_state = S_Temperature;
            }
            else if(event == S2_Event){
                if(++machine->conf->ALAT == 51){
                    machine->conf->ALAT = 0;
                }
                LCDpos(1,0);
                sprintf(buff, "%02d", machine->conf->ALAT);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(1,1);
            }
            break;
        case S_Luminosity:
            if (event == S1_Event){
                LCDpos(0,15);
                machine->current_state = S_Alarm;
            }
            else{
                LCDcmd(0xc0);
                while(LCDbusy());
                LCDpos(1,15);
                machine->current_state = S_Luminosity_thres;
            }
            break;
        case S_Luminosity_thres:
            if(event == S1_Event){
                LCDcmd(0x80);
                while(LCDbusy());
                LCDpos(0,13);
                machine->current_state = S_Luminosity;
            }
            else if(event == S2_Event){
                if(++machine->conf->ALAL == 4){
                    machine->conf->ALAL = 0;
                }
                sprintf(buff, "%01d", machine->conf->ALAL);
                LCDstr(buff);
                while(LCDbusy());
                LCDpos(1,15);
            }
            break;
        case S_Alarm:
            if(event == S1_Event){
                machine->current_state = S_final;
            }
            else if(event == S2_Event){
                machine->conf->ALAF = machine->conf->ALAF == 0 ? 1 : 0;
                char alarm = machine->conf->ALAF == 0 ? 'a' : 'A';
                LCDchar(alarm);
                while(LCDbusy());
                LCDpos(0,15);
            }
            break;
        case S_final:
            break;
        default:
            break;
    }
}
