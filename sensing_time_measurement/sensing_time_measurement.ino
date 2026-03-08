#include <WiFi.h>
#include <esp_now.h>

//SAME PARAMETERS USEFULL FOR THE PROJECT
//ENERGY
int Energy=3780;            //energy of the battery of the node
int EnergyPerCycle=50;      //energy consumed for each cycle
//SET DUTY CYCLE VALUES
int Duty_Cycle=75 % 50+5;           //period of the cycle
int time_WakeUp=0;               //time to enable Wifi and Connection
int time_go2sleep=0;             //time to disable Wifi and to go in deep sleep mode
int time2sense=0;   
int time2send=0;             //time to perform measurement and to send informations
int time_to_sleep=0; //time in deep sleep mode
//DEEP SLEEP TIMER
#define uS_TO_S_FACTOR 1000000            //conversion from uS to S
#define TIME_TO_SLEEP  time_to_sleep      //parameter for the timer of the deep sleep mode
RTC_DATA_ATTR int cycles = 0;             //value of the number of cycles the node did. 
                                          //it's saved in RTC memory so it's not resetted by the deep sleep mode

//MAC RECEIVER
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x84, 0xFB, 0x90};
esp_now_peer_info_t peerInfo;

//ULTRASONIC SENSOR
#define ECHO_PIN 25
#define TRIG_PIN 26
int checkDistance=50;     //Distance below which I consider the parking occupied


int samples=0;
unsigned long sum=0;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  ++samples;
  unsigned long time_before=millis();
  Serial.println(millis());

  Serial.println("distance is: "+String(readDistanceCM()));
  
  unsigned long time_after=millis();
  Serial.println(millis());
  unsigned long interval=time_after-time_before;
  sum=sum+interval;
  unsigned long averageValue=sum/samples;
  Serial.println("average: ");
  Serial.println(averageValue);
  Serial.println("samples: "+ String(samples));
  Serial.println();
  delay(1000);
}
//READING DISTANCE USING THE ULTRASONIC DEVICE
float readDistanceCM(){
  digitalWrite(TRIG_PIN, LOW);                  //check the trigger pin is low
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);                 //high value on the trigger pin for 10 microseconds
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  int duration=pulseIn(ECHO_PIN, HIGH);         //compute the duration between the trigger signal 
                                                //sent by trigger pin and the trigger signal received by the echo pin
  return duration/58.00;                        //returns the distance in cm
}
