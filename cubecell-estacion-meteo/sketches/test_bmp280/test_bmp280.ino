/**
 * ============================================================================
 *  test_bmp280.ino  -  PRUEBA AISLADA DEL BMP280 (presion y temperatura)
 * ============================================================================
 *  Sin LoRaWAN, sin librerias de terceros. Habla con el chip a registro
 *  limpio para poder distinguir con precision entre estos casos:
 *
 *    - No aparece en el bus            -> cableado o alimentacion
 *    - Aparece pero el ID no cuadra    -> modulo falso o lectura corrupta
 *    - ID bueno y calibracion valida   -> el interfaz digital funciona
 *    - Convierte de verdad?            -> se mira el ADC crudo, que en reposo
 *                                         vale 0x80000. Si se queda ahi, el
 *                                         sensor no esta midiendo.
 *    - Y si mide, se aplica la formula de compensacion de Bosch para dar
 *      grados y hectopascales reales.
 *
 *  CONEXIONES
 *    VCC -> Ve     (header izquierdo, 4a posicion desde el USB)
 *    GND -> GND
 *    SCL -> SCL    (header izquierdo, 6a posicion desde el USB)
 *    SDA -> SDA    (header izquierdo, 7a posicion desde el USB)
 *    Modulos de 6 pines, ademas: CSB -> Ve (selecciona I2C), SDO -> GND (0x76)
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200.
 * ============================================================================
 */
#include "Arduino.h"
#include <Wire.h>

#define PERIODO_MS   2000

static uint8_t  dirBmp = 0;          /* 0x76 o 0x77, la que responda */
static bool     calibOk = false;

/* Coeficientes de calibracion de fabrica. */
static uint16_t dig_T1, dig_P1;
static int16_t  dig_T2, dig_T3, dig_P2, dig_P3, dig_P4, dig_P5,
                dig_P6, dig_P7, dig_P8, dig_P9;
static int32_t  t_fine;

static bool leerReg(uint8_t reg, uint8_t *buf, uint8_t n)
{
    Wire.beginTransmission(dirBmp);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(dirBmp, n) != n) return false;
    for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
    return true;
}

static bool escribirReg(uint8_t reg, uint8_t val)
{
    Wire.beginTransmission(dirBmp);
    Wire.write(reg);
    Wire.write(val);
    return (Wire.endTransmission() == 0);
}

