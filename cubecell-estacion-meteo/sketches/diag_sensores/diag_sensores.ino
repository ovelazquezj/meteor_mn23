/**
 * ============================================================================
 *  diag_sensores.ino  -  DIAGNOSTICO DE CABLEADO Y SENSORES (CubeCell AB01)
 * ============================================================================
 *  Sketch temporal, sin LoRaWAN. Responde tres preguntas:
 *
 *    1) Que hay realmente en el bus I2C (barrido de 0x03 a 0x77).
 *    2) El BMP280 es un chip sano y esta midiendo de verdad, o solo contesta
 *       a su direccion? Se leen sus registros crudos: ID del chip, tabla de
 *       calibracion y valores ADC sin compensar.
 *    3) Sobrevive el sensor a un corte de Vext? Cada pasada apaga la
 *       alimentacion 8 s y vuelve a encender, igual que hace la estacion.
 *
 *  Todo se imprime con enteros y hexadecimal: el printf del CubeCell no
 *  soporta %f (por eso el sketch principal imprimia "BMP280 :  C,  hPa").
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200 baudios.
 * ============================================================================
 */
#include "Arduino.h"
#include <Wire.h>

#define PIN_DHT   GPIO5
#define PIN_MHRD  GPIO1
#define BMP_ADDR  0x76

static uint32_t pasada = 0;

static void vextOn(void)
{
    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);          /* activo en bajo */
    delay(1500);
}

static void vextOff(void)
{
    Wire.end();
    pinMode(SDA, ANALOG);
    pinMode(SCL, ANALOG);
    pinMode(PIN_DHT, ANALOG);
    pinMode(PIN_MHRD, ANALOG);
    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, HIGH);         /* corte */
}

/* Lectura cruda de registros I2C. Devuelve false si el dispositivo no responde. */
static bool i2cLeer(uint8_t addr, uint8_t reg, uint8_t *buf, uint8_t n)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    uint8_t got = Wire.requestFrom(addr, n);
    if (got != n) return false;
    for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
    return true;
}

static bool i2cEscribir(uint8_t addr, uint8_t reg, uint8_t val)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.write(val);
    return (Wire.endTransmission() == 0);
}

static void barridoI2C(void)
{
    Serial.println("  -- Barrido I2C --");
    int n = 0;
    for (uint8_t dir = 0x03; dir < 0x78; dir++) {
        Wire.beginTransmission(dir);
        if (Wire.endTransmission() == 0) {
            Serial.printf("     RESPONDE 0x%02X", dir);
            if (dir == 0x76 || dir == 0x77) Serial.print("  <-- BMP280");
            if (dir == 0x23)                Serial.print("  <-- BH1750 (ADDR a GND/aire)");
            if (dir == 0x5C)                Serial.print("  <-- BH1750 (ADDR a VCC)");
            Serial.println();
            n++;
        }
        delay(2);
    }
    if (n == 0) Serial.println("     NADA responde en el bus.");
}

