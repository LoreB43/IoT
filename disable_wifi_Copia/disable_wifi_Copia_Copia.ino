#include <WiFi.h>
#include <esp_now.h>

int time_to_sleep=1;
//DEEP SLEEP TIMER
#define uS_TO_S_FACTOR 1000000            //conversion from uS to S
#define TIME_TO_SLEEP  time_to_sleep      //parameter for the timer of the deep sleep mode

//MAC RECEIVER
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x84, 0xFB, 0x90};
esp_now_peer_info_t peerInfo;



void setup(){
  Serial.begin(115200);

 WifiandPeerConnection();

  unsigned long time_before=millis();

  Serial.print("Disabling Wi-Fi ");
  WiFi.mode(WIFI_OFF);
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);              
  Serial.println("and Going to sleep now");
  Serial.flush(); 

  unsigned long time_after=millis();
  unsigned long averageValue=time_after-time_before;
  Serial.println("average: ");
  Serial.println(averageValue);
  Serial.println();
  delay(1000);

  esp_deep_sleep_start();
  Serial.println("This will never be printed");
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
}

void loop(){
  //This is not going to be called
}