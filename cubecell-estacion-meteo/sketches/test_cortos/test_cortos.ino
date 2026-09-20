/**
 * ============================================================================
 *  test_cortos.ino  -  BUSCA CONTACTOS INDESEADOS ENTRE PINES
 * ============================================================================
 *  El DHT11 dejo de responder justo al cablear el BH1750, pero su LED sigue
 *  encendido (luego VCC y GND estan bien) y GPIO5 tiene pull-up y se deja
 *  bajar (luego DATA esta conectado a algo alimentado).
 *
 *  Queda por descartar que dos pines se esten tocando. Este sketch gobierna
 *  GPIO5 y mira si algun otro pin lo sigue. Si uno copia el movimiento, esos
 *  dos estan unidos, y eso explicaria que el protocolo no funcione.
 *
 *  Tambien mide la fuerza del pull-up de cada pin, que ayuda a saber que hay
 *  colgado de el.
 *
 *  No hace falta cambiar ningun cable. Subir y mirar la salida.
 * ============================================================================
 */
#include "Arduino.h"

#define TIMEOUT_US   20000UL
#define SIN_RESP     0xFFFFFFFFUL

/* Pines que vamos a vigilar mientras movemos GPIO5. */
static const uint8_t pines[]  = { GPIO0, GPIO1, GPIO2, GPIO3, GPIO4, SDA, SCL };
static const char*   nombres[] = { "GPIO0","GPIO1","GPIO2","GPIO3","GPIO4","SDA","SCL" };
#define NPINES (sizeof(pines)/sizeof(pines[0]))

/* Todos los vigilados en alta impedancia. pinMode es una macro que pega
 * tokens, asi que hay que escribirlos uno a uno. */
static void ponerVigiladosEnEntrada(void)
{
    pinMode(GPIO0, INPUT);
    pinMode(GPIO1, INPUT);
    pinMode(GPIO2, INPUT);
    pinMode(GPIO3, INPUT);
    pinMode(GPIO4, INPUT);
    pinMode(SDA,   INPUT);
    pinMode(SCL,   INPUT);
}

/* Cuanto tarda un pin en volver a ALTO tras forzarlo a BAJO y soltarlo.
 * Da una idea de la resistencia que lo sube. */
static uint32_t subida(uint8_t pin)
{
    uint32_t t0 = micros();
    while (digitalRead(pin) == 0) {
        if (micros() - t0 > TIMEOUT_US) return SIN_RESP;
    }
    uint32_t dt = micros() - t0;
    return (dt > TIMEOUT_US) ? SIN_RESP : dt;
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  BUSQUEDA DE CONTACTOS INDESEADOS ENTRE PINES          #");
    Serial.println("==========================================================");

    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);          /* Vext ENCENDIDO */
    delay(2000);
    Serial.printf("  Bateria: %u mV\r\n", getBatteryVoltage());
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    /* ---- 1. Estado en reposo de cada pin ---- */
    ponerVigiladosEnEntrada();
    pinMode(GPIO5, INPUT);
    delay(20);
    Serial.println("\r\n  Reposo (todos en alta impedancia):");
    Serial.print("    GPIO5=");
    Serial.print(digitalRead(GPIO5) ? "ALTO" : "BAJO");
    for (unsigned i = 0; i < NPINES; i++)
        Serial.printf("  %s=%s", nombres[i], digitalRead(pines[i]) ? "ALTO" : "BAJO");
    Serial.println();

    /* ---- 2. Gobernar GPIO5 y ver quien lo sigue ---- */
    ponerVigiladosEnEntrada();
    pinMode(GPIO5, OUTPUT);

    digitalWrite(GPIO5, LOW);
    delayMicroseconds(500);
    int conBajo[NPINES];
    for (unsigned i = 0; i < NPINES; i++) conBajo[i] = digitalRead(pines[i]);

    digitalWrite(GPIO5, HIGH);
    delayMicroseconds(500);
    int conAlto[NPINES];
    for (unsigned i = 0; i < NPINES; i++) conAlto[i] = digitalRead(pines[i]);

    pinMode(GPIO5, INPUT);

    Serial.println("  Moviendo GPIO5, quien lo sigue:");
    int culpables = 0;
    for (unsigned i = 0; i < NPINES; i++) {
        if (conBajo[i] == 0 && conAlto[i] == 1) {
            Serial.printf("    *** %s SIGUE a GPIO5 -> estan unidos ***\r\n", nombres[i]);
            culpables++;
        }
    }
    if (culpables == 0)
        Serial.println("    Ninguno. No hay contacto entre GPIO5 y los demas.");

    /* ---- 3. Fuerza del pull-up de cada pin ---- */
    Serial.println("  Tiempo de subida (pull-up mas firme = numero mas bajo):");
    pinMode(GPIO5, OUTPUT); digitalWrite(GPIO5, LOW); delayMicroseconds(200);
    pinMode(GPIO5, INPUT);
    uint32_t t5 = subida(GPIO5);
    Serial.print("    GPIO5 = ");
    if (t5 == SIN_RESP) Serial.print("no sube (sin pull-up)"); else Serial.printf("%lu us", (unsigned long)t5);
    Serial.println("    <- aqui va DATA del DHT11");

    pinMode(SDA, OUTPUT); digitalWrite(SDA, LOW); delayMicroseconds(200);
    pinMode(SDA, INPUT);
    uint32_t tsda = subida(SDA);
    Serial.print("    SDA   = ");
    if (tsda == SIN_RESP) Serial.print("no sube"); else Serial.printf("%lu us", (unsigned long)tsda);
    Serial.println();

    pinMode(SCL, OUTPUT); digitalWrite(SCL, LOW); delayMicroseconds(200);
    pinMode(SCL, INPUT);
    uint32_t tscl = subida(SCL);
    Serial.print("    SCL   = ");
    if (tscl == SIN_RESP) Serial.print("no sube"); else Serial.printf("%lu us", (unsigned long)tscl);
    Serial.println();

    delay(4000);
}