static void examinarBmp280(void)
{
    uint8_t id = 0;
    Serial.println("  -- BMP280 a fondo --");

    if (!i2cLeer(BMP_ADDR, 0xD0, &id, 1)) {
        Serial.println("     No contesta al registro de ID. Fin del examen.");
        return;
    }
    Serial.printf("     ID del chip (reg 0xD0) = 0x%02X -> ", id);
    if      (id == 0x58) Serial.println("BMP280 autentico");
    else if (id == 0x60) Serial.println("es un BME280 (trae humedad)");
    else if (id == 0x56 || id == 0x57) Serial.println("BMP280 de muestra/preproduccion");
    else                 Serial.println("DESCONOCIDO: modulo falso o lectura corrupta");

    /* Tabla de calibracion de fabrica: 24 bytes desde 0x88. Nunca puede ser
     * todo ceros ni todo 0xFF en un chip sano. */
    uint8_t cal[24];
    if (i2cLeer(BMP_ADDR, 0x88, cal, 24)) {
        Serial.print("     Calibracion 0x88..0x9F:");
        int ceros = 0, unos = 0;
        for (int i = 0; i < 24; i++) {
            Serial.printf(" %02X", cal[i]);
            if (cal[i] == 0x00) ceros++;
            if (cal[i] == 0xFF) unos++;
        }
        Serial.println();
        if (ceros == 24 || unos == 24)
            Serial.println("     TABLA INVALIDA (todo 00 o todo FF): el chip no entrega datos.");
        else
            Serial.println("     Tabla con contenido: el chip responde de verdad.");
    } else {
        Serial.println("     No se pudo leer la tabla de calibracion.");
    }

    /* Medida forzada: osrs_t=1, osrs_p=1, modo forced (0x25). */
    if (!i2cEscribir(BMP_ADDR, 0xF4, 0x25)) {
        Serial.println("     No acepta la orden de medir (reg 0xF4).");
        return;
    }
    delay(50);

    uint8_t st = 0;
    i2cLeer(BMP_ADDR, 0xF3, &st, 1);
    Serial.printf("     Estado (0xF3) = 0x%02X %s\r\n", st,
                  (st & 0x08) ? "(midiendo todavia)" : "(medida lista)");

    uint8_t d[6];
    if (i2cLeer(BMP_ADDR, 0xF7, d, 6)) {
        uint32_t praw = ((uint32_t)d[0] << 12) | ((uint32_t)d[1] << 4) | (d[2] >> 4);
        uint32_t traw = ((uint32_t)d[3] << 12) | ((uint32_t)d[4] << 4) | (d[5] >> 4);
        Serial.printf("     ADC crudo -> presion = %lu (0x%05lX), temperatura = %lu (0x%05lX)\r\n",
                      (unsigned long)praw, (unsigned long)praw,
                      (unsigned long)traw, (unsigned long)traw);
        if (praw == 0x80000 && traw == 0x80000)
            Serial.println("     AMBOS en 0x80000 = valor de reset: el sensor NO esta midiendo.");
        else if (praw == 0 && traw == 0)
            Serial.println("     AMBOS en cero: lectura invalida.");
        else
            Serial.println("     Valores crudos plausibles: el sensor SI mide.");
    } else {
        Serial.println("     No se pudieron leer los registros de datos.");
    }
}

static void pruebaDht11(void)
{
    Serial.println("  -- DHT11 en GPIO5 --");
    pinMode(PIN_DHT, INPUT_PULLUP);
    delay(60);
    int altos = 0;
    for (int i = 0; i < 20; i++) { if (digitalRead(PIN_DHT)) altos++; delay(2); }

    pinMode(PIN_DHT, OUTPUT);
    digitalWrite(PIN_DHT, LOW);
    delay(20);
    digitalWrite(PIN_DHT, HIGH);
    delayMicroseconds(30);
    pinMode(PIN_DHT, INPUT_PULLUP);
    uint32_t t0 = micros();
    while (digitalRead(PIN_DHT) && (micros() - t0) < 500) { }
    bool contesta = (digitalRead(PIN_DHT) == 0);

    Serial.printf("     Reposo %d/20 en ALTO | pulso de arranque: %s\r\n",
                  altos, contesta ? "CONTESTA" : "NO contesta");
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  DIAGNOSTICO DE SENSORES - CubeCell HTCC-AB01           #");
    Serial.println("==========================================================");
    Serial.printf("[prueba de printf] %%f con 3.14 da esto -> '%.2f'\r\n", 3.14);
    Serial.println("Si sale vacio, el printf de esta plataforma no imprime floats.");
}

void loop()
{
    pasada++;
    Serial.printf("\r\n########## PASADA %lu (Vext acaba de encenderse) ##########\r\n",
                  (unsigned long)pasada);
    vextOn();
    Wire.begin();
    delay(50);

    Serial.printf("  Bateria: %u mV\r\n", getBatteryVoltage());
    barridoI2C();
    examinarBmp280();
    pruebaDht11();
    pinMode(PIN_MHRD, INPUT);
    delay(10);
    Serial.printf("  -- MH-RD: DO = %s --\r\n",
                  digitalRead(PIN_MHRD) ? "ALTO (seco)" : "BAJO (lluvia)");

    Serial.println("  [Vext APAGADO 8 s: la pasada siguiente dira si el sensor revive]");
    vextOff();
    delay(8000);
}
