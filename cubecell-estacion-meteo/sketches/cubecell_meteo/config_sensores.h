/**
 * ============================================================================
 *  config_sensores.h  -  QUE SENSORES ESTAN CONECTADOS Y EN QUE PIN
 * ============================================================================
 *
 *  La estacion se construye por etapas. Cada sensor se activa poniendo su
 *  macro SENSOR_xxx en 1 cuando ya esta cableado. Con todos en 0 (como viene)
 *  la placa hace el join y envia solo el voltaje de bateria; los campos de los
 *  sensores viajan como "no disponible" y el codec los omite.
 *
 *  Alimentacion: TODOS los sensores se alimentan del pin Vext de la CubeCell
 *  (3.3 V conmutados). El sketch enciende Vext solo para medir y lo apaga
 *  despues, asi la estacion aguanta con bateria. Por eso NO los conectes a
 *  3V3 fijo: conectalos a Vext.
 *
 *  Pines de la HTCC-AB01 (serigrafia de la placa -> nombre en el codigo):
 *    SDA, SCL  -> I2C (BMP280 y BH1750 comparten el bus)
 *    GPIO1     -> entrada digital  (salida DO del modulo de lluvia)
 *    GPIO5     -> entrada digital  (DATA del DHT11)
 *    Vext      -> 3.3 V conmutado para los sensores
 *    GND       -> comun
 *
 *  Donde esta Vext fisicamente: header IZQUIERDO (el de SDA/SCL), cuarto pin
 *  contando desde el extremo del conector USB, entre el de 3.3 V permanente y
 *  el segundo GND. La serigrafia dice "Ve" o "VEXT" segun la revision.
 *  Entrega 3.3 V con un maximo de 350 mA. NO lo confundas con GPIO6, que es
 *  el interruptor interno de ese riel y no se conecta a nada.
 *
 *  OJO con el pin ADC: en la HTCC-AB01 NO es una entrada analogica libre.
 *  El ASR6502 tiene un unico canal de ADC y Heltec lo dejo cableado al divisor
 *  que mide la bateria (los diagramas oficiales lo marcan "Vbat Read"). Si le
 *  cuelgas un sensor encima, corrompes la lectura de bateria y la del sensor.
 *  Por eso el modulo de lluvia se usa aqui solo con su salida digital DO.
 *  Ver MHRD_USA_AO mas abajo.
 * ============================================================================
 */
#pragma once

/* ---------------------------------------------------------------------------
 * DHT11 - temperatura (1 C) y humedad relativa (1 %). Bus de 1 hilo propio.
 *   VCC -> Vext, GND -> GND, DATA -> GPIO5 (con resistencia de 10 kOhm entre
 *   DATA y VCC si tu modulo no la trae; los modulos de 3 pines ya la traen).
 * ------------------------------------------------------------------------- */
/* 2026-09-18: el sensor NO contesta al pulso de arranque (6 pasadas del
 * diagnostico, con corte de Vext entre cada una). La linea si esta en ALTO en
 * reposo, pero eso solo demuestra que no hay un corto a GND: el pull-up
 * interno del MCU da el mismo resultado con el cable suelto.
 * Se deja en 1 a proposito para que el Monitor Serie avise en cada ciclo
 * mientras revisas el cableado. Cuesta 3.3 s de espera por uplink. */
#ifndef SENSOR_DHT11
#define SENSOR_DHT11        1
#endif
#define PIN_DHT11           GPIO5

/* ---------------------------------------------------------------------------
 * BMP280 - presion (hPa) y temperatura (0.01 C). I2C, direccion 0x76 o 0x77.
 *   VCC -> Vext, GND -> GND, SDA -> SDA, SCL -> SCL.
 *   Si tu modulo tiene el pin SDO: a GND = 0x76, a VCC = 0x77.
 * ------------------------------------------------------------------------- */
