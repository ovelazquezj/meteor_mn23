# Guía paso a paso: puesta en marcha y prueba de campo de la estación receptora Meteor-M

Objetivo: dejar funcionando la estación y recibir un pase LRPT (137 MHz) de Meteor-M N2-4 o N2-3. Los pasos están numerados en el orden en que se deben hacer.

---

## Hardware de la estación

| Componente | Modelo | Conectores |
|---|---|---|
| Antena | AUNMAS dipolo en V telescópico, 78–415 MHz | SMA hembra |
| Amplificador (LNA + filtro) | Nooelec SAWbird+ NOAA, centrado en 137 MHz | SMA hembra de entrada, SMA hembra de salida, micro-USB de alimentación |
| Receptor SDR | Nooelec NESDR SMArt (RTL2832U + R820T2, TCXO 0.5 ppm) | SMA hembra, USB |
| Cable | Coaxial RG-6, 5 m | F macho |
| Mástil | Tubo de PVC, 3 m | – |
| Computadora | Laptop con Windows 10/11 | USB |

## Material adicional necesario

| Pieza | Cantidad | Uso |
|---|---|---|
| Adaptador F hembra a SMA macho | 2 | Uno en cada extremo del RG-6 |
| Cable SMA macho a SMA macho, 15–30 cm | 1 | Antena → entrada del SAWbird+ |
| Power bank de 5 V con cable micro-USB | 1 | Alimentar el SAWbird+ (el NESDR SMArt no lo alimenta por el coaxial) |
| Extensión USB 2.0 de 1–2 m | 1 | Separar el receptor de la laptop para reducir ruido |
| Brújula o app de brújula | 1 | Orientar la antena |
| Cinchos, cinta de aislar, bolsa o caja plástica | – | Fijar el cable y proteger el amplificador |

## Cadena de recepción

```
Dipolo V ── SMA-M/SMA-M ── [IN] SAWbird+ NOAA [OUT] ── adaptador ── RG-6 5 m ── adaptador ── NESDR SMArt ── USB ── laptop (SatDump)
                                     │
                               micro-USB
                                     │
                               power bank 5 V
```

**Conexiones del SAWbird+ NOAA.** Tiene dos conectores SMA, uno en cada extremo, marcados como entrada y salida. La señal siempre entra por la entrada y sale por la salida:

| Conector del SAWbird+ | Se conecta a |
|---|---|
| Entrada (**IN** o **INPUT**) | **La antena**, con el cable corto SMA-M/SMA-M |
| Salida (**OUT** o **OUTPUT**) | **El cable RG-6 que baja al NESDR SMArt** |
| Micro-USB | El power bank |

Si se conecta al revés, el amplificador no amplifica y la señal prácticamente desaparece.

El amplificador va arriba, junto a la antena. El power bank va sujeto al mástil junto al amplificador.

---

## Fase 1. Preparar la laptop (una sola vez, con internet)

**Paso 1. Instalar el driver del receptor con Zadig.**

1. Conectar el NESDR SMArt a un puerto USB. Si Windows intenta instalarlo como sintonizador de TV, ignorarlo.
2. Descargar Zadig de https://zadig.akeo.ie y ejecutarlo.
3. Menú **Options → List All Devices**.
4. Seleccionar **Bulk-In, Interface (Interface 0)**.
5. En el cuadro de driver elegir **WinUSB** y pulsar **Replace Driver**. Esperar el mensaje de éxito.

Usar siempre el mismo puerto USB. Si se cambia de puerto y SatDump no detecta el receptor, repetir este paso.

**Paso 2. Instalar SatDump.**

1. Descargar la versión estable para Windows de https://www.satdump.org (esta guía está hecha para la versión 1.2.2).
2. Instalar y abrir **SatDump**.

**Paso 3. Configurar la ubicación de la estación.**

Pestaña **Settings**, sección **General SatDump**: escribir las coordenadas del sitio de recepción en **QTH Latitude**, **QTH Longitude** (negativa, porque es longitud oeste) y **QTH Altitude** (en metros). Las coordenadas se obtienen con el GPS del teléfono. Pulsar **Save** al final de la pestaña.

**Paso 4. Actualizar los TLE.**

En la misma sección **General SatDump**, renglón **Update TLEs Now**, pulsar **Update**. A la derecha aparece **Last updated** con la fecha de la última actualización. Repetir este paso antes de cada salida a campo.

**Paso 5. Sincronizar la hora.**

