/**
 * Buckets management Example code for InfluxDBClient library for Arduino
 * Enter WiFi and InfluxDB parameters below
 *
 * This example supports only InfluxDB running from unsecure (http://...)
 * For secure (https://...) or Influx Cloud 2 connection check SecureWrite example to 
 * see how connect using secured connection (https)
 **/


#if defined(ESP32)
#include <WiFiMulti.h>
WiFiMulti wifiMulti;
#define DEVICE "ESP32"
#elif defined(ESP8266)
#include <ESP8266WiFiMulti.h>
ESP8266WiFiMulti wifiMulti;
#define DEVICE "ESP8266"
#endif

#include <InfluxDbClient.h>

// WiFi AP SSID
#define WIFI_SSID "TP-LINK_xcr"
// WiFi password
#define WIFI_PASSWORD "fuck1234"
// InfluxDB  server url. Don't use localhost, always server name or ip address.
// E.g. http://192.168.1.103:8086 (In InfluxDB 2 UI -> Load Data -> Client Libraries), 
#define INFLUXDB_URL "http://192.168.0.104:8086"
// InfluxDB 2 server or cloud API authentication token (Use: InfluxDB UI -> Load Data -> Tokens -> <select token>)
// This token must have all buckets permission
#define INFLUXDB_TOKEN "kVo9Tq4uN9iI7GSn1r6C5NoiyD-Rr0mB0VB_W-OeLh6v9-KLwcXk-5B_N9LYugZjfRQQuG2QVaaCfvqb9d_bdw=="
// InfluxDB 2 organization id (Use: InfluxDB UI -> Settings -> Profile -> <name under tile> )
#define INFLUXDB_ORG "xcr"
// Bucket name that doesn't exist in the db yet
#define INFLUXDB_BUCKET "esp-8266"


// InfluxDB client instance
InfluxDBClient client(INFLUXDB_URL, INFLUXDB_ORG, INFLUXDB_BUCKET, INFLUXDB_TOKEN);

// Data point
Point sensor("wifi_status");

// void setup() {
//   Serial.begin(115200);

//   // Connect WiFi
//   Serial.println("Connecting to " WIFI_SSID);
//   WiFi.mode(WIFI_STA);
//   wifiMulti.addAP(WIFI_SSID, WIFI_PASSWORD);
//   while (wifiMulti.run() != WL_CONNECTED) {
//     Serial.print(".");
//     delay(500);
//   }
//   Serial.println();
// };

// Creates client, bucket, writes data, verifies data and deletes bucket
// void testClient() {
//   // InfluxDB client instance
//   InfluxDBClient client(INFLUXDB_URL, INFLUXDB_ORG, INFLUXDB_BUCKET, INFLUXDB_TOKEN);

//   // Check server connection
//   if (client.validateConnection()) {
//     Serial.print("Connected to InfluxDB: ");
//     Serial.println(client.getServerUrl());
//   } else {
//     Serial.print("InfluxDB connection failed: ");
//     Serial.println(client.getLastErrorMessage());
//     return;
//   }

//   // Get dedicated client for buckets management
//   BucketsClient buckets = client.getBucketsClient();
  
//   // Verify bucket does not exist, or delete it
//   if(buckets.checkBucketExists(INFLUXDB_BUCKET)) {
//     Serial.println("Bucket " INFLUXDB_BUCKET " already exists, deleting" );
//     // get reference
//     Bucket b = buckets.findBucket(INFLUXDB_BUCKET);
//     // Delete bucket
//     buckets.deleteBucket(b.getID());
//   } 

// }

  // create a bucket with retention policy one month. Leave out or set zero to infinity
 
void setup() {
  Serial.begin(115200);

  // Connect WiFi
  Serial.println("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  wifiMulti.addAP(WIFI_SSID, WIFI_PASSWORD);
  while (wifiMulti.run() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();

  // Set InfluxDB 1 authentication params
  //client.setConnectionParamsV1(INFLUXDB_URL, INFLUXDB_DB_NAME, INFLUXDB_USER, INFLUXDB_PASSWORD);

  // Add constant tags - only once
  sensor.addTag("device", DEVICE);
  sensor.addTag("SSID", WiFi.SSID());

  // Check server connection
  if (client.validateConnection()) {
    Serial.print("Connected to InfluxDB: ");
    Serial.println(client.getServerUrl());
  } else {
    Serial.print("InfluxDB connection failed: ");
    Serial.println(client.getLastErrorMessage());
  }
}

void loop() {
  // Store measured value into point
  sensor.clearFields();
  // Report RSSI of currently connected network
  sensor.addField("rssi", WiFi.RSSI());
  // Print what are we exactly writing
  Serial.print("Writing: ");
  Serial.println(client.pointToLineProtocol(sensor));
  // If no Wifi signal, try to reconnect it
  if (wifiMulti.run() != WL_CONNECTED) {
    Serial.println("Wifi connection lost");
  }
  // Write point
  if (!client.writePoint(sensor)) {
    Serial.print("InfluxDB write failed: ");
    Serial.println(client.getLastErrorMessage());
  }

  //Wait 10s
  Serial.println("Wait 10s");
  delay(10000);
}