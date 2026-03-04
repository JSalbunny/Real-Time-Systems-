/* 
 * File:   operations.h
 * Author: Francisco Quinteiro
 *
 * Created on December 8, 2023, 6:54 PM
 */

#ifndef OPERATIONS_H
#define	OPERATIONS_H

#include "../I2C/i2c.h"
#include "../LCD/lcd.h"
#include <stdio.h>
#include "../EEPROM_Handler/EEPROM_Handler.h"
#include "../mcc_generated_files/adcc.h"
#include "../mcc_generated_files/pin_manager.h"
#include "../mcc_generated_files/pwm6.h"

char hours_buffer[16];
char operations_buffer[16];

void initialize_lcd(struct configuration * conf);
unsigned char read_TC74();
uint8_t read_lum_sensor();
void lcd_write_sensor_data(unsigned char* temp, uint8_t* lum_result);
void write_clock(volatile uint8_t* hours,volatile uint8_t* minutes,volatile uint8_t* seconds);
uint8_t sensor_alarm_leds(uint8_t* temp, uint8_t* lum, struct configuration* conf);
void write_alarms_lcd(uint8_t* alarm);
void lcd_clear_alarms(void);
void lcd_alarm_clock(void);
void display_record(struct record* record1);
void display_records(struct record* record1, struct record* record2);
void generate_alarm(volatile uint8_t* pwm_generated, volatile uint8_t* tala_counter);

#endif	/* OPERATIONS_H */