En Windows: **Configuración → Hora e idioma → Fecha y hora**, activar hora automática y pulsar **Sincronizar ahora**.

**Paso 6. Comprobar que SatDump ve el receptor.**

En la pestaña **Recorder**, sección **Device**, elegir en la lista desplegable **Nooelec NESDR SMArt v5** y pulsar **Start**. Debe aparecer la cascada (waterfall) con ruido. Pulsar **Stop**.

**Controles de la pestaña Recorder en SatDump 1.2.2.** El panel izquierdo tiene secciones plegables. Las que se usan en esta guía son:

| Sección | Control | Qué es |
|---|---|---|
| Device | Lista desplegable y botón de refrescar | Selección del receptor (Nooelec NESDR SMArt v5) |
| Device | **Decimation** | Dejar en 1 |
| Device | **MHz (LO offset)** | Desplazamiento para convertidores externos. **Debe estar en 0.** Cuando tiene un valor distinto de 0 su texto se pone verde y SatDump sintoniza el receptor en la frecuencia escrita menos ese valor |
| Device | Frecuencia (dígitos grandes, etiqueta **Hz**) | Frecuencia de sintonía. Se escribe en MHz (ver abajo) |
| Device | **Samplerate** | Velocidad de muestreo (solo se cambia con la captura detenida) |
| Device | **PPM** | Corrección del oscilador; dejar en 0 |
| Device | **LNA Gain** | Ganancia del receptor, en dB |
| Device | **AGC** | Ganancia automática; dejar desactivado |
| Device | **Bias-Tee** | Dejar desactivado |
| Device | **Start / Stop** | Inicia o detiene el receptor y la cascada |
| FFT | **FFT Max / FFT Min** | Límites de color de la cascada y del espectro |
| Processing | Lista de pipelines y **Start** | Decodificación en vivo |
| Recording | **Start** | Grabación de la señal cruda (baseband) |

Cómo escribir la frecuencia: mantener **Ctrl** y hacer clic sobre los dígitos grandes. Se abre un cuadro de texto con la etiqueta **MHz**; escribir la frecuencia **en MHz** (por ejemplo `97.3`) y pulsar Enter. Los dígitos grandes muestran después el valor en hercios (97 300 000). También se puede poner el cursor sobre un dígito y girar la rueda del ratón o usar las flechas arriba y abajo.

Si no aparece el receptor: cerrar cualquier otro programa de radio y repetir el paso 1.

---

## Fase 2. Armar la antena

**Paso 7. Ajustar los brazos.** Extender cada brazo telescópico hasta **53 cm**, medidos desde el centro de la base hasta la punta. Los dos brazos deben quedar iguales.

**Paso 8. Abrir la V.** Separar los brazos a **120°** entre sí.

**Paso 9. Fijar la antena al tubo de PVC.** La antena debe quedar **horizontal** (los dos brazos paralelos al suelo). Conectar el cable SMA-M/SMA-M a la salida de la antena.

**Paso 10. Fijar el amplificador al tubo**, justo debajo de la antena:

1. **Entrada (IN) del SAWbird+ ← antena**: conectar el cable corto SMA-M/SMA-M entre la antena y la entrada **IN** del SAWbird+.
2. **Salida (OUT) del SAWbird+ → NESDR SMArt**: conectar un adaptador F-H/SMA-M a la salida **OUT** del SAWbird+. Ahí se conectará el RG-6 que baja al receptor.
3. Sujetar el SAWbird+ al tubo con cinchos y protegerlo con la bolsa o caja plástica, con los cables saliendo hacia abajo.
4. Sujetar el power bank al tubo y dejar el cable micro-USB listo, sin conectar todavía.

Apretar todos los conectores SMA solo con los dedos.

---

## Fase 3. Prueba en el banco (antes de salir a campo)

Esta fase se puede hacer dentro de un edificio: sirve para comprobar el equipo, no para recibir un pase. Para los pases, la antena debe estar al aire libre (Fase 5), porque los muros y techos atenúan la señal del satélite y las instalaciones eléctricas y equipos del edificio agregan ruido.

**Paso 11. Probar el receptor solo.**

1. Conectar la antena directamente al NESDR SMArt, sin amplificador, con los brazos ya extendidos a 53 cm (paso 7).
2. En SatDump, pestaña **Recorder**, sección **Device**, poner:
   - **MHz (LO offset)**: `0`
   - Frecuencia: `97.3` MHz (Ctrl + clic sobre los dígitos)
   - **Samplerate**: 2.048 MS/s
   - **LNA Gain**: 10 dB
   - **AGC** y **Bias-Tee**: desactivados
