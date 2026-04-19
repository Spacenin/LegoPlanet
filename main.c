#include <avr/io.h>
#include <util/delay.h>

#define MAX_PWM 1023
#define MAX_ADC 255
#define ADC_PWM_RATIO 1.0 * MAX_ADC / MAX_PWM

uint8_t motorSpeed = 0;

//Map input ADC value (0, 1023) to PWM value (0, 255) with linear mapping formula
uint8_t map_adc_pwm(uint16_t inputSpeed) {
	//Map ADC input to PWM output
	return(inputSpeed * ADC_PWM_RATIO);
}

int main(void) {
	//Set data direction for Port B bit 0 to be output
	DDRB |= (1 << DDB0);

	//Setup fast PWM on internal timer, as per datasheet
	TCCR0A |= (1 << COM0A1) + (1 << WGM01) + (1 << WGM00);
	//Use internal timer, no prescaling
	TCCR0B |= (1 << CS00);

	//Start up ADC, set to PB2
	ADCSRA |= (1 << ADEN);
	ADMUX |= (1 << MUX0);

	//Read to ensure it's emptied out and good to go
	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC)) {}

	while(1) {
		//Convert value from pot read into ADC
		ADCSRA |= (1 << ADSC);
		while (ADCSRA & (1 << ADSC)) {}

		//Read and save new value from ADC
		uint8_t lowval = ADCL;
		uint8_t highval = ADCH;
		uint16_t inputSpeed = (highval << 8) | lowval;

		//Map new bright from ADC range to PWM range
		motorSpeed = map_adc_pwm(inputSpeed);

		//Set PWM output to the new value
		OCR0A = motorSpeed;
		_delay_ms(30);
	}

	return(0);
}