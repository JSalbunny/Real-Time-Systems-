/* 
 * File:   EEPROM_handler.h
 * Author: Francisco Quinteiro
 *
 * Created on November 26, 2023, 9:28 PM
 */

#ifndef EEPROM_HANDLER_H
#define	EEPROM_HANDLER_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "../mcc_generated_files/memory.h"
    
#define START_ADDR 0x7000
#define RECORD_ADDR 0x700F
#define END_ADDR 0x70FF
    
struct configuration{
    uint8_t MaWo; //Magic Word
    uint8_t PMON; //Monitoring period
    uint8_t TALA; //Duration of alarm signal
    uint8_t NREC; //number of record to keep
    uint8_t ALAF; //Alarm flag
    uint8_t ALAH; //Alarm clock hours
    uint8_t ALAM; //Alarm clock minutes
    uint8_t ALAS; //Alarm clock seconds
    uint8_t ALAT; //Threshold of temperature
    uint8_t ALAL; //Threshold of luminosity
    uint8_t CLKH; //Clock Hours
    uint8_t CLKM; //Clock Minutes
    uint8_t CHSM; //CheckSum  
};

struct record {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    unsigned char temperature;
    uint8_t luminosity;
} record;

struct configuration standard_conf = {
    39,3,5,4,1,0,0,0,20,2,0,0,34
};

uint8_t get_number_records();
uint8_t get_total_records();
void write_number_records(uint8_t* num_records);
void write_total_records();
void write_configuration(struct configuration* conf);
void write_record(struct record* temp_record, uint8_t* index);
uint8_t check_configuration();
void calculate_replace_checksum(struct configuration* conf);
struct configuration get_config();
struct record get_last_record(uint8_t* index, uint8_t* total_records);

#ifdef	__cplusplus
}
#endif

#endif	/* EEPROM_HANDLER_H */