3. Pulsar **Start** en la sección Device. Hasta que no se pulsa Start, la cascada queda vacía.
4. Deben verse las emisoras de FM como líneas verticales brillantes. Si la cascada se ve toda oscura o toda saturada de color, ajustar **FFT Max** y **FFT Min** en la sección FFT hasta que el ruido de fondo quede oscuro y las emisoras resalten.
5. Pulsar **Stop**.

La ganancia va baja porque las emisoras de FM llegan muy fuertes y saturan el receptor sin el filtro del SAWbird+. Una vez conectado el SAWbird+ (paso 12), la FM queda filtrada y se trabaja con más ganancia.

**Paso 12. Probar la cadena completa.**

1. Conectar todo como en el diagrama: antena → entrada **IN** del SAWbird+; salida **OUT** del SAWbird+ → RG-6 → NESDR SMArt → extensión USB → laptop.
2. Conectar el power bank al micro-USB del SAWbird+. Debe encenderse su LED.
3. En SatDump, sección **Device**: frecuencia `137.5` MHz, **Samplerate** 2.048 MS/s, **LNA Gain** 0 dB, **MHz (LO offset)** 0. Pulsar **Start**.
4. Preparar la gráfica para leer el piso de ruido, en la sección **FFT**:
   - Desactivar **Show Waterfall**, para que el espectro ocupe toda la altura.
   - Subir **Avg Num** a 50–100, para que la línea de ruido quede lisa en vez de temblar.
   - Ajustar **FFT Min** unos 10 dB por debajo de la línea de ruido y **FFT Max** unos 20 dB por encima. La escala siempre dibuja el mismo número de líneas, así que al estrechar el rango cada línea vale menos dB y el cambio se lee mejor.
   - Anotar el valor en dB de la línea de ruido leyendo las etiquetas de la izquierda.
5. Desconectar y volver a conectar el micro-USB del SAWbird+ mientras se mira el espectro: con el amplificador encendido el piso de ruido debe **subir** visiblemente y formar una joroba que ocupa casi todo el ancho de la pantalla, centrada en 137.5 MHz. Si no cambia, revisar el sentido IN/OUT y el LED.
6. Cambiar la frecuencia a `97.3` MHz: la emisora que en el paso 11 se veía brillante debe verse muy atenuada o desaparecer. Esto confirma que el filtro funciona.

**Paso 13. Ajustar la ganancia.**

Con el SAWbird+ encendido, dejar **LNA Gain** entre **0 y 1.4 dB**. Apuntar este valor.

El SAWbird+ ya amplifica unos 40 dB, y eso es suficiente. Medido con esta estación, el ruido amplificado dentro de la banda del filtro satura el receptor en cuanto se sube la ganancia del NESDR:

| LNA Gain | Muestras saturadas |
|---|---|
| 0 dB | 0.01 % |
| 0.9 dB | 0.25 % |
| 1.4 dB | 0.77 % |
| 7.7 dB | 2.6 % |
| 12.5 dB | 4.3 % |
| 22.9 dB | 23 % |
| 28.0 dB | 36 % |

Con ganancia baja no se pierde sensibilidad: aun en 0 dB, la joroba del filtro queda unos 30 dB por encima del ruido fuera de la banda, así que el ruido del propio receptor no influye. Subir la ganancia solo hace que la joroba se vea más alta en la gráfica, pero deforma la señal y el decodificador falla.

**Paso 14.** Pulsar **Stop** en la sección **Device** y desconectar el power bank.

---

## Fase 4. Planear el pase (un día antes)

**Paso 15. Elegir el satélite.** Para la primera prueba usar **Meteor-M N2-4**, que tiene la señal más fuerte. Cuando ya se haya recibido el N2-4, repetir con **Meteor-M N2-3**.

**Paso 16. Elegir el pase.** En SatDump:

1. Pestaña **Recorder**, desplegar la sección **Tracking** del panel izquierdo.
2. Pulsar **Schedule and Config** y abrir la pestaña **Scheduling** de la ventana que aparece.
3. En **Search All Satellites** escribir `METEOR`, seleccionar **METEOR-M2 4** (N2-4) y pasarlo a la lista de la derecha con **>>>**. Hacer lo mismo con **METEOR-M2 3** (N2-3).
4. En **Scheduler Options**, activar **Display Local Time** y pulsar **Update Passes**.
5. Aparece una línea de tiempo con los próximos pases de cada satélite. Al pasar el cursor sobre un pase se ve su elevación máxima.
6. Elegir un pase de día con **elevación máxima ≥ 30°** (para el N2-3, ≥ 40°). Anotar hora de inicio (AOS), hora de fin (LOS) y elevación máxima.

