//Reaction Timer Game
#define F_CPU 16000000UL  //16MHz

#include<avr/io.h>
#include <avr/interrupt.h>
#include<util/delay.h>
#include <stdint.h>

#define led PB0         // D8
#define button_pin PD2  //D2

typedef enum
{
  stage_1,  //0
  stage_2  //1
}GameStage;

uint32_t start_count;
uint32_t random_count;
uint32_t led_on_count;
GameStage current_stage;

uint32_t best_time=0;
uint32_t seed = 1;

volatile uint32_t overflow_count = 0;

// Timer1 overflows every 32.768 ms
ISR(TIMER1_OVF_vect)
{
  overflow_count++;
}

//gpio configure
void gpio_init(){
  DDRB |= (1<<led); //output
  DDRD &= ~(1<<button_pin); // input
  PORTD |= (1 << button_pin);   // internal pull-up ON
}

//timer1 configure
void timer1_init(){
  TCCR1A=0; // normal mode
  TCCR1B = 0; //clear prev value
  TCNT1 = 0;
  TIMSK1 = (1 << TOIE1);        // timer1 overflow interrupt enable
  TCCR1B=(1<<CS11); //clock/8  (frequency) // 0.5 us per tick
}

// 32-bit tick count
uint32_t timer1_now()
{
  uint8_t oldSREG = SREG; // status register
  cli();
  uint32_t overflows = overflow_count;
  uint16_t count = TCNT1;
  if ((TIFR1 & (1 << TOV1)) && count < 32768){
    overflows++;                // overflow not yet serviced
  }
    
  SREG = oldSREG;
  return (overflows << 16) | count;
}

//UART configure (Serial Monitor)
void uart_init(){
   UCSR0A=0;  // normal speed mode
   UCSR0B =(1<<TXEN0);  // transmitter enable
   UCSR0C =(1<<UCSZ00)|(1<<UCSZ01); // character size is 8 bit
   UBRR0H=0;
   UBRR0L=103; //9600 baud rate
}
// printing each character
void uart_char(char c){
  while(!(UCSR0A & (1<<UDRE0))){}; // wait until USART Data Register is empty and ready to accept new data
  UDR0=c;    
}

//printing entire string
void uart_txt(char *s){
  while((*s)!='\0') {
    uart_char(*s);
    s++;
  }
}

//printing num type
void uart_num(uint32_t num){
  uint8_t i=0;
  char digits[10];
  do{
    digits[i]='0' + num%10;
    i++;
    num/=10; // num=num/10
  }while(num>0);
  
  while(i>0){
    uart_char(digits[--i]);
  }
}

void wait_release()
{
  _delay_ms(20);                // skip press bounce
  while ((PIND & (1 << button_pin)) == 0) {} // wait until button is in pressed state
  _delay_ms(20);                // skip release bounce
}

// random delay from 2 s to 5 s, in timer ticks
uint32_t random_delay()
{
  seed = 1664525UL * seed + 1013904223UL;
  return 4000000UL + (seed % 6000001UL); // 2sec=2/0.5us=4000000 and 4sec/0.5us=10000000
}

int main(){
  gpio_init();
  timer1_init();
  uart_init();
  sei();  // enabling global interrupts   // it is like main swich for enabling interrupts

  uart_txt("Press button to start\n");
  while (PIND & (1 << button_pin)) {} // wait until button starting to press

  seed = timer1_now();          // press timing gives a random seed
  wait_release(); // wait until button is released and reach a steady value

  current_stage=stage_1;
  start_count=timer1_now();
  random_count=random_delay();

  while(1){
    switch(current_stage)
    {
      case stage_1: // light ON at random time

        // penalty for pressing early
        if ((PIND & (1 << button_pin)) == 0){    // if button is pressed
          // Penalty: restart
          uart_txt("FALSE START!\n");
          uart_txt("Penalty: Round restarted \n");

          PORTB &= ~(1<<led); // led off

          wait_release(); // wait for button to be released and reach a steady value

          start_count=timer1_now(); // counter value
          random_count=random_delay();

        }

        // led ON at random time
        else if(timer1_now() - start_count >= random_count){
          PORTB |= (1<<led); // led ON
          led_on_count=timer1_now(); // captures count at which led is ON
          current_stage=stage_2;  
        }

      break;

      case stage_2 :  // printing reaction time after button is pressed
        if ((PIND & (1 << button_pin)) == 0){  // if button is pressed
          uint32_t reaction_time=(timer1_now()-led_on_count)/2000; // in ms

          if(best_time==0 || reaction_time < best_time ){
          best_time=reaction_time;
          }

          PORTB &= ~(1<<led); // led off

          uart_txt("Reaction time:");
          uart_num(reaction_time);
          uart_txt("ms | ");

          uart_txt("best time:");
          uart_num(best_time);
          uart_txt("ms | ");

          uart_txt("random count:");
          uart_num(random_count);
          uart_txt("\n");

          start_count=timer1_now();
          random_count=random_delay();

          current_stage=stage_1;

          wait_release(); 

        }
      break;
    }
  }
}