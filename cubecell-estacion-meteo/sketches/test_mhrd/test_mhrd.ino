/**
 * ============================================================================
 *  test_mhrd.ino  -  PRUEBA AISLADA DEL SENSOR DE LLUVIA MH-RD
 * ============================================================================
 *  Sketch de banco de pruebas. Sin LoRaWAN, sin otros sensores. Solo mira la
 *  salida digital DO del modulo comparador y te dice, en tiempo real, si el
 *  cableado esta bien y si el sensor conmuta al mojarse.
 *
 *  CONEXIONES
 *    Placa sensora  ->  las dos vias del comparador (sin polaridad)
 *    Comparador VCC ->  Ve / VEXT   (header izquierdo, 4a posicion desde USB)
 *    Comparador GND ->  GND         (header izquierdo, 1a o 5a posicion)
 *    Comparador DO  ->  GPIO1       (header derecho, 10a posicion desde USB)
 *    Comparador AO  ->  SIN CONECTAR (comparte pista con la medida de bateria)
 *
 *  COMO SE USA
 *    1. Sube el sketch y abre el monitor a 115200.
 *    2. Con la placa SECA, mira el veredicto. Debe decir "seco".
 *    3. Moja la placa con unas gotas. DO debe conmutar a LLUVIA en el acto.
 *    4. Secala. Debe volver a seco.
 *    5. Si no conmuta, gira despacio el potenciometro del comparador hasta
 *       que lo haga, y repite los pasos 2 a 4.
 *
 *  COMO DETECTA UN CABLE SUELTO
 *    Cada muestra se lee dos veces, con la resistencia interna de pull-up
 *    activada y sin ella. Un modulo conectado y alimentado GOBIERNA la linea,
 *    asi que las dos lecturas coinciden siempre. Un pin al aire sigue al
 *    pull-up: da ALTO con el y valores inestables sin el. Por eso el sketch
 *    puede distinguir "seco" de "cable desconectado", cosa que el firmware de
 *    la estacion no hace.
 *
 *  Subir con la misma placa y opciones que el sketch principal.
 * ============================================================================
 */
#include "Arduino.h"

#define PIN_MHRD_DO      GPIO1
#define MUESTRAS_POR_S   5           /* cadencia de muestreo */
#define RESUMEN_CADA_MS  2000        /* linea de estado periodica */

static uint32_t nMuestras   = 0;
static uint32_t nDiscrepa   = 0;     /* lecturas donde pull-up y sin pull-up difieren */
static uint32_t nLluvia     = 0;
static uint32_t nTransicion = 0;
static int      estadoPrev  = -1;
static uint32_t tUltimoResumen = 0;
static uint32_t tArranque   = 0;

/* OJO: en el core de CubeCell pinMode() es una macro que pega tokens
 * (PINMODE_##mode), asi que el modo tiene que ser un literal. No se puede
 * pasar una variable ni una expresion con ?:. De ahi las dos funciones. */

static int leerDOconPullup(void)
{
    pinMode(PIN_MHRD_DO, INPUT_PULLUP);
    delayMicroseconds(300);          /* deja asentar la linea */
    return digitalRead(PIN_MHRD_DO) ? 1 : 0;
}

static int leerDOsinPullup(void)
{
    pinMode(PIN_MHRD_DO, INPUT);
    delayMicroseconds(300);
    return digitalRead(PIN_MHRD_DO) ? 1 : 0;
}

/* ---------------------------------------------------------------------------
 *  PRUEBA DE CONTINUIDAD ELECTRICA
 *
 *  Comparar la lectura con y sin pull-up NO basta: en esta plataforma
 *  INPUT_PULLUP configura el pin como salida con pull-up y le escribe un uno,
 *  de modo que deja la linea cargada. Un pin al aire conserva esa carga y da
 *  el mismo resultado que uno conectado.
 *
 *  Lo que si distingue: forzar la linea al valor contrario, soltarla y
 *  cronometrar cuanto tarda en volver. Si hay un modulo alimentado al otro
 *  lado, su resistencia de pull-up (o su transistor de salida) la devuelve en
 *  pocos microsegundos. Un pin al aire tarda milisegundos o no vuelve nunca,
 *  porque solo lo mueve la corriente de fuga.
 * ------------------------------------------------------------------------- */
#define SIN_RESPUESTA  0xFFFFFFFFUL
#define TIMEOUT_US     20000UL

/* Fuerza BAJO, suelta y mide los us hasta que la linea sube sola. */
static uint32_t tiempoDeSubida(void)
{
    pinMode(PIN_MHRD_DO, OUTPUT);
    digitalWrite(PIN_MHRD_DO, LOW);
    delayMicroseconds(150);
    pinMode(PIN_MHRD_DO, INPUT);         /* alta impedancia */
    uint32_t t0 = micros();
    while (digitalRead(PIN_MHRD_DO) == 0) {
        if (micros() - t0 > TIMEOUT_US) return SIN_RESPUESTA;
    }
    uint32_t dt = micros() - t0;
    /* micros() en esta plataforma da algun salto ocasional (se vio un valor
     * de 536870791, que es 2^29 menos un poco: desbordamiento del contador).
     * Cualquier resultado por encima del timeout es basura, no una medida. */
    if (dt > TIMEOUT_US) return SIN_RESPUESTA;
    return dt;
}

