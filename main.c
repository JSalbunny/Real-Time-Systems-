/**
  Generated Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This is the main file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  Description:
    This header file provides implementations for driver APIs for all modules selected in the GUI.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.81.8
        Device            :  PIC16F18875
        Driver Version    :  2.00
*/

/*
    (c) 2018 Microchip Technology Inc. and its subsidiaries. 
    
    Subject to your compliance with these terms, you may use Microchip software and any 
    derivatives exclusively with Microchip products. It is your responsibility to comply with third party 
    license terms applicable to your use of third party software (including open source software) that 
    may accompany Microchip software.
    
    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER 
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY 
    IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS 
    FOR A PARTICULAR PURPOSE.
    
    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP 
    HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO 
    THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL 
    CLAIMS IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT 
    OF FEES, IF ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS 
    SOFTWARE.
*/

#include <stdio.h>
#include "mcc_generated_files/mcc.h"
#include "I2C/i2c.h"
#include "LCD/lcd.h"
#include "EEPROM_Handler/EEPROM_Handler.h"
#include "Operations/operations.h"
#include "Conf_FSM/conf_fsm.h"

/*
                         Main application
 */

volatile uint8_t hours, minutes, seconds = 0;
volatile uint8_t sensor_counter = 0,
                 read_sensors   = 0;
volatile uint8_t pwm_generated = 0, tala_counter = 6, clear_alarms = 0;
volatile uint8_t configuration_mode = 0, event = 0;
volatile uint8_t button_state = 0;
volatile uint8_t debouncer_counter = 0;
volatile uint8_t debouncer_counter_s2 = 0;
volatile uint8_t record_mode = 0;


struct configuration current_config;

void internal_clock_handler(void);
void s1_button_handler(void);
void s2_button_handler(void);

