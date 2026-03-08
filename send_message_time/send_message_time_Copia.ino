#include <WiFi.h>
#include <esp_now.h>

int time_to_sleep=1;
#define uS_TO_S_FACTOR 1000000            //conversion from uS to S
#define TIME_TO_SLEEP  time_to_sleep      //parameter for the timer of the deep sleep mode


//MAC RECEIVER
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x84, 0xFB, 0x90};
esp_now_peer_info_t peerInfo;

//ULTRASONIC SENSOR
#define ECHO_PIN 25
#define TRIG_PIN 26
int checkDistance=50;     //Distance below which I consider the parking occupied


void setup(){
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  WifiandPeerConnection();
                   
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
  Serial.println(millis());
  Serial.println();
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
  return duration/58.00;                        //returns the distance in cm
}

void loop(){
  //This is not going to be called
    float distance=readDistance();
  unsigned long time_before=millis();

  Serial.println(millis());
  SendMessage(distance);  
  delay(1000); 
}