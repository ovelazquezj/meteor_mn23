/**
 * ============================================================================
 *  test_mhrd_ao.ino  -  MEDIDA DIRECTA DE LA SALIDA ANALOGICA AO DEL MH-RD
 * ============================================================================
 *  PRUEBA TEMPORAL DE DIAGNOSTICO. No dejes este cableado puesto.
 *
 *  Las pruebas indirectas sobre DO llegaron a su limite: sabemos que la linea
 *  esta conectada y que el modulo la mantiene en ALTO, pero no por que el
 *  comparador no dispara. Esto lo resuelve mirando la senal ANTES del
 *  comparador.
 *
 *  CABLEADO SOLO PARA ESTA PRUEBA
 *    Comparador VCC ->  Ve / VEXT
 *    Comparador GND ->  GND
 *    Comparador AO  ->  ADC          <-- temporal, se quita al terminar
 *    Comparador DO  ->  GPIO1        (se puede dejar)
 *
 *  AVISO: mientras AO este en el pin ADC, la lectura de bateria NO es valida.
 *  Es el efecto que ya diagnosticamos: ese pin comparte pista con el divisor
 *  que mide la bateria. Es inofensivo y temporal, pero al acabar hay que
 *  desconectar AO y volver a subir el firmware de la estacion.
 *
 *  QUE SIGNIFICA EL RESULTADO
 *    - El valor CAMBIA mucho entre seco y mojado
 *        -> la placa sensora y su divisor funcionan. El fallo esta en el
 *           comparador o en el potenciometro.
 *    - El valor NO se mueve al mojar
 *        -> la senal no llega desde la placa. Revisa los dos cables de la
 *           placa al conector de 2 vias, o la placa esta dañada.
 *
 *  Subir con la misma placa y opciones que el sketch principal. 115200.
 * ============================================================================
 */
#include "Arduino.h"

#define PIN_AO        ADC
#define PIN_DO        GPIO1
#define PERIODO_MS    500

static uint16_t vMin = 0xFFFF;
static uint16_t vMax = 0;
static uint32_t n    = 0;

void setup()
{
    Serial.begin(115200);
    delay(400);
    Serial.println("\r\n==========================================================");
    Serial.println("#  MEDIDA DIRECTA DE AO  (prueba temporal)                #");
    Serial.println("==========================================================");
    Serial.println("  AO -> ADC (temporal) | DO -> GPIO1 | VCC -> Ve | GND -> GND");
    Serial.println("");
    Serial.println("  AVISO: con AO en el pin ADC la lectura de bateria no vale.");
    Serial.println("  Al terminar, desconecta AO y vuelve a subir cubecell_meteo.");
    Serial.println("----------------------------------------------------------");

    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);              /* activo en bajo */
    Serial.println("[info] Vext encendido. Esperando 1500 ms.");
    delay(1500);

    /* Dejar el control del divisor de bateria en alta impedancia para que
     * cargue lo menos posible el nodo que vamos a medir. */
    pinMode(VBAT_ADC_CTL, INPUT);

    Serial.println("");
    Serial.println("  Moja la placa y observa la columna mV. Luego secala.");
    Serial.println("  Lo que importa NO es el valor absoluto, sino que SE MUEVA.");
    Serial.println("----------------------------------------------------------");
}

void loop()
{
    /* Promediar para quitar ruido. */
    uint32_t acc = 0;
    for (int i = 0; i < 16; i++) { acc += analogReadmV(PIN_AO); delay(2); }
    uint16_t mv = (uint16_t)(acc / 16);

    uint32_t accRaw = 0;
    for (int i = 0; i < 16; i++) { accRaw += analogRead(PIN_AO); delay(2); }
    uint16_t raw = (uint16_t)(accRaw / 16);

    if (mv < vMin) vMin = mv;
    if (mv > vMax) vMax = mv;
    n++;

    pinMode(PIN_DO, INPUT);
    int doVal = digitalRead(PIN_DO);

    uint16_t rango = (vMax > vMin) ? (vMax - vMin) : 0;

    Serial.printf("  AO = %4u mV (crudo %4u) | DO = %s | rango visto %u mV (min %u, max %u)\r\n",
                  mv, raw, doVal ? "ALTO" : "BAJO", rango, vMin, vMax);

    /* Veredicto solo cuando ya hay historial suficiente. */
    if (n >= 10) {
        if (rango < 100) {
            Serial.println("      -> AO practicamente CLAVADO. La placa sensora no esta");
            Serial.println("         llegando al comparador, o esta dañada. Revisa los dos");
            Serial.println("         cables de la placa al conector de 2 vias del modulo.");
        } else {
            Serial.println("      -> AO SE MUEVE. La placa y su divisor funcionan: el fallo");
            Serial.println("         esta en el comparador o en el ajuste del potenciometro.");
        }
    }

    delay(PERIODO_MS);
}