void main(void)
{
    struct record record1;
    struct record record2;
    struct record record3;
    struct record record4;
    uint8_t index1 = 0;
    uint8_t index2 = 1;
    uint8_t index3 = 2;
    uint8_t index4 = 3;
    uint8_t current_records_lcd = 0;
    uint8_t lum_result = 0;
    unsigned char temp_result = 0;
    uint8_t alarms = 0;
    Conf_state_machine conf_machine;
    
    SYSTEM_Initialize();
    OpenI2C();
    LCDinit();
    PWM6_LoadDutyValue(0);
    
    if(check_configuration() == 0){
        write_configuration(&standard_conf);
        current_config = standard_conf;
    }
    else{
        current_config = get_config();
    }
    hours = current_config.CLKH;
    minutes = current_config.CLKM;
    
    uint8_t memory_records_index = get_number_records();
    uint8_t current_total_records = get_total_records();
    struct record last_record = get_last_record(&memory_records_index,
                                                &current_total_records);
    initialize_state_machine(&conf_machine, &current_config, &hours, &minutes);
    initialize_lcd(&current_config);
    

    // When using interrupts, you need to set the Global and Peripheral Interrupt Enable bits
    // Use the following macros to:

    // Enable the Global Interrupts
    INTERRUPT_GlobalInterruptEnable();

    // Enable the Peripheral Interrupts
    INTERRUPT_PeripheralInterruptEnable();

    // Disable the Global Interrupts
    //INTERRUPT_GlobalInterruptDisable();

    // Disable the Peripheral Interrupts
    //INTERRUPT_PeripheralInterruptDisable();
    
    
    TMR1_SetInterruptHandler(internal_clock_handler);
    INT_SetInterruptHandler(s1_button_handler);
    IOCCF5_SetInterruptHandler(s2_button_handler);
    while (1)
    {
        
        if(configuration_mode){
            if(event == 1){
               event = 0;
               EXT_INT_InterruptDisable();
               __delay_ms(100);
               transition(&conf_machine, S1_Event);
               EXT_INT_InterruptEnable();
               debouncer_counter = 0;
            }
            else if(event == 2){
                event = 0;
                PIE0bits.IOCIE = 0;
                __delay_ms(100);
                transition(&conf_machine, S2_Event);
                PIE0bits.IOCIE = 1;
                debouncer_counter_s2 = 0;
            }
            if(conf_machine.current_state == S_final){
                conf_machine.current_state = S_initial;
                calculate_replace_checksum(conf_machine.conf);
                write_configuration(conf_machine.conf);
                hours = current_config.CLKH;
                minutes = current_config.CLKM;
                seconds = 0;
                initialize_lcd(&current_config);
                configuration_mode = 0;
            }
            SLEEP();
        }
        else if(record_mode){
            record_mode = 0;
            PIE0bits.IOCIE = 0;
            if(current_total_records != 0){
                switch(current_total_records){
                    case 1:
                        record1 = get_last_record(&index1, &current_total_records);
                        display_record(&record1);
                        __delay_ms(1000);
                        break;
                    case 2:
                        record1 = get_last_record(&index1, &current_total_records);
                        record2 = get_last_record(&index2, &current_total_records);
                        display_records(&record1, &record2);
                        __delay_ms(1000);
                        break;
                    case 3:
                        record1 = get_last_record(&index1, &current_total_records);
                        record2 = get_last_record(&index2, &current_total_records);
                        display_records(&record1, &record2);
                        __delay_ms(1000);
                        record3 = get_last_record(&index3, &current_total_records);
                        display_record(&record3);
                        __delay_ms(1000);
                        break;
                    case 4:
                        record1 = get_last_record(&index1, &current_total_records);
                        record2 = get_last_record(&index2, &current_total_records);
                        display_records(&record1, &record2);
                        __delay_ms(1000);
                        record3 = get_last_record(&index3, &current_total_records);
                        record4 = get_last_record(&index4, &current_total_records);
                        display_records(&record3, &record4);
                        __delay_ms(1000);
                        break;
                }
            }
            PIE0bits.IOCIE = 1;
            debouncer_counter_s2 = 0;
            initialize_lcd(&current_config);
        }
        else{
            if(current_config.ALAF &&
                hours == current_config.ALAH &&
                minutes == current_config.ALAM &&
                seconds == current_config.ALAS){
                    lcd_alarm_clock();
                    generate_alarm(&pwm_generated, &tala_counter);   
            }
        
            write_clock(&hours,&minutes,&seconds);
            if(clear_alarms){
                EXT_INT_InterruptDisable();
                clear_alarms = 0;
                lcd_clear_alarms();
                EXT_INT_InterruptEnable();
                debouncer_counter = 0;
            }
            if(read_sensors){
                read_sensors = 0;
                temp_result = read_TC74();
                lum_result = read_lum_sensor();
                lcd_write_sensor_data(&temp_result, &lum_result);
                alarms = sensor_alarm_leds(&temp_result, &lum_result, &current_config);
                if(current_config.ALAF && alarms != 0){
                    write_alarms_lcd(&alarms);
                    generate_alarm(&pwm_generated, &tala_counter);
                }
                if(temp_result != last_record.temperature || lum_result != last_record.luminosity){
                    INTERRUPT_GlobalInterruptDisable();
                    uint8_t hours_record = hours;
                    uint8_t minutes_record = minutes;
                    uint8_t seconds_record = seconds;
                    INTERRUPT_GlobalInterruptEnable();
                    if(memory_records_index == current_config.NREC){
                        memory_records_index = 0;
                    }
                    if(current_total_records < current_config.NREC){
                        current_total_records++;
                    }
                    struct record temp_rec = {hours_record,
                                              minutes_record,
                                              seconds_record,
                                              temp_result,
                                              lum_result}; 
                    write_record(&temp_rec, &memory_records_index);
                    memory_records_index++;
                    write_number_records(&memory_records_index);
                    write_total_records(&current_total_records);
                    last_record.hours = temp_rec.hours;
                    last_record.minutes = temp_rec.minutes;
                    last_record.seconds = temp_rec.seconds;
                    last_record.temperature = temp_rec.temperature;
                    last_record.luminosity = temp_rec.luminosity;
                }
                
            }
            if(!pwm_generated  && tala_counter >= 6) 
                SLEEP();
            }
        }
}


void internal_clock_handler(void){
    IO_RA7_Toggle();
    if(++tala_counter == current_config.TALA){
            tala_counter = 0;
            PWM6_LoadDutyValue(0);
    }
    
    if(++sensor_counter % current_config.PMON == 0){
        sensor_counter = 0;
        read_sensors = 1;
    }
    
    if(++seconds == 60){
        seconds = 0;
        if (++minutes == 60){
            minutes = 0;
            if(++hours == 24){
                hours = 0;
            }
        }
    }
}

void s1_button_handler(void){
    if(!debouncer_counter){
     if(pwm_generated){
            pwm_generated = 0;
            clear_alarms = 1;
        }
        else {
            if(!configuration_mode)
                configuration_mode = 1;
            event = 1;
        }
     debouncer_counter = 1;
    }
}

void s2_button_handler(void){
    if(!debouncer_counter_s2){
        if(configuration_mode){
            event = 2;
        }
        else{
            record_mode = 1;
        }
        debouncer_counter_s2 = 1;
    }
}

/**
 End of File
*/