**Engage Autotrack** debe quedar **desactivado**: en esta guía la captura se inicia a mano.

**Paso 17. Verificar frecuencia y modo del día.** Consultar el satélite en https://db.satnogs.org o https://usradioguy.com y anotar. En SatDump, 137.900 MHz aparece como **Primary** y 137.100 MHz como **Backup**.

| Dato | Valores posibles |
|---|---|
| Frecuencia | 137.900 MHz o 137.100 MHz |
| Modo | 72k o 80k |

**Paso 18. Elegir el sitio.** Campo abierto o azotea alta, con el horizonte despejado hacia el norte y hacia el sur, lejos de líneas de alta tensión, antenas de telefonía y repetidoras de radio.

**Paso 19. Cargar** la laptop y el power bank.

---

## Fase 5. Montaje en campo (30 minutos antes del pase)

**Paso 20. Levantar el mástil** con la antena a **2 m o más** del suelo, lejos al menos 1 m de muros o metal.

**Paso 21. Orientar la antena.** Con la brújula, girar la V para que su eje de simetría apunte de **norte a sur**.

**Paso 22. Tender el cable.** Conectar el RG-6 al adaptador de la salida **OUT** del SAWbird+ (la entrada **IN** ya está conectada a la antena), bajarlo sujeto al tubo con cinchos y conectarlo, con el segundo adaptador, al NESDR SMArt.

**Paso 23. Conectar el receptor a la laptop** con la extensión USB, dejando el receptor a 1–2 m de la laptop.

**Paso 24. Encender el amplificador:** conectar el power bank al micro-USB del SAWbird+ y comprobar el LED.

---

## Fase 6. Configurar SatDump (10 minutos antes del pase)

**Paso 25.** Pestaña **Recorder**, sección **Device**:

| Control | Valor |
|---|---|
| Lista desplegable | Nooelec NESDR SMArt v5 |
| Decimation | 1 |
| MHz (LO offset) | 0 |
| Samplerate | 1.024 MS/s |
| PPM | 0 |
| LNA Gain | La anotada en el paso 13 |
| AGC | Desactivado |
| Bias-Tee | Desactivado |

Pulsar **Start** en la sección **Device**. En la cascada solo debe verse ruido; la señal aparecerá cuando el satélite suba.

**Paso 26.** Sección **Processing**:

1. En la lista de pipelines elegir **METEOR M2-x LRPT 72k** (o **METEOR M2-x LRPT 80k**, según el paso 17).
2. En **Freq** elegir **Primary** (137.900 MHz) o **Backup** (137.100 MHz), según el paso 17. Esto cambia la frecuencia de la sección Device; comprobar que los dígitos grandes muestren 137.900.000 o 137.100.000.
3. En los parámetros del pipeline: **METEOR Satellite** en **Auto**, **Use RS Check** activado y **Fill Missing Data** activado.
4. Pulsar **Start** de la sección **Processing**. A la derecha de la cascada se abre la pestaña **Live Processing** con los indicadores del decodificador.

Después, en la sección **Recording**, dejar **Format** en el valor que trae y pulsar **Start**. El estado cambia de **IDLE** a **RECORDING**. Esta grabación sirve para reprocesar el pase si algo falla.

**Paso 27.** Comprobar de nuevo que el LED del SAWbird+ sigue encendido (algunos power bank se apagan solos con consumos bajos).

---

## Fase 7. Recepción del pase

**Paso 28. AOS.** Unos minutos después de la hora de inicio, cuando el satélite supere 10–20° de elevación, aparece en la cascada una banda de unos 120 kHz de ancho cerca del centro, que se desplaza lentamente.

**Paso 29. Vigilar los indicadores** en la pestaña **Live Processing**:

| Recuadro | Indicador | Correcto | Insuficiente |
|---|---|---|---|
| Constelación (gráfica a la izquierda) | Forma de los puntos | 4 nubes de puntos separadas | Una sola mancha |
| Signal | **SNR (dB)** y **Peak SNR (dB)** | Naranja (2–10 dB) o verde (más de 10 dB) | Rojo (menos de 2 dB) |
| Viterbi | **State** y **BER** | **SYNCED** en verde | **NOSYNC** en rojo |
| Deframer | **State** | **SYNCED** en verde | **NOSYNC** o **SYNCING** |
| Reed-Solomon | **RS** (cuatro números) | Verdes o naranjas | Rojos |

