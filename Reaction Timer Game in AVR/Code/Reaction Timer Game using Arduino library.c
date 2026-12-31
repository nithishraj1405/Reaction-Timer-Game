#include<stdint.h>

const uint8_t led=8U;
const uint8_t button_pin=2U;

typedef enum
{
  stage_1,  //0
  stage_2  //1
}GameStage;

uint32_t start_time;
uint32_t random_time;
GameStage current_stage;
uint32_t led_on_time;
uint32_t best_time=0;

void setup()
{
  //GPIO config
  pinMode(led,OUTPUT);
  pinMode(button_pin,INPUT);

  //Serial Monitor
  Serial.begin(9600);

  randomSeed(analogRead(A0)); // to avoid same sequence of random time after restart

  current_stage=stage_1;
  start_time=millis();
  random_time=random(2000,5000); // bw 2000ms and 5000ms

}

void loop()
{
  switch(current_stage)
  {
    case stage_1 :    // light ON at random time

      // Check for early button press
      if(digitalRead(button_pin) == 0)  // if button is pressed
      {
        //Penalty: restart
          Serial.println("FALSE START!");
          Serial.println("Penalty: Round restarted");       

          digitalWrite(led, LOW);

          while(digitalRead(button_pin) == 0) {}; // wait until button is pressed or wait for button to be released 

          start_time = millis();
          random_time = random(2000, 5000);
      }

      else if(millis() - start_time >= random_time){
        digitalWrite(led,HIGH);
        led_on_time=millis(); // captures time at which led is ON
        current_stage=stage_2;
      }
      

      break;

    case stage_2 :  // printing reaction time after button is pressed
      if(digitalRead(button_pin)==0){   // if button is pressed
        uint32_t reaction_time=millis()-led_on_time;
        
        if(best_time==0 || reaction_time < best_time ){
          best_time=reaction_time;
        }
        
        digitalWrite(led,LOW);

        Serial.print("Reaction time:");
        Serial.print(reaction_time);
        Serial.print("ms | ");

        Serial.print("best time:");
        Serial.print(best_time);
        Serial.print("ms | ");

        Serial.print("random time:");
        Serial.println(random_time);

        start_time=millis();
        random_time=random(2000,5000);
        
        current_stage=stage_1;

         while(digitalRead(button_pin) == 0) {}; // wait until button is pressed or wait for button to be released 
      }

      break;
  }
}