/* ---- Compensacion oficial de Bosch, en aritmetica entera ---- */
static int32_t compensarT(int32_t adcT)      /* devuelve centesimas de grado */
{
    int32_t v1 = ((((adcT >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
    int32_t v2 = (((((adcT >> 4) - ((int32_t)dig_T1)) *
                    ((adcT >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
    t_fine = v1 + v2;
    return (t_fine * 5 + 128) >> 8;
}

static uint32_t compensarP(int32_t adcP)     /* devuelve Pa en formato Q24.8 */
{
    int64_t v1 = ((int64_t)t_fine) - 128000;
    int64_t v2 = v1 * v1 * (int64_t)dig_P6;
    v2 = v2 + ((v1 * (int64_t)dig_P5) << 17);
    v2 = v2 + (((int64_t)dig_P4) << 35);
    v1 = ((v1 * v1 * (int64_t)dig_P3) >> 8) + ((v1 * (int64_t)dig_P2) << 12);
    v1 = (((((int64_t)1) << 47) + v1)) * ((int64_t)dig_P1) >> 33;
    if (v1 == 0) return 0;
    int64_t p = 1048576 - adcP;
    p = (((p << 31) - v2) * 3125) / v1;
    v1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    v2 = (((int64_t)dig_P8) * p) >> 19;
    p = ((p + v1 + v2) >> 8) + (((int64_t)dig_P7) << 4);
    return (uint32_t)p;
}

static bool cargarCalibracion(void)
{
    uint8_t c[24];
    if (!leerReg(0x88, c, 24)) return false;

    int ceros = 0, unos = 0;
    for (int i = 0; i < 24; i++) { if (c[i] == 0x00) ceros++; if (c[i] == 0xFF) unos++; }
    Serial.print("  Calibracion 0x88..0x9F:");
    for (int i = 0; i < 24; i++) Serial.printf(" %02X", c[i]);
    Serial.println();
    if (ceros == 24 || unos == 24) {
        Serial.println("     -> TABLA INVALIDA. El chip no entrega sus coeficientes.");
        return false;
    }

    dig_T1 = (uint16_t)(c[1]  << 8 | c[0]);
    dig_T2 = (int16_t) (c[3]  << 8 | c[2]);
    dig_T3 = (int16_t) (c[5]  << 8 | c[4]);
    dig_P1 = (uint16_t)(c[7]  << 8 | c[6]);
    dig_P2 = (int16_t) (c[9]  << 8 | c[8]);
    dig_P3 = (int16_t) (c[11] << 8 | c[10]);
    dig_P4 = (int16_t) (c[13] << 8 | c[12]);
    dig_P5 = (int16_t) (c[15] << 8 | c[14]);
    dig_P6 = (int16_t) (c[17] << 8 | c[16]);
    dig_P7 = (int16_t) (c[19] << 8 | c[18]);
    dig_P8 = (int16_t) (c[21] << 8 | c[20]);
    dig_P9 = (int16_t) (c[23] << 8 | c[22]);
    Serial.println("     -> Coeficientes cargados.");
    return true;
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  PRUEBA AISLADA DEL BMP280                             #");
    Serial.println("==========================================================");
    Serial.println("  VCC -> Ve | GND -> GND | SCL -> SCL | SDA -> SDA");
    Serial.println("  6 pines: CSB -> Ve (modo I2C), SDO -> GND (direccion 0x76)");
    Serial.println("----------------------------------------------------------");

    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);          /* Vext ENCENDIDO, activo en bajo */
    delay(1500);
    Serial.printf("  Bateria: %u mV\r\n", getBatteryVoltage());

    Wire.begin();
    delay(50);

    /* ---- Barrido del bus ---- */
    Serial.println("  Barrido I2C:");
    int hallados = 0;
    for (uint8_t a = 0x03; a < 0x78; a++) {
        Wire.beginTransmission(a);
        if (Wire.endTransmission() == 0) {
            Serial.printf("     responde 0x%02X", a);
            if (a == 0x76 || a == 0x77) { Serial.print("   <-- BMP280"); dirBmp = a; }
            if (a == 0x23 || a == 0x5C)   Serial.print("   <-- BH1750");
            Serial.println();
            hallados++;
        }
        delay(2);
    }
    if (hallados == 0) Serial.println("     NADA responde en el bus.");

    if (!dirBmp) {
        Serial.println("  -> El BMP280 no aparece. Revisa SDA y SCL (no los cruces),");
        Serial.println("     VCC en Ve, GND comun, y en modulos de 6 pines que CSB");
        Serial.println("     este en alto para seleccionar I2C.");
        return;
    }

    /* ---- Identidad del chip ---- */
    uint8_t id = 0;
    if (leerReg(0xD0, &id, 1)) {
        Serial.printf("  ID del chip (0xD0) = 0x%02X -> ", id);
        if      (id == 0x58) Serial.println("BMP280 autentico");
        else if (id == 0x60) Serial.println("es un BME280 (trae ademas humedad)");
        else                 Serial.println("DESCONOCIDO: clon o lectura corrupta");
    }

    calibOk = cargarCalibracion();
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    if (!dirBmp) { delay(5000); return; }

    /* Medida forzada: sobremuestreo x1 en ambos, modo forced. */
    if (!escribirReg(0xF4, 0x25)) {
        Serial.println("  No acepta la orden de medir (0xF4). Se perdio el bus.");
        delay(PERIODO_MS);
        return;
    }
    delay(50);

    uint8_t d[6];
    if (!leerReg(0xF7, d, 6)) {
        Serial.println("  No se pudieron leer los registros de datos.");
        delay(PERIODO_MS);
        return;
    }

    int32_t praw = ((int32_t)d[0] << 12) | ((int32_t)d[1] << 4) | (d[2] >> 4);
    int32_t traw = ((int32_t)d[3] << 12) | ((int32_t)d[4] << 4) | (d[5] >> 4);

    Serial.printf("  ADC crudo: presion %ld (0x%05lX), temperatura %ld (0x%05lX)",
                  (long)praw, (long)praw, (long)traw, (long)traw);

    if (praw == 0x80000 && traw == 0x80000) {
        Serial.println("\r\n     -> AMBOS en 0x80000, que es el valor de reset.");
        Serial.println("        El chip habla pero NO esta convirtiendo: sensor averiado.");
        delay(PERIODO_MS);
        return;
    }
    Serial.println("   <-- valores reales, el sensor mide");

    if (!calibOk) {
        Serial.println("     (sin calibracion valida no se pueden convertir a unidades)");
        delay(PERIODO_MS);
        return;
    }

    int32_t  tc  = compensarT(traw);           /* centesimas de grado */
    uint32_t pq  = compensarP(praw);           /* Pa en Q24.8 */
    uint32_t pPa = pq >> 8;                    /* Pa enteros */

    Serial.printf("     -> Temperatura %ld.%02ld C   Presion %lu.%02lu hPa\r\n",
                  (long)(tc / 100), (long)(tc < 0 ? -(tc % 100) : tc % 100),
                  (unsigned long)(pPa / 100), (unsigned long)(pPa % 100));
    Serial.println("        A 1900 m de altitud lo normal ronda 800 a 810 hPa.");

    delay(PERIODO_MS);
}
