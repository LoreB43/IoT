#include <WiFi.h>
#include <esp_now.h>

int time_to_sleep=1;
#define uS_TO_S_FACTOR 1000000            //conversion from uS to S
#define TIME_TO_SLEEP  time_to_sleep      //parameter for the timer of the deep sleep mode
RTC_DATA_ATTR int samples = 0;             //value of the number of cycles the node did. 
                                          //it's saved in RTC memory so it's not resetted by the deep sleep mode

//MAC RECEIVER
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x84, 0xFB, 0x90};
esp_now_peer_info_t peerInfo;

//ULTRASONIC SENSOR
#define ECHO_PIN 25
#define TRIG_PIN 26
int checkDistance=50;     //Distance below which I consider the parking occupied

unsigned long sum=0;
void setup() {
  Serial.begin(115200);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  ++samples;
  unsigned long time_before=millis();
  
  Serial.println("distance is: "+String(readDistanceCM()));
  
  unsigned long time_after=millis();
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
  digitalWrite(TRIG_PIN, LOW);                 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);                 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  int duration=pulseIn(ECHO_PIN, HIGH);        
                                                
  return duration/58.00;                        
}