#include <WiFi.h>
#include <esp_now.h>

//ENERGY CONSUMPTION
int Energy=3780;              //battery node energy
float EnergyPerCycle=1.92;    //energy consumed per cycle

//DEEP SLEEP TIMER
int time_to_sleep=29796;
#define uS_TO_mS_FACTOR 1000            //conversion from uS to mS
#define TIME_TO_SLEEP  time_to_sleep    //timer duration in the deep sleep mode
RTC_DATA_ATTR int cycles = 0;           //it saves in RTC memory the number of cycles the node did

//MAC RECEIVER
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x84, 0xFB, 0x90};
esp_now_peer_info_t peerInfo;

//ULTRASONIC SENSOR
#define ECHO_PIN 25
#define TRIG_PIN 26
int checkDistance=50;     //Distance below which I consider the parking occupied
int time2send=5;          //time to avoid entering in deep sleep before the information has been sent 

void setup(){
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
   ++cycles;
  
  WifiandPeerConnection();         //it enables the wifi connection and registers the device I want to transmit to
  float distance=readDistance();   //it measures the distance of the sensor to an object     
  SendMessage(distance);           //it sends "OCCUPIED" if the sensor sees an object nearer than 50 cm, otherwise it sends "FREE"
  EnergyCheck();                   //it checks if there is enough energy to start another cycle
  TurnOffWifiandSleep();           //ir turns the wifi off and switches into deep sleep mode
}
void WifiandPeerConnection(){
  //WAKE UP WIFI
  WiFi.mode(WIFI_STA);                                      
  WiFi.setTxPower(WIFI_POWER_19dBm);        //sets transmission power

  //INITIALIZE ESP_NOW COMUNICATION PROTOCOL
  esp_now_init();
  //CALLBACK FUNTIONS ENABLED 
  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  //PEER REGISTRATION (the address is broadcastAddress, it receives on channel 0 and it's not encrypted)
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}
//SENDING CALLBACK (when I send a message this function is run)
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Ok" : "Error");
}
//RECEIVING CALLBACK (when I received a message this function is run)
void OnDataRecv(const uint8_t * mac, const uint8_t *data, int len) {
  Serial.print("Message received: ");
  char receivedString[len];
  memcpy(receivedString, data, len);
  Serial.println(String(receivedString)); //print on screen the message received
}

void TurnOffWifiandSleep(){
  //TURN OFF WIFI
  Serial.print("Disabling Wi-Fi ");
  WiFi.mode(WIFI_OFF);

  //timer to wake the system up from the deep sleep mode
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_mS_FACTOR);              
  Serial.println("and Going to sleep now");
  Serial.flush(); 
  //deep sleep mode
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
  int duration=pulseIn(ECHO_PIN, HIGH);         //it returns the duration of high pulse on ECHO_PIN
  return duration/58.00;                        //returns the distance in cm
}

void EnergyCheck(){
  if (Energy<=(cycles+1)*EnergyPerCycle){     //in this case there isn't enough energy to start another cycle
    Serial.println("Change the Battery");   
  }
  else{                                 //it calculates how many cycles can be done before the energy finishes
    int remainedCycles=floor(Energy/EnergyPerCycle) - cycles;
    Serial.println("Cycles remained: " + String(remainedCycles)); 
  }
}

void loop(){
  //This is not going to be called
}