#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define SCREEN_ADDRESS 0x3C
#define DISPLAY_RESET_PIN -1
#define VERSION_FILE "/version.json"


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, DISPLAY_RESET_PIN);

float temp = 0.0;
float humi = 0.0;

void setup() {
  Serial.begin(115200);
  String firmware_version = "0.0.0";
  if (!LittleFS.begin(false)) { 
    Serial.println("Falha ao montar LittleFS");
  }
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)){ 
    Serial.println(F("SSD1306 allocation failed")); 
    for(;;);
  }
  delay(2000);
  display.clearDisplay();
  draw_header_and_footer();
  draw_dh11_data(temp, humi);
  firmware_version = get_firmware_version();
  draw_firmware_version(firmware_version);

  display.display();
}

void loop() {
  delay(5000);
  
  display.fillRect(0, 6, 128, 7, BLACK);
  draw_dh11_data(temp, humi);
  display.display();

  temp = temp + 0.1;
  humi = humi + 0.1;
}

void draw_header_and_footer() {
  for(int16_t i=0; i<display.width(); i+=4){
    display.drawLine(0, 0, i, 0, WHITE);
    display.drawLine(2, 2, i, 2, WHITE);

    display.drawLine(29, 29, i, 29, WHITE);
    display.drawLine(31, 31, i, 31, WHITE);
  }
  delay(250);
}

void draw_dh11_data(float temperature, float humidity){
  display.setCursor(0, 6);
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.print("T: ");display.print(temperature, 1);
  display.print(" | ");
  display.print("H: ");
  display.print(humidity,1 );
  display.print(" %");
}


String get_firmware_version(){
  File file = LittleFS.open(VERSION_FILE, "r");
  if (!file) {
    Serial.println("Failed to open file");
    return "Error readfile";
  }
  StaticJsonDocument<256> document;
  DeserializationError error = deserializeJson(document, file);
  if (error) {
    Serial.print("Deserialization failed: ");
    Serial.println(error.c_str());
    return "Error get version";
  }

  String version = String(document["version"]);
  file.close();
  Serial.print("Versão obtida: ");Serial.print(version);Serial.print("\n");
  return String(version);
}


void draw_firmware_version(String version) {
  display.setCursor(0, 18);
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.print("Firm V: ");
  display.print(version);
}