**Paso 30. Si la señal se pierde** a mitad del pase, girar la antena lentamente ±30° y esperar unos segundos en cada posición.

**Paso 31. Anotar** el **Peak SNR (dB)** y las horas en que el Viterbi pasó a **SYNCED** y volvió a **NOSYNC**.

**Paso 32. LOS.** Cuando termine el pase y la banda desaparezca, pulsar en este orden: **Stop** de **Recording**, **Stop** de **Processing** (esperar a que termine de generar las imágenes) y **Stop** de **Device**.

**Paso 33.** Desconectar el power bank del SAWbird+.

---

## Fase 8. Revisar los resultados

**Paso 34. Abrir las imágenes.** Las carpetas se definen en **Settings → File Input/Output**. Con la configuración actual de esta laptop:

| Qué | Carpeta |
|---|---|
| Resultados del procesamiento en vivo | `OneDrive\Documents\live_output`, una subcarpeta por pase |
| Grabación de la señal (baseband) | `OneDrive\Documents` |

Dentro de la carpeta del pase, **MSU-MR** tiene las imágenes de cada canal y los compuestos en color, y **MSU-MR (Filled)** tiene las mismas imágenes con las líneas perdidas rellenadas. También se pueden abrir desde la pestaña **Viewer** de SatDump.

**Paso 35. Si la imagen salió incompleta**, reprocesar la grabación:

1. Pestaña **Offline processing**.
2. Elegir el mismo pipeline del pase (**METEOR M2-x LRPT 72k** u **80k**).
3. **Input File**: el archivo grabado en el paso 26.
4. **Output Directory**: una carpeta nueva y vacía.
5. **Input Level**: baseband.
6. Parámetros: **Baseband Format** igual al de la grabación, **Samplerate** 1024000, **DC Blocking** activado y **Fill Missing Data** activado.
7. Pulsar **Start**.

**Paso 36. Llenar el registro del pase:**

| Campo | Valor |
|---|---|
| Fecha, AOS y LOS (hora local) | |
| Satélite | |
| Frecuencia y modo | |
| Elevación máxima | |
| Sitio | |
| Altura y orientación de la antena | |
| Ganancia | |
| Peak SNR (dB) | |
| Hora de SYNCED y de NOSYNC del Viterbi | |
| Resultado (imagen completa, parcial o nada) | |
| Observaciones | |

La prueba se considera exitosa cuando en un mismo pase la señal aparece a la hora prevista, el Viterbi se mantiene en **SYNCED** al menos 2 minutos y SatDump genera una imagen reconocible.

---

## Solución de problemas

| Síntoma | Causa probable | Solución |
|---|---|---|
| La cascada solo muestra una línea delgada al centro | Frecuencia fuera de la banda; casi siempre porque **MHz (LO offset)** tiene un valor (se ve en verde) | Poner **MHz (LO offset)** en 0 y volver a escribir la frecuencia en MHz con Ctrl + clic |
| SatDump no detecta el receptor | Driver no instalado en ese puerto, o receptor ocupado por otro programa | Repetir el paso 1; cerrar otros programas de radio |
| El LED del SAWbird+ no enciende | Power bank apagado o sin carga | Encender o cambiar el power bank; probar otro cable micro-USB |
| La cascada no cambia al encender el amplificador | Amplificador conectado al revés | Antena a **IN**, cable hacia el receptor a **OUT** |
| Muchas líneas o espejos en la cascada, o la constelación deformada con señal fuerte | Receptor saturado por ganancia excesiva | Bajar **LNA Gain** a 0–1.4 dB (paso 13) |
| No aparece ninguna señal a la hora del pase | Frecuencia distinta, TLE viejos u hora de la laptop desfasada | Cambiar **Freq** entre **Primary** y **Backup**; repetir los pasos 4 y 5 |
| Aparece la señal pero la constelación es una mancha | Señal débil | Elegir un pase más alto; subir la antena; girarla ±30° |
| Se ve la señal pero el Viterbi no pasa a SYNCED | Modo equivocado | Detener **Processing** y cambiar el pipeline entre 72k y 80k |
| La laptop se traba durante el pase | Carga excesiva | Mantener 1.024 MS/s y cerrar otros programas |
| La imagen sale invertida | Pase de sur a norte | Es normal; se corrige al proyectarla en la pestaña **Viewer** |
