/**
 * ============================================================================
 *  test_bh1750.ino  -  PRUEBA AISLADA DEL BH1750 (luz ambiente)
 * ============================================================================
 *  Sin LoRaWAN, sin librerias de terceros. Habla con el chip a comandos
 *  limpios para separar los casos que normalmente se confunden:
 *
 *    - No aparece en el bus        -> cableado, alimentacion o direccion
 *    - Aparece pero no entrega     -> el chip responde y no convierte
 *    - Entrega y el valor cambia   -> funciona
 *
 *  A diferencia del BMP280, el BH1750 no tiene mapa de registros: se le manda
 *  un codigo de operacion y despues se leen dos bytes con el resultado.
 *
 *  CONEXIONES
 *    VCC  -> Ve
 *    GND  -> GND
 *    SCL  -> SCL      (compartido con el BMP280)
 *    SDA  -> SDA      (compartido con el BMP280)
 *    ADDR -> sin conectar o a GND  (direccion 0x23; a VCC seria 0x5C)
 *
 *  COMO SE PRUEBA
 *    Tapa el sensor con la mano: los lux deben desplomarse.
 *    Acercale una linterna o el movil: deben dispararse.
 *    Si el numero no se mueve, el chip no esta midiendo.
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200.
 * ============================================================================
 */
#include "Arduino.h"
#include <Wire.h>

/* Codigos de operacion del BH1750 */
#define BH_POWER_DOWN   0x00
#define BH_POWER_ON     0x01
#define BH_RESET        0x07
#define BH_CONT_HIGH    0x10      /* continuo, resolucion 1 lx, ~120 ms */
#define BH_ONE_HIGH     0x20      /* puntual, 1 lx; se apaga solo al acabar */

#define PERIODO_MS      500
#define SATURADO        0xFFFF

static uint8_t  dirBh = 0;
static uint32_t luxMin = 0xFFFFFFFF, luxMax = 0, lecturas = 0;

static bool mandarOpcode(uint8_t op)
{
    Wire.beginTransmission(dirBh);
    Wire.write(op);
    return (Wire.endTransmission() == 0);
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  PRUEBA AISLADA DEL BH1750  (luz ambiente)             #");
    Serial.println("==========================================================");
    Serial.println("  VCC -> Ve | GND -> GND | SCL -> SCL | SDA -> SDA");
    Serial.println("  ADDR sin conectar o a GND = 0x23   |   a VCC = 0x5C");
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
            if (a == 0x76 || a == 0x77) Serial.print("   <-- BMP280");
            if (a == 0x23) { Serial.print("   <-- BH1750 (ADDR a GND o al aire)"); dirBh = a; }
            if (a == 0x5C) { Serial.print("   <-- BH1750 (ADDR a VCC)");           dirBh = a; }
            Serial.println();
            hallados++;
        }
        delay(2);
    }
    if (hallados == 0) Serial.println("     NADA responde en el bus.");

    if (!dirBh) {
        Serial.println("  -> El BH1750 no aparece en el bus.");
        Serial.println("     Revisa VCC en Ve, GND comun, y que SDA y SCL no esten");
        Serial.println("     cruzados. Si el BMP280 si aparece, el bus funciona y el");
        Serial.println("     problema esta en los cables de este modulo.");
        return;
    }

    Serial.printf("  Chip localizado en 0x%02X: ", dirBh);
    bool ok = mandarOpcode(BH_POWER_ON);
    Serial.println(ok ? "acepta los comandos" : "NO acepta los comandos");

    Serial.println("----------------------------------------------------------");
    Serial.println("  Modo PUNTUAL: cada lectura enciende el chip, mide una vez");
    Serial.println("  y lo deja apagado. Asi ninguna medida arrastra el estado");
    Serial.println("  de la anterior, que es lo que hace que se quede enganchado");
    Serial.println("  despues de saturar con luz fuerte.");
    Serial.println("");
    Serial.println("  Tapa el sensor y luego alumbralo. Debe seguirte en ambos");
    Serial.println("  sentidos, y volver a bajar al retirar la luz.");
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    if (!dirBh) { delay(5000); return; }

    /* Ciclo puntual completo: encender, resetear el registro de datos,
     * lanzar UNA conversion, esperar a que termine y leer. El chip se apaga
     * solo al acabar, asi que la siguiente lectura empieza limpia. */
    mandarOpcode(BH_POWER_ON);
    delay(5);
    mandarOpcode(BH_RESET);          /* borra el dato anterior */
    delay(5);
    if (!mandarOpcode(BH_ONE_HIGH)) {
        Serial.println("  No acepta la orden de medir. Se perdio el bus.");
        delay(PERIODO_MS);
        return;
    }
    delay(200);                      /* conversion en alta resolucion */

    if (Wire.requestFrom(dirBh, (uint8_t)2) != 2) {
        Serial.println("  No devuelve los 2 bytes. Se perdio el bus.");
        delay(PERIODO_MS);
        return;
    }
    uint8_t hi = Wire.read();
    uint8_t lo = Wire.read();
    uint16_t crudo = ((uint16_t)hi << 8) | lo;

    /* En modo alta resolucion, lux = crudo / 1.2. Se hace con enteros. */
    uint32_t lux = ((uint32_t)crudo * 10UL) / 12UL;

    lecturas++;
    if (lux < luxMin) luxMin = lux;
    if (lux > luxMax) luxMax = lux;

    Serial.printf("  Crudo 0x%04X (%u)  ->  %lu lux   | rango visto %lu a %lu%s\r\n",
                  crudo, crudo, (unsigned long)lux,
                  (unsigned long)luxMin, (unsigned long)luxMax,
                  (crudo == SATURADO) ? "   *** SATURADO ***" : "");

    if (lecturas >= 20) {
        Serial.print("     ");
        if (luxMax == luxMin) {
            Serial.println("El valor NO se ha movido nunca: el chip no esta midiendo.");
        } else if (luxMax - luxMin < 20) {
            Serial.println("Apenas varia. Tapalo y alumbralo para forzar el cambio.");
        } else {
            Serial.printf("CORRECTO. Responde a la luz (%lu lux de recorrido).\r\n",
                          (unsigned long)(luxMax - luxMin));
        }
    }

    delay(PERIODO_MS);
}
