#include "EEPROM_Handler.h"

uint8_t check_configuration(){
    uint8_t magic_word = DATAEE_ReadByte(START_ADDR);
    if (magic_word != 39)
        return 0;
    uint8_t checksum = 0;
    for(uint16_t i = START_ADDR+1; i < 11; i++){
        checksum += DATAEE_ReadByte(i);
    }
    if(checksum != DATAEE_ReadByte(0x000D))
        return 0;
    return 1;
}

struct configuration get_config(){
    struct configuration result;
    result.MaWo = DATAEE_ReadByte(START_ADDR);
    result.PMON = DATAEE_ReadByte(START_ADDR+1);
    result.TALA = DATAEE_ReadByte(START_ADDR+2);
    result.NREC = DATAEE_ReadByte(START_ADDR+3);
    result.ALAF = DATAEE_ReadByte(START_ADDR+4);
    result.ALAH = DATAEE_ReadByte(START_ADDR+5);
    result.ALAM = DATAEE_ReadByte(START_ADDR+6);
    result.ALAS = DATAEE_ReadByte(START_ADDR+7);
    result.ALAT = DATAEE_ReadByte(START_ADDR+8);
    result.ALAL = DATAEE_ReadByte(START_ADDR+9);
    result.CLKM = DATAEE_ReadByte(START_ADDR+10);
    result.CLKH = DATAEE_ReadByte(START_ADDR+11);
    result.CHSM = DATAEE_ReadByte(START_ADDR+12);
    return result;
}

void write_configuration(struct configuration* conf){
    DATAEE_WriteByte(START_ADDR,    conf->MaWo);
    DATAEE_WriteByte(START_ADDR+1,  conf->PMON);
    DATAEE_WriteByte(START_ADDR+2,  conf->TALA);
    DATAEE_WriteByte(START_ADDR+3,  conf->NREC);
    DATAEE_WriteByte(START_ADDR+4,  conf->ALAF);
    DATAEE_WriteByte(START_ADDR+5,  conf->ALAH);
    DATAEE_WriteByte(START_ADDR+6,  conf->ALAM);
    DATAEE_WriteByte(START_ADDR+7,  conf->ALAS);
    DATAEE_WriteByte(START_ADDR+8,  conf->ALAT);
    DATAEE_WriteByte(START_ADDR+9,  conf->ALAL);
    DATAEE_WriteByte(START_ADDR+10, conf->CLKM);
    DATAEE_WriteByte(START_ADDR+11, conf->CLKH);
    DATAEE_WriteByte(START_ADDR+12, conf->CHSM);
}

void calculate_replace_checksum(struct configuration* conf){
    volatile uint8_t checksum = 
            conf->PMON +
            conf->TALA +
            conf->NREC +
            conf->ALAF +
            conf->ALAH +
            conf->ALAM +
            conf->ALAS +
            conf->ALAT +
            conf->ALAL +
            conf->CLKM +
            conf->CLKH;
    conf->CHSM = checksum;
}

uint8_t get_number_records(){
    uint8_t result = DATAEE_ReadByte(START_ADDR+13);
    if(result == 255){
        DATAEE_WriteByte(START_ADDR+13, 0);
        return 0;
    }
    return result;
}

void write_number_records(uint8_t* num_records){
    DATAEE_WriteByte(START_ADDR+13, *num_records);
}

uint8_t get_total_records(){
    uint8_t result = DATAEE_ReadByte(START_ADDR+14);
    if(result == 255){
        DATAEE_WriteByte(START_ADDR+14, 0);
        return 0;
    }
    return result;
}

void write_total_records(uint8_t* total_records){
    DATAEE_WriteByte(START_ADDR+13, *total_records);
}

void write_record(struct record* temp_record, uint8_t* index){
    uint8_t memory_index = *(index) * 5;
    DATAEE_WriteByte(RECORD_ADDR+memory_index, temp_record->hours);
    DATAEE_WriteByte(RECORD_ADDR+memory_index+1, temp_record->minutes);
    DATAEE_WriteByte(RECORD_ADDR+memory_index+2, temp_record->seconds);
    DATAEE_WriteByte(RECORD_ADDR+memory_index+3, (uint8_t)temp_record->temperature);
    DATAEE_WriteByte(RECORD_ADDR+memory_index+4, temp_record->luminosity);
}

struct record get_last_record(uint8_t* index, uint8_t* total_records){
    struct record last_record;
    if(*(total_records) == 0){
        last_record.hours = 0;
        last_record.minutes = 0;
        last_record.seconds = 0;
        last_record.temperature = 0;
        last_record.luminosity = 0;
        return last_record;
    } 
    uint8_t memory_index = *(index) * 5;
    uint8_t hours = DATAEE_ReadByte(RECORD_ADDR+memory_index);
    uint8_t minutes = DATAEE_ReadByte(RECORD_ADDR+memory_index+1);
    uint8_t seconds = DATAEE_ReadByte(RECORD_ADDR+memory_index+2);
    unsigned char temp = (unsigned char)DATAEE_ReadByte(RECORD_ADDR+memory_index+3);
    uint8_t lum = DATAEE_ReadByte(RECORD_ADDR+memory_index+4);
    last_record.hours = hours;
    last_record.minutes = minutes;
    last_record.seconds = seconds;
    last_record.temperature = temp;
    last_record.luminosity = lum;
    return last_record;
}
