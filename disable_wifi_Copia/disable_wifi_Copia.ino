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

void setup(){
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  delay(time_WakeUp);                 //time to active the device

 WifiandPeerConnection();

  float distance=readDistance();            //enables the wifi connection and registers the device I want to transmit to
  SendMessage(distance);                      //send a message saying "OCCUPIED" to the sink node if the sensor sees an object nearer than 50 cm,
                                        // otherwise it sends "FREE"

  EnergyCheck();                      //check is there is enough energy to start another cycle
  ++samples;
  unsigned long time_before=millis();
  Serial.println(millis());

  Serial.println("Disabling Wi-Fi "+String(time_go2sleep/1000)+ " sec");
  WiFi.mode(WIFI_OFF);
  delay(time_go2sleep);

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

  TurnOffWifiandSleep();              //turn the wifi off and switch in deep sleep mode
}
void WifiandPeerConnection(){
  //WAKE UP WIFI
  Serial.println("Enabling Wi-Fi "+String(time_WakeUp/1000)+" sec");
  WiFi.mode(WIFI_STA);                                      
  ++cycles;
  delay(time_WakeUp);                       //time to wake wifi up
  WiFi.setTxPower(WIFI_POWER_19dBm);        //sets transmission power

 //INITIALIZE ESP_NOW COMUNICATION PROTOCOL
  esp_now_init();
  //CALLBACK FUNTIONS ENABLED 
  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  //PEER REGISTRATION (the address is broadcast, receive on channel 0 and it's not encrypted)
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}
//SENDING CALLBACK (when I send a message this function is ran)
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Ok" : "Error");
}
//RECEIVING CALLBACK (when I received a message this function is ran)
void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
  Serial.print("Message received: ");
  char receivedString[len];
  memcpy(receivedString, data, len);
  Serial.println(String(receivedString)); //print on screen the message received
}

void TurnOffWifiandSleep(){
  //TURN OFF WIFI
 

  Serial.println("Going to sleep now");
  //timer to wake the system up from the deep sleep mode
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);              
  Serial.println("ESP32 wake up in " + String(TIME_TO_SLEEP)+ " seconds");

  Serial.flush(); 
  esp_deep_sleep_start();
  Serial.println("This will never be printed");
}

void SendMessage(float distance){
    String message= "no feedback";
   if (distance < checkDistance) {
    message = "OCCUPIED";
   }
    else{
    message = "FREE";
   }
   esp_now_send(broadcastAddress, (uint8_t*)message.c_str(), message.length() + 1);
   delay(time2send);
}
//READING DISTANCE USING THE ULTRASONIC DEVICE
float readDistance(){
  digitalWrite(TRIG_PIN, LOW);                  //check the trigger pin is low
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);                 //high value on the trigger pin for 10 microseconds
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  int duration=pulseIn(ECHO_PIN, HIGH);         //compute the duration between the trigger signal 
                                                //sent by trigger pin and the trigger signal received by the echo pin
  delay(time2sense);
  return duration/58.00;                        //returns the distance in cm
}

void EnergyCheck(){
  if (Energy<=(cycles+1)*EnergyPerCycle){     //in this case there isn't enough energy to start another cycle
    Serial.println("Change the Battery");   
  }
  else{                                 //calculates how many cycles can be done before the energy finishes
    int remainedCycles=floor(Energy/EnergyPerCycle) - cycles;
    Serial.println("Cycles remained: " + String(remainedCycles)); 
  }
}

void loop(){
  //This is not going to be called
}