
// 引入 wifi 模块，并实例化，不同的芯片这里的依赖可能不同
#include <ESP8266WiFi.h>
static WiFiClient espClient;
 
// 引入阿里云 IoT SDK
#include <AliyunIoTSDK.h>
 
// 设置产品和设备的信息，从阿里云设备信息里查看
#define PRODUCT_KEY "a1gYjcB23fw"   
#define DEVICE_NAME "lamp01"
#define DEVICE_SECRET "7e64c06727dfa8217c65993a4f8ce6f6"
#define REGION_ID "cn-shanghai"

// {
//   "ProductKey": "a1gYjcB23fw",
//   "DeviceName": "lamp01",
//   "DeviceSecret": "7e64c06727dfa8217c65993a4f8ce6f6"
// }
 
// 设置 wifi 信息
#define WIFI_SSID "TP-LINK_XCR"
#define WIFI_PASSWD "fuck1234"


#define LED1 16 
 
void setup()
{
    Serial.begin(115200);

    pinMode(LED1,OUTPUT);
    digitalWrite(LED1,LOW);
    
    // 初始化 wifi
    wifiInit(WIFI_SSID, WIFI_PASSWD);
    
    // 初始化 iot，需传入 wifi 的 client，和设备产品信息
    AliyunIoTSDK::begin(espClient, PRODUCT_KEY, DEVICE_NAME, DEVICE_SECRET, REGION_ID);
    
    // 绑定一个设备属性回调，当远程修改此属性，会触发 powerCallback
    // PowerSwitch 是在设备产品中定义的物联网模型的 id
    AliyunIoTSDK::bindData("switch", switchCallback);
    
    // 发送一个数据到云平台，CurrentTemperature 是在设备产品中定义的物联网模型的 id
    AliyunIoTSDK::send("temperature", 26);
}


void loop()
{
    int i = random(-50,150);
    
    AliyunIoTSDK::loop();   
    delay(1000);

    AliyunIoTSDK::send("Temp",i);
    Serial.println(i,10);
     
    
}


// 初始化 wifi 连接
void wifiInit(const char *ssid, const char *passphrase)
{
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, passphrase);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000);
        Serial.println("WiFi not Connect");
    }
    Serial.println("Connected to AP TP-LINK_XCR");
}
 
// 开关属性修改的回调函数
void switchCallback(JsonVariant p)
{
    int myswitch  = p["switch"];
    if (myswitch == 1){      
      // 打开led灯
      digitalWrite(LED1,LOW);

    }else{
      digitalWrite(LED1,HIGH);
    }
    ;
}