/* Fuerza ALTO, suelta y mide los us hasta que la linea baja sola. */
static uint32_t tiempoDeBajada(void)
{
    pinMode(PIN_MHRD_DO, OUTPUT);
    digitalWrite(PIN_MHRD_DO, HIGH);
    delayMicroseconds(150);
    pinMode(PIN_MHRD_DO, INPUT);
    uint32_t t0 = micros();
    while (digitalRead(PIN_MHRD_DO) == 1) {
        if (micros() - t0 > TIMEOUT_US) return SIN_RESPUESTA;
    }
    uint32_t dt = micros() - t0;
    if (dt > TIMEOUT_US) return SIN_RESPUESTA;   /* ver nota en tiempoDeSubida */
    return dt;
}

static void imprimirUs(uint32_t us)
{
    if (us == SIN_RESPUESTA) Serial.print("no vuelve");
    else                     Serial.printf("%lu us", (unsigned long)us);
}

/* Promedio de N tiempos de subida, descartando los que no responden.
 * Devuelve SIN_RESPUESTA si ninguno respondio. */
static uint32_t subidaPromedio(int n)
{
    uint32_t suma = 0;
    int validos = 0;
    for (int i = 0; i < n; i++) {
        uint32_t t = tiempoDeSubida();
        if (t != SIN_RESPUESTA) { suma += t; validos++; }
        delay(2);
    }
    if (validos == 0) return SIN_RESPUESTA;
    return suma / validos;
}

/* ---------------------------------------------------------------------------
 *  DISTINGUIR SI GPIO1 ESTA EN DO (digital) O EN AO (analogico)
 *
 *  El tiempo que tarda la linea en volver a ALTO depende de la resistencia
 *  que la sube. Y ahi esta la clave:
 *
 *    - Si GPIO1 esta en DO, la sube la resistencia fija del modulo (unos
 *      10 kOhm). El tiempo es corto y NO cambia al mojar la placa, porque la
 *      placa no forma parte de ese camino.
 *
 *    - Si GPIO1 esta en AO, la sube la red del divisor de la placa sensora.
 *      Al mojarla su resistencia se desploma, asi que el tiempo de subida
 *      CAMBIA de forma clara entre seco y mojado.
 *
 *  Por eso basta con mirar como evoluciona este numero mientras se moja y se
 *  seca la placa, sin recablear nada.
 * ------------------------------------------------------------------------- */
static uint32_t subidaMin = 0xFFFFFFFFUL;
static uint32_t subidaMax = 0;

static void pruebaContinuidad(void)
{
    uint32_t tSube = tiempoDeSubida();
    uint32_t tBaja = tiempoDeBajada();

    Serial.print("  [continuidad] sube en ");
    imprimirUs(tSube);
    Serial.print(" | baja en ");
    imprimirUs(tBaja);
    Serial.println();

    bool subeRapido = (tSube != SIN_RESPUESTA && tSube < 1000);
    bool bajaRapido = (tBaja != SIN_RESPUESTA && tBaja < 1000);

    Serial.print("                ");
    if (subeRapido && !bajaRapido) {
        Serial.println("DO CONECTADO. El modulo mantiene la linea en ALTO (seco).");
    } else if (!subeRapido && bajaRapido) {
        Serial.println("DO CONECTADO. El modulo esta tirando la linea a BAJO (lluvia).");
    } else if (subeRapido && bajaRapido) {
        Serial.println("Linea con pull-up debil por ambos lados. Revisa el cableado.");
    } else {
        Serial.println("*** DO AL AIRE ***  Nada gobierna la linea.");
        Serial.println("                Revisa el cable DO->GPIO1, que VCC llegue a Ve/VEXT");
        Serial.println("                y que el GND del modulo sea comun con el de la placa.");
    }
}

static void imprimirCabecera(void)
{
    Serial.println("\r\n==========================================================");
    Serial.println("#  PRUEBA AISLADA DEL SENSOR DE LLUVIA MH-RD              #");
    Serial.println("==========================================================");
    Serial.println("  VCC -> Ve/VEXT | GND -> GND | DO -> GPIO1 | AO sin conectar");
    Serial.println("");
    Serial.println("  Moja la placa sensora y observa. DO debe pasar a LLUVIA.");
    Serial.println("  Si no conmuta, gira el potenciometro del comparador.");
    Serial.println("----------------------------------------------------------");
}

