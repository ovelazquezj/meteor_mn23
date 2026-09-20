/**
 * ============================================================================
 *  test_dht11.ino  -  PRUEBA AISLADA DEL DHT11 (temperatura y humedad)
 * ============================================================================
 *  Sin LoRaWAN, sin otros sensores. Lanza el arranque del protocolo, graba
 *  todos los flancos de la linea y decodifica los 40 bits, mostrando tambien
 *  la trama cruda para que el dato se pueda juzgar sin fiarse del veredicto.
 *
 *  CONEXIONES
 *    Modulo de 3 patas:  VCC -> Ve | DATA -> GPIO5 | GND -> GND
 *    Sensor de 4 patas:  1 -> Ve | 2 -> GPIO5 | 3 sin conectar | 4 -> GND
 *                        mas resistencia de 10 kOhm entre la pata 1 y la 2
 *    Ve    = header izquierdo, 4a posicion desde el USB
 *    GPIO5 = header izquierdo, 9a posicion desde el USB
 *
 *  LECCION APRENDIDA (2026-09-20)
 *    Una version anterior de este sketch comprobaba, justo antes de cada
 *    arranque, si el pin podia bajar la linea y si habia pull-up. Esos pulsos
 *    cortos DESCONCIERTAN al DHT11 y hacia que no contestara nunca, lo que
 *    parecia un sensor averiado. No lo estaba.
 *
 *    Regla: el DHT11 necesita la linea en reposo alto y quieta antes del
 *    pulso de arranque. Las comprobaciones electricas se hacen una sola vez
 *    al inicio, nunca dentro del ciclo de lectura.
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200.
 * ============================================================================
 */
#include "Arduino.h"

#define PIN_DHT       GPIO5
#define MAX_FLANCOS   120
#define VENTANA_US    6000UL
#define REPOSO_MS     1000        /* linea quieta antes del arranque */
#define PERIODO_MS    2000        /* el DHT11 exige >= 1 s entre lecturas */

static uint16_t durUs[MAX_FLANCOS];
static uint8_t  nivel[MAX_FLANCOS];
static uint32_t intentos = 0, exitos = 0;

/* ---------------------------------------------------------------------------
 *  Comprobaciones electricas. SOLO se llaman una vez, desde setup().
 * ------------------------------------------------------------------------- */
static void comprobacionesElectricas(void)
{
    pinMode(PIN_DHT, INPUT);
    uint32_t tb = micros();
    volatile int basura = 0;
    for (int i = 0; i < 1000; i++) basura += digitalRead(PIN_DHT);
    uint32_t dtb = micros() - tb;
    Serial.printf("  Velocidad de lectura: %lu ns por digitalRead -> %s\r\n",
                  (unsigned long)dtb,
                  (dtb > 10000UL) ? "DEMASIADO LENTO" : "suficiente");

    pinMode(PIN_DHT, OUTPUT);
    digitalWrite(PIN_DHT, LOW);
    delayMicroseconds(500);
    int bajo = digitalRead(PIN_DHT);
    pinMode(PIN_DHT, INPUT);
    delayMicroseconds(500);
    int sube = digitalRead(PIN_DHT);

    Serial.printf("  Se deja bajar: %s | pull-up externa: %s\r\n",
                  bajo ? "NO (revisa si DATA esta en VCC)" : "si",
                  sube ? "si" : "NO (falta resistencia o alimentacion)");
}

/* ---------------------------------------------------------------------------
 *  Una lectura completa: reposo, arranque, captura y decodificacion.
 * ------------------------------------------------------------------------- */
