#ifndef __DRV_ADC_H__
#define __DRV_ADC_H__

void adc_init(void);
void adc_handle(void);
void adc_ticks(void);
extern signed char ptc_temp;
extern unsigned char Temper_DelayCount;

extern unsigned int ad_data;

#endif