/* REACTIVADO el 2026-09-20. El 18 lo di por averiado porque sus ADC crudos se
 * quedaban en 0x80000 (valor de reset) aunque el chip respondia bien en I2C.
 * El diagnostico era erroneo: la causa era una soldadura fria en un pin de
 * GND de la CubeCell. El interfaz digital toleraba esa masa intermitente,
 * pero el convertidor analogico no. Reparada la masa, el MISMO modulo mide
 * correctamente: se comprobo comparando su tabla de calibracion, que es un
 * ajuste de fabrica unico por chip y coincide byte a byte con la del 18.
 * Leccion: un sensor que habla pero no convierte apunta a la alimentacion o
 * a la masa antes que a un chip muerto. */
#ifndef SENSOR_BMP280
#define SENSOR_BMP280       1
#endif
#define BMP280_I2C_ADDR     0x76

/* ---------------------------------------------------------------------------
 * BH1750 - luz ambiente (lux). I2C, direccion 0x23 (ADDR al aire o a GND).
 *   VCC -> Vext, GND -> GND, SDA -> SDA, SCL -> SCL.
 * ------------------------------------------------------------------------- */
/* REACTIVADO el 2026-09-20. El 18 no aparecia en el bus, pero entonces la
 * CubeCell tenia una soldadura fria en un pin de GND. Reparada la masa,
 * responde en 0x23 y sigue la luz correctamente: 0 lux tapado, 288 lux
 * alumbrado, y vuelve a bajar al retirar la luz.
 *
 * IMPORTANTE, usar SIEMPRE modo PUNTUAL (ONE_TIME), nunca continuo. En modo
 * continuo este modulo se queda enganchado en el valor alto tras recibir luz
 * fuerte y no vuelve a bajar. En modo puntual el chip se apaga al terminar
 * cada conversion, asi que ninguna medida arrastra el estado de la anterior. */
#ifndef SENSOR_BH1750
#define SENSOR_BH1750       1
#endif

/* ---------------------------------------------------------------------------
 * MH-RD - modulo detector de lluvia (placa sensora + comparador LM393).
 *   VCC -> Vext, GND -> GND, DO -> GPIO1.  La salida AO se deja SIN CONECTAR.
 *
 *   DO se pone en BAJO cuando el agua sobre la placa supera el umbral que
 *   ajustas con el potenciometro del modulo. Eso da lluvia si/no, que es el
 *   dato que se envia en el bit 3 del byte de estado.
 *
 *   Por que AO no se conecta: el ASR6502 tiene un solo canal de ADC y en la
 *   HTCC-AB01 esta cableado de fabrica al divisor que mide la bateria, a
 *   traves del resistor BR1 de 0 ohm. El pin ADC del header y la medida de
 *   bateria son la misma pista. Si cuelgas AO ahi, el modulo sin alimentar
 *   arrastra el nodo y la bateria pasa a leer ~1.8 V en vez de su valor real.
 *   Ademas la entrada del ADC satura por encima de 2.4 V y AO llega a 3.3 V
 *   en seco, asi que la medida tampoco seria valida.
 *
 *   Si algun dia quieres el porcentaje de mojado, la via limpia es un ADC
 *   externo por I2C (por ejemplo un ADS1115 alimentado desde Vext): conectas
 *   AO a su entrada A0 y pones MHRD_USA_AO en 1 adaptando la lectura. Quitar
 *   BR1 de la placa tambien libera el pin, pero sacrifica la telemetria de
 *   bateria, que en una estacion solar es justo lo que no quieres perder.
 * ------------------------------------------------------------------------- */
#ifndef SENSOR_MHRD
#define SENSOR_MHRD         1
#endif

/* 0 = solo DO (lluvia si/no). Es lo correcto con el cableado de este ejercicio.
 * 1 = ademas lee AO y calcula porcentaje. Solo tiene sentido si AO NO esta en
 *     el pin ADC de la placa, sino en un ADC externo. Ver nota de arriba. */
#ifndef MHRD_USA_AO
#define MHRD_USA_AO         0
#endif

#define PIN_MHRD_DO         GPIO1
#define PIN_MHRD_AO         ADC
#define MHRD_DRY_RAW        4095
#define MHRD_WET_RAW        0

/* Tiempo que se deja encendido Vext antes de leer, para que los sensores
 * arranquen (el DHT11 necesita ~1 s tras alimentarse). */
#define SENSORES_WARMUP_MS  1200