static void leerDht11(void)
{
    /* Reposo: la linea alta y sin que nadie la toque. */
    pinMode(PIN_DHT, INPUT);
    delay(REPOSO_MS);

    /* Arranque: bajar >= 18 ms y soltar. */
    pinMode(PIN_DHT, OUTPUT);
    digitalWrite(PIN_DHT, LOW);
    delay(20);
    pinMode(PIN_DHT, INPUT);

    /* Captura de flancos. */
    int n = 0;
    uint32_t t0 = micros(), tPrev = t0;
    int ultimo = digitalRead(PIN_DHT);
    while ((micros() - t0) < VENTANA_US && n < MAX_FLANCOS) {
        int actual = digitalRead(PIN_DHT);
        if (actual != ultimo) {
            uint32_t ahora = micros();
            uint32_t d = ahora - tPrev;
            if (d > 65535UL) d = 65535UL;
            durUs[n] = (uint16_t)d;
            nivel[n] = (uint8_t)ultimo;
            n++; ultimo = actual; tPrev = ahora;
        }
    }

    Serial.printf("  Flancos: %d", n);
    if (n == 0) {
        Serial.println("  -> silencio absoluto, el sensor no contesta.");
        return;
    }

    /* Trama cruda, los primeros flancos. */
    Serial.print("  |");
    int lim = (n < 10) ? n : 10;
    for (int i = 0; i < lim; i++)
        Serial.printf(" %s%u", nivel[i] ? "H" : "L", durUs[i]);
    Serial.println();

    /* Localizar el preambulo: un BAJO de ~80 us seguido de un ALTO de ~80 us.
     * Los bits empiezan justo despues. */
    int inicio = -1;
    for (int i = 0; i + 1 < n; i++) {
        if (nivel[i] == 0 && durUs[i] >= 55 && durUs[i] <= 115 &&
            nivel[i + 1] == 1 && durUs[i + 1] >= 55 && durUs[i + 1] <= 125) {
            inicio = i + 2;
            break;
        }
    }
    if (inicio < 0) {
        Serial.println("     -> No se encontro el preambulo de 80+80 us.");
        return;
    }

    /* Decodificar: pares BAJO + ALTO. El ancho del ALTO da el bit. */
    uint8_t datos[5] = { 0 };
    int bits = 0;
    for (int i = inicio; i + 1 < n && bits < 40; i += 2) {
        if (nivel[i] != 0 || nivel[i + 1] != 1) break;
        int bit = (durUs[i + 1] > 45) ? 1 : 0;   /* ~25 us = 0, ~70 us = 1 */
        datos[bits / 8] = (uint8_t)((datos[bits / 8] << 1) | bit);
        bits++;
    }

    if (bits < 40) {
        Serial.printf("     -> Trama incompleta: %d bits de 40.\r\n", bits);
        return;
    }

    Serial.printf("     Bytes: %02X %02X %02X %02X %02X  ->  ",
                  datos[0], datos[1], datos[2], datos[3], datos[4]);
    uint8_t suma = datos[0] + datos[1] + datos[2] + datos[3];
    if (suma != datos[4]) {
        Serial.printf("checksum NO cuadra (calculado %02X)\r\n", suma);
        return;
    }

    exitos++;
    Serial.printf("Humedad %u.%u %%HR   Temperatura %u.%u C\r\n",
                  datos[0], datos[1], datos[2], datos[3]);
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  PRUEBA AISLADA DEL DHT11                              #");
    Serial.println("==========================================================");
    Serial.println("  VCC -> Ve | DATA -> GPIO5 | GND -> GND");

    /* Corte largo de alimentacion antes de nada. El reinicio de la placa solo
     * quita Vext un instante, y el condensador de desacoplo del modulo puede
     * mantenerlo vivo lo suficiente para que un sensor colgado siga colgado.
     * Cinco segundos lo descargan del todo y fuerzan un arranque limpio. */
    pinMode(PIN_DHT, ANALOG);             /* soltar la linea de datos */
    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, HIGH);             /* Vext APAGADO */
    Serial.println("  Cortando la alimentacion 5 s para descargar el modulo...");
    delay(5000);

    digitalWrite(Vext, LOW);              /* Vext ENCENDIDO, activo en bajo */
    Serial.println("  Alimentacion restablecida.");
    delay(2000);                          /* el DHT11 tarda ~1 s en arrancar */
    Serial.printf("  Bateria: %u mV\r\n", getBatteryVoltage());

    comprobacionesElectricas();

    Serial.println("----------------------------------------------------------");
    Serial.println("  A partir de aqui, solo el protocolo. Sin pulsos extra.");
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    intentos++;
    Serial.printf("\r\n[%lu/%lu aciertos] ", (unsigned long)exitos, (unsigned long)intentos - 1);
    leerDht11();
    delay(PERIODO_MS);
}
