# ESP32 + DHT11 + OLED SSD1306 + Versão via LittleFS

Projeto em **ESP32 (Arduino IDE)** que lê **temperatura/umidade do DHT11** e exibe no **OLED SSD1306 (I2C)**.  
A **versão do firmware** é lida de um arquivo **JSON** gravado no ESP32 via **LittleFS**.

## Requisitos
- ESP32 (ex.: ESP32-S3)
- Sensor **DHT11**
- Display OLED **SSD1306 I2C** (endereço comum: `0x3C`)
- Bibliotecas (Arduino Library Manager):
  - **Adafruit GFX Library**
  - **Adafruit SSD1306**
  - **ArduinoJson**
  - **LittleFS** (vem com o core ESP32)

## Arquivo de versão (LittleFS)
Crie a estrutura:

```
seu_projeto/
  seu_projeto.ino
  data/
    version.json
```

Exemplo de `data/version.json`:

```json
{ "version": "1.0.0" }
```

> O código lê o arquivo em `LittleFS` no caminho **`/version.json`**.

## Upload (Arduino IDE 2.x)
1. **Upload normal do sketch** (firmware).
2. **Upload do filesystem (LittleFS)**:
   - Abra a *Command Palette*: `Ctrl+Shift+P`
   - Execute: **Upload LittleFS to Pico/ESP8266/ESP32**
3. Reinicie a placa (botão **RESET/EN**) e abra o Serial Monitor (se necessário).

## Observação (Serial)
Os prints no Serial estão no `setup()`. Se abrir o Serial Monitor “tarde”, você pode não ver os logs.  
Para debug, adicione um print periódico no `loop()`.

