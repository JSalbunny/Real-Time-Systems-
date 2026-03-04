#include "operations.h"

void initialize_lcd(struct configuration * conf){
    unsigned char temp;
    uint8_t lum_result;
    char alarm = conf->ALAF == 0 ? 'a' : 'A';
    LCDcmd(0x80);
    while(LCDbusy());
    sprintf(hours_buffer, "%02d:%02d:%02d       %c", conf->CLKH, conf->CLKM, 0, alarm);
    LCDstr(hours_buffer);
    while(LCDbusy());
    LCDpos(1,0);
    temp = read_TC74();
    lum_result = read_lum_sensor();
    lcd_write_sensor_data(&temp, &lum_result);
    LCDcmd(0x0C);
    while(LCDbusy());
}

unsigned char read_TC74 (void)
{
	unsigned char value;
do{
	IdleI2C();
	StartI2C(); IdleI2C();
    
	WriteI2C(0x9a | 0x00); IdleI2C();
	WriteI2C(0x01); IdleI2C();
	RestartI2C(); IdleI2C();
	WriteI2C(0x9a | 0x01); IdleI2C();
	value = ReadI2C(); IdleI2C();
	NotAckI2C(); IdleI2C();
	StopI2C();
} while (!(value & 0x40));

	IdleI2C();
	StartI2C(); IdleI2C();
	WriteI2C(0x9a | 0x00); IdleI2C();
	WriteI2C(0x00); IdleI2C();
	RestartI2C(); IdleI2C();
	WriteI2C(0x9a | 0x01); IdleI2C();
	value = ReadI2C(); IdleI2C();
	NotAckI2C(); IdleI2C();
	StopI2C();

	return value;
}

uint8_t read_lum_sensor(){
    ADCC_StartConversion(channel_ANA0);
    while(!ADCC_IsConversionDone());
    return (uint8_t)(ADCC_GetConversionResult() / 256);
}

void lcd_write_sensor_data(unsigned char* temp, uint8_t* lum_result){
    LCDpos(1,0);
    sprintf(operations_buffer, "%02dC           L%01d", *temp, *lum_result);
    LCDstr(operations_buffer);
    while(LCDbusy());
}

void write_clock(volatile uint8_t* hours,volatile uint8_t* minutes,volatile uint8_t* seconds){
    LCDpos(0,0);
    sprintf(hours_buffer, "%02d:%02d:%02d", *hours, *minutes, *seconds);
    LCDstr(hours_buffer);
    while(LCDbusy());
}

uint8_t sensor_alarm_leds(uint8_t* temp, uint8_t* lum, struct configuration* conf){
    uint8_t result = 0;
    if (*temp > conf->ALAT){
        Temp_alarm_SetHigh();
        result += 1;
    }
    else{
        Temp_alarm_SetLow();
    }
    if(*lum >= conf->ALAL){
        Lum_alarm_SetHigh();
        result +=2;
    }
    else{
        Lum_alarm_SetLow();
    }
    return result;
}

void write_alarms_lcd(uint8_t* alarm){
    switch(*alarm){
        case 1:
            LCDpos(0,12);
            LCDchar('T');
            while(LCDbusy());
            break;
        case 2:
            LCDpos(0,13);
            LCDchar('L');
            while(LCDbusy());
            break;
        case 3:
            LCDpos(0,12);
            LCDstr("TL");
            while(LCDbusy());
            break;
    }
}

void lcd_clear_alarms(void){
    LCDpos(0,11);
    LCDstr("   ");
    while(LCDbusy());
}

void lcd_alarm_clock(void){
    LCDpos(0,11);
    LCDchar('C');
    while(LCDbusy());
}

void generate_alarm(volatile uint8_t* pwm_generated, volatile uint8_t* tala_counter){
    if(!(*pwm_generated)){
        *pwm_generated = 1;
        *tala_counter = 0;
        PWM6_LoadDutyValue(284);
    }
}

void display_record(struct record* record1){
    LCDcmd(0x80);
    while(LCDbusy());
    LCDpos(0,0);
    sprintf(operations_buffer, "%02d:%02d:%02d %02d C L%01d", record1->hours, record1->minutes, record1->seconds, record1->temperature, record1->luminosity);
    LCDstr(operations_buffer);
    while(LCDbusy());
    LCDpos(1,0);
    LCDstr("                ");
    while(LCDbusy());
}

void display_records(struct record* record1, struct record* record2){
    LCDcmd(0x80);
    while(LCDbusy());
    LCDpos(0,0);
    sprintf(operations_buffer, "%02d:%02d:%02d %02d C L%01d", record1->hours, record1->minutes, record1->seconds, record1->temperature, record1->luminosity);
    LCDstr(operations_buffer);
    while(LCDbusy());
    LCDpos(1,0);
    sprintf(operations_buffer, "%02d:%02d:%02d %02d C L%01d", record2->hours, record2->minutes, record2->seconds, record2->temperature, record2->luminosity);
    LCDstr(operations_buffer);
    while(LCDbusy());
}
