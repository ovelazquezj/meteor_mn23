# Hallazgos de la puesta en marcha sobre hardware real

Sesión de trabajo del 18 al 20 de septiembre de 2026, sobre la placa del curso
(Heltec CubeCell HTCC-AB01, puerto COM7) con los cuatro sensores del ejercicio.

Este documento recoge lo que no se deduce ni de la guía ni de las hojas de datos:
los fallos reales que aparecieron, cómo se aislaron y qué hubo que cambiar. Varios
son específicos de esta plataforma y volverán a morder a quien repita el montaje.

---

## Resumen

Los cuatro sensores funcionan y la estación transmite los cuatro campos en cada
uplink. Ninguno de los componentes estaba averiado, pese a que durante el
diagnóstico se llegaron a declarar muertos cuatro de ellos.

| Sensor | Estado | Dato medido en la verificación final |
|---|---|---|
| DHT11 | verificado | 24 °C, 49 %HR |
| BMP280 | verificado | 26.7 °C, 809.6 hPa |
| BH1750 | verificado | 19 lux, sigue la luz en ambos sentidos |
| MH-RD lluvia | verificado | conmuta al mojar, por salida digital DO |

Enlace LoRaWAN: join OTAA a la primera, uplinks cada 60 s, ADR bajando de 20 a
10 dBm, uplink confirmado cada 5 con ACK del servidor.

---

## 1. La causa raíz de casi todo: una soldadura fría en GND

Un pin de masa de la CubeCell tenía una soldadura fría que daba contacto
intermitente. No se podía resoldar, así que se pasó a usar el otro pin de GND.

**Por qué costó tanto encontrarlo.** El fallo no se manifestaba como una
desconexión limpia sino de forma distinta en cada sensor:

- El **BMP280** respondía perfectamente en I2C (ID de chip y tabla de calibración
  completos) pero su convertidor analógico se quedaba en el valor de reset
  `0x80000`. El interfaz digital toleraba la masa marginal; la parte analógica no.
  Se diagnosticó como "chip muerto" cuando solo estaba mal alimentado.
- El **BH1750** simplemente no aparecía en el barrido del bus.
- El **MH-RD** se alimentaba de forma parásita por el pin DO cuando el código de
  prueba lo gobernaba, y sus LEDs parpadeaban al ritmo de las mediciones. Parecía
  un módulo defectuoso oscilando; era el software dándole corriente por donde no
  debía.

**Cómo se confirmó que el BMP280 nunca estuvo averiado.** Al volver a probarlo
tras reparar la masa, su tabla de calibración de fábrica coincidía **byte a byte**
con la leída dos días antes:

```
80 6D 20 68 18 FC 54 87 0E D6 D0 0B BD 0F 09 01 F9 FF 8C 3C F8 C6 70 17
```

Esos coeficientes son un ajuste de fábrica único por chip, así que era el mismo
módulo. Solo cambió la calidad de la masa.

**Regla que se deriva.** Un sensor que **habla pero no mide** apunta a la
alimentación o a la masa antes que a un chip muerto. El interfaz digital de estos
chips aguanta condiciones en las que su sección analógica ya no funciona.

---

## 2. El pin ADC está compartido con la medida de batería

El ASR6502 tiene **un solo canal de ADC**, y en la HTCC-AB01 Heltec lo dejó
cableado al divisor que mide la batería a través del resistor BR1 de 0 Ω. Los
diagramas oficiales marcan ese pin como *Vbat Read* o *Power Detection*.

La guía original indicaba conectar ahí la salida analógica AO del módulo de
lluvia. Eso corrompe las dos medidas a la vez:

| Con AO conectado al pin ADC | Con AO sin conectar |
|---|---|
| batería: 1810 mV | batería: 3740 mV |

El módulo, sin alimentar en el instante en que se mide la batería, arrastra el
nodo por sus diodos de protección. Además la entrada del ADC satura por encima de
2.4 V y AO llega a 3.3 V en seco, así que la lectura tampoco sería válida.

**Solución adoptada.** El MH-RD se usa solo con su salida digital DO. El campo
`lluvia_pct` del payload viaja siempre como `0xFF`, y la lluvia se transporta en
el bit 3 del byte de estado. La macro `MHRD_USA_AO` queda en `config_sensores.h`
para quien conecte AO a un ADC externo por I2C, que es la única vía limpia de
recuperar el porcentaje sin sacrificar la telemetría de batería.

---

## 3. Rarezas del core de CubeCell

Cuatro comportamientos de la plataforma que no están documentados y que causaron
diagnósticos erróneos.

### `pinMode` es una macro que pega tokens

```c
#define pinMode(pin,mode) PINMODE_ ## mode(pin)
```

El modo tiene que ser un **literal**. No compila con una variable ni con un
operador ternario. Hay que escribir una función por modo.

### `INPUT_PULLUP` no es una entrada

```c
#define PINMODE_INPUT_PULLUP(pin) ({pinMode(pin,OUTPUT_PULLUP); digitalWrite(pin,HIGH);})
```

Configura el pin como **salida** con pull-up y le escribe un uno. Sigue
gobernando la línea, así que pelea con cualquier sensor que intente bajarla. Para
alta impedancia real hay que usar `INPUT` a secas.

Esto tiene una consecuencia diagnóstica importante: comparar la lectura con y sin
pull-up **no detecta un cable suelto**, porque el modo con pull-up deja el pin
cargado y un pin al aire conserva esa carga. La prueba que sí funciona es forzar
la línea al valor contrario, soltarla y cronometrar cuánto tarda en volver.

### `printf` no imprime coma flotante

```c
Serial.printf("%.2f", 3.14);   // imprime cadena vacia
```