void setup()
{
    Serial.begin(115200);
    delay(400);
    imprimirCabecera();

    /* Alimentar el modulo. Vext es activo en BAJO. */
    pinMode(Vext, OUTPUT);
    digitalWrite(Vext, LOW);
    Serial.println("[info] Vext encendido. Esperando 1500 ms de arranque del modulo.");
    delay(1500);

    /* Canario del pin ADC: si alguien reconecto AO, la bateria se desploma. */
    uint16_t vbat = getBatteryVoltage();
    Serial.printf("[info] Bateria: %u mV -> ", vbat);
    if (vbat < 2500) {
        Serial.println("SOSPECHOSO. Con este valor es casi seguro que AO");
        Serial.println("        sigue conectado al pin ADC. Desconectalo: comparte");
        Serial.println("        pista con el divisor que mide la bateria.");
    } else {
        Serial.println("normal (nada colgado del pin ADC, correcto).");
    }

    Serial.println("----------------------------------------------------------");
    pruebaContinuidad();
    Serial.println("----------------------------------------------------------");
    tArranque      = millis();
    tUltimoResumen = millis();
}

void loop()
{
    int conPU  = leerDOconPullup();
    int sinPU  = leerDOsinPullup();
    nMuestras++;

    /* Discrepancia entre los dos modos = la linea no esta gobernada. */
    bool discrepa = (conPU != sinPU);
    if (discrepa) nDiscrepa++;

    /* El estado valido es el leido SIN pull-up: si hay modulo, el manda. */
    int estado = conPU;                 /* DO en BAJO = lluvia */
    bool lluvia = (estado == 0);
    if (lluvia) nLluvia++;

    /* Avisar en el momento de cada cambio. */
    if (estadoPrev != -1 && estado != estadoPrev) {
        nTransicion++;
        Serial.printf("  [%6lu ms]  *** CAMBIO -> %s ***\r\n",
                      (unsigned long)(millis() - tArranque),
                      lluvia ? "LLUVIA (DO en BAJO)" : "SECO (DO en ALTO)");
    }
    estadoPrev = estado;

    /* Linea de estado periodica con veredicto. */
    if (millis() - tUltimoResumen >= RESUMEN_CADA_MS) {
        tUltimoResumen = millis();

        uint32_t pctDiscrepa = (nMuestras > 0) ? (nDiscrepa * 100 / nMuestras) : 0;
        uint32_t pctLluvia   = (nMuestras > 0) ? (nLluvia   * 100 / nMuestras) : 0;

        Serial.printf("  [%6lu ms]  DO=%s | muestras=%lu | cambios=%lu | en lluvia=%lu%% | inestable=%lu%%\r\n",
                      (unsigned long)(millis() - tArranque),
                      lluvia ? "BAJO (LLUVIA)" : "ALTO (seco) ",
                      (unsigned long)nMuestras,
                      (unsigned long)nTransicion,
                      (unsigned long)pctLluvia,
                      (unsigned long)pctDiscrepa);

        Serial.print("              Veredicto: ");
        if (pctDiscrepa > 20) {
            Serial.printf("CABLE SUELTO o modulo sin alimentar (%lu%% de lecturas inestables).\r\n",
                          (unsigned long)pctDiscrepa);
            Serial.println("              Revisa DO->GPIO1, VCC->Ve/VEXT y GND comun.");
        } else if (nTransicion == 0 && (millis() - tArranque) > 30000) {
            Serial.println("la linea esta gobernada y estable, pero AUN NO HA CONMUTADO.");
            Serial.println("              Moja la placa. Si sigue igual, gira el potenciometro.");
        } else if (nTransicion == 0) {
            Serial.println("linea gobernada y estable. Moja la placa para probar el cambio.");
        } else {
            Serial.printf("CORRECTO. El sensor conmuta (%lu cambios detectados).\r\n",
                          (unsigned long)nTransicion);
        }

        /* Tiempo de subida promediado. Es el numero que hay que vigilar
         * mientras se moja y se seca la placa. */
        uint32_t tSube = subidaPromedio(8);
        if (tSube != SIN_RESPUESTA) {
            if (tSube < subidaMin) subidaMin = tSube;
            if (tSube > subidaMax) subidaMax = tSube;
        }

        Serial.print("              Subida de la linea: ");
        imprimirUs(tSube);
        if (subidaMin != 0xFFFFFFFFUL) {
            Serial.printf("   (minimo visto %lu us, maximo %lu us)",
                          (unsigned long)subidaMin, (unsigned long)subidaMax);
        }
        Serial.println();

        /* Veredicto. OJO: hay que mirar antes el estado de DO. Con lluvia
         * detectada el comparador sujeta la linea en BAJO a proposito, asi
         * que es CORRECTO que no suba al soltarla. Interpretarlo como cable
         * suelto seria una falsa alarma. */
        Serial.print("              ");
        if (lluvia) {
            if (tSube == SIN_RESPUESTA)
                Serial.println("Correcto: el comparador sujeta la linea en BAJO (lluvia).");
            else
                Serial.printf("Raro: DO marca lluvia pero la linea sube sola en %lu us.\r\n",
                              (unsigned long)tSube);
        } else if (tSube == SIN_RESPUESTA) {
            Serial.println("Nada sube la linea: GPIO1 al aire o modulo sin alimentar.");
        } else {
            Serial.println("Correcto: pull-up presente y linea en reposo alto (seco).");
        }
    }

    delay(1000 / MUESTRAS_POR_S);
}
