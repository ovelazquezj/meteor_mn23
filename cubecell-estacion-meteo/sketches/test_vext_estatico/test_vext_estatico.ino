/**
 * ============================================================================
 *  test_vext_estatico.ino  -  VEXT ENCENDIDO Y NADA MAS
 * ============================================================================
 *  Enciende Vext y deja GPIO1 en alta impedancia, sin tocarlo jamas. Sirve
 *  para observar los LEDs del modulo sin que el software interfiera.
 *
 *  POR QUE
 *    Los sketches de prueba anteriores fuerzan GPIO1 como salida cada pocos
 *    segundos para medir tiempos. Si al modulo le falta el retorno de masa,
 *    su corriente vuelve por el pin DO y los LEDs se encienden justo en esos
 *    instantes: parecen parpadear, pero lo esta causando la propia medida.
 *    Aqui no hay nada que pueda provocar eso.
 *
 *  COMO SE INTERPRETA (mirando los LEDs del modulo, no el monitor)
 *    PWR-LED encendido FIJO
 *        -> alimentacion y masa correctas. El modulo esta sano.
 *    PWR-LED APAGADO del todo
 *        -> no le llega alimentacion o le falta GND. Revisa esos dos cables.
 *    PWR-LED sigue PARPADEANDO
 *        -> el riel se desploma por si solo. Ahi si el modulo esta dañado.
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200.
 * ============================================================================
 */
#include "Arduino.h"

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  VEXT ESTATICO - observa los LEDs del modulo           #");
    Serial.println("==========================================================");

    /* GPIO1 en alta impedancia y ahi se queda. Nadie lo vuelve a tocar. */
    pinMode(GPIO1, ANALOG);

    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);          /* Vext ENCENDIDO, activo en bajo */

    Serial.println("[info] Vext ENCENDIDO de forma permanente.");
    Serial.println("[info] GPIO1 en alta impedancia. El software no toca nada mas.");
    Serial.println("");
    Serial.println("  Mira ahora los LEDs del modulo comparador:");
    Serial.println("    PWR fijo        -> alimentacion y masa OK, modulo sano");
    Serial.println("    PWR apagado     -> falta VCC o falta GND");
    Serial.println("    PWR parpadeando -> el modulo esta dañado");
    Serial.println("");
    Serial.println("  Prueba tambien a mojar la placa: el LED de DO deberia");
    Serial.println("  cambiar de estado si el comparador funciona.");
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    /* Latido para saber que la placa sigue viva. No toca ningun pin. */
    Serial.printf("  [%lu s] Vext sigue encendido. Observa los LEDs.\r\n",
                  (unsigned long)(millis() / 1000));
    delay(5000);
}