Verificado en la placa. Las lecturas del BMP280 y del BH1750 nunca llegaban a
verse en el monitor. Todo se formatea con aritmética entera.

### `micros()` da saltos ocasionales

Se observó un valor de 536870791 µs, que es 2²⁹ menos un poco: desbordamiento del
contador. Cualquier medida de duración debe descartar resultados por encima del
tiempo límite esperado en vez de reportarlos.

---

## 4. El DHT11: tres correcciones

El sensor no respondía **nunca** hasta corregir estas tres cosas. Cada una por
separado bastaba para que fallara.

### El pulso de arranque no debe gobernar la línea a alto

El código original la subía 30 µs antes de soltarla, y la soltaba con
`INPUT_PULLUP`. Ese pulso corto desconcierta al DHT11. Hay que pasar de bajo
directamente a `INPUT`, y dejar que la suba la resistencia de pull-up externa.

### Capturar flancos, no esperar etapa por etapa

Esperar cada tramo del protocolo con su propio tiempo límite funcionaba en un
sketch aislado pero **fallaba dentro del firmware de la estación**: las
interrupciones de la pila LoRaWAN alargan alguna espera y la dan por agotada.

La solución es grabar todos los flancos en una única ventana acotada y decodificar
después. Si una interrupción distorsiona un flanco suelto se pierde ese bit, y lo
detecta el checksum, pero ya no se descarta la trama entera.

### No llamar a `micros()` en cada vuelta del bucle de muestreo

Costaba más que el propio `digitalRead`, que tarda 757 ns. Comprobando el límite
de la ventana una de cada 64 iteraciones, la resolución pasó de una muestra cada
4 µs a una cada 1.5 µs aproximadamente.

Efecto medido, con el sensor y el cableado idénticos:

| Versión | Aciertos |
|---|---|
| antes del afinado | 33 de 40 |
| después | 6 de 6, sin reintentos |

Los fallos que quedaban eran todos errores de **un solo bit** capturados por el
checksum, no fallos de comunicación.

### Trama de referencia

Una lectura correcta produce 84 flancos con esta forma:

```
H18 L85 H89 L51 H25 L55 H25 L52 H72 L55 H73 L51
```

Preámbulo de unos 80 µs en bajo y 80 en alto, y después pares de unos 50 µs en
bajo seguidos de un alto que vale unos 25 µs para un cero y unos 70 para un uno.

---

## 5. El BH1750 exige modo puntual

En **modo continuo** (`0x10`) este módulo se queda enganchado en el valor alto
después de recibir luz fuerte y no vuelve a bajar aunque se retire la luz.

En **modo puntual** (`0x20`, one-time) el chip se apaga al terminar cada
conversión, así que ninguna medida arrastra el estado de la anterior. Con ese modo
sigue la luz en los dos sentidos:

| Situación | Lectura |
|---|---|
| ambiente | 20 lux |
| alumbrado | 288 lux |
| luz retirada | vuelve a 20 lux |
| tapado con la mano | 0 lux |

El firmware de la estación ya usaba modo puntual; el sketch de prueba no, y por eso
el síntoma apareció durante el diagnóstico.

Un detalle útil: el valor crudo oscila un par de unidades incluso con luz estable.
Ese ruido es la señal de que el convertidor está trabajando. Un chip que responde
pero no convierte devuelve siempre el mismo número exacto.

---

## 6. Herramientas de diagnóstico añadidas

En `scripts/` y `sketches/`. Todas se pueden reutilizar en montajes futuros.

| Herramienta | Para qué sirve |
|---|---|
| `scripts/monitor_serial.ps1` | Monitor serie con marca de tiempo, coloreado y registro en `logs/`. No requiere instalar nada |
| `sketches/diag_sensores` | Barrido I2C y lectura de registros crudos del BMP280, con corte de Vext entre pasadas |
| `sketches/test_mhrd` | Prueba del sensor de lluvia, con detección de cable suelto por tiempo de subida |
| `sketches/test_dht11` | Captura cruda de la línea del DHT11 como un analizador lógico sencillo |
| `sketches/test_bmp280` | Registros crudos del BMP280 más la compensación oficial de Bosch |
| `sketches/test_bh1750` | Lectura de luz en modo puntual con detección de saturación |
| `sketches/test_cortos` | Busca contactos indeseados entre pines gobernando uno y mirando quién lo sigue |
| `sketches/test_vext_estatico` | Enciende Vext y no toca nada más, para observar los LEDs de los módulos sin que el software interfiera |

---

## 7. Lecciones de método

Estas cuestan más que los arreglos técnicos y conviene dejarlas escritas.

**No declarar hardware averiado a partir de medidas indirectas.** Durante la
sesión se dieron por muertos el módulo de lluvia, el BMP280, el BH1750 y un
DHT11. Los cuatro funcionaban. La causa era siempre la masa intermitente o un
defecto del propio código de diagnóstico.

**Verificar la herramienta de medida antes que el objeto medido.** Varios
veredictos falsos vinieron de los sketches de prueba, no del hardware: un umbral
que se disparaba con un solo valor atípico, pulsos de diagnóstico que
desconcertaban al sensor justo antes de leerlo, y un indicador de estabilidad que
no probaba lo que decía probar.

**Dar nombres de pin, no posiciones contadas.** Las posiciones deducidas de un PDF
no coincidieron con la serigrafía de la placa real. El nombre del pin es
verificable por quien tiene la placa delante; la posición es una inferencia.

**Enseñar el dato crudo junto al veredicto.** Los sketches que imprimen los bytes
y los tiempos medidos permitieron detectar varios errores de interpretación que un
simple "correcto" o "fallo" habría ocultado.

**Desconectar el USB antes de mover cables.** Parte de la intermitencia apareció
al recablear con la placa alimentada.
