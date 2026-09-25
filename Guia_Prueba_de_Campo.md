# Guía de puesta en marcha y prueba de campo de la estación receptora Meteor-M

Fecha: 25 de septiembre de 2026
Objetivo: conectar el hardware comprado, instalar y configurar el software en Windows, verificar la cadena en el banco y recibir un primer pase LRPT de Meteor-M N2-3 o N2-4 en campo.

Este documento parte del diseño de [`Estacion_Receptora_Hardware_Software_y_Calculo_Dipolo.md`](Estacion_Receptora_Hardware_Software_y_Calculo_Dipolo.md) y lo adapta a lo que realmente se compró según [`BOM.xlsx`](BOM.xlsx).

---

## 0. Antes de nada: revisar lo que llegó

El equipo comprado es:

| Componente | Modelo | Conector |
|---|---|---|
| Antena | AUNMAS, dipolo en V telescópico, 78–415 MHz | SMA hembra |
| LNA | Nooelec **SAWbird+ NOAA**, filtro SAW + LNA, centrado en 137 MHz | SMA hembra (IN y OUT) y micro-USB de alimentación |
| Receptor | Nooelec **NESDR SMArt** (RTL2832U + R820T2, TCXO 0.5 ppm, carcasa de aluminio) | SMA hembra y USB |
| Cable | Coaxial RG-6, 5 m | F |
| Mástil | Tubo de PVC, 3 m | – |

### 0.1 El NESDR SMArt no tiene bias-tee

El diseño original suponía un RTL-SDR Blog V4, que puede alimentar el LNA por el mismo coaxial. El **NESDR SMArt no tiene bias-tee**, así que en esta estación el **SAWbird+ NOAA se alimenta siempre por su puerto micro-USB**, con un power bank de 5 V junto a la antena. En SatDump la opción Bias-Tee queda apagada o simplemente no tiene efecto.

Para rendimiento no cambia nada: la TCXO de 0.5 ppm del NESDR es incluso más estable que la del V4, y a 137 MHz ambos sintonizadores se comportan de forma parecida.

### 0.2 Lista de conectores y accesorios que faltan en el BOM

La antena AUNMAS tiene **SMA hembra**, el SAWbird+ tiene **SMA hembra** en entrada y salida, y el receptor tiene **SMA hembra**. El cable RG-6 termina en **conectores F**. Por eso hacen falta adaptadores que no aparecen en el BOM:

| Pieza | Cantidad | Para qué |
|---|---|---|
| Adaptador **F hembra a SMA macho** | 2 | Uno en cada punta del RG-6 (lado antena o LNA, y lado receptor) |
| Conectores F macho de compresión o rosca para RG-6 | 2 | Solo si el RG-6 se compró sin conectores |
| Cable o adaptador **SMA macho a SMA macho**, 15–30 cm | 1 | Unir la antena con la entrada del SAWbird+ (configuración B) |
| Power bank USB de 5 V y cable micro-USB | 1 | Alimentar el SAWbird+ (obligatorio con el NESDR SMArt) y opcionalmente la laptop |
| Cable de extensión USB 2.0 de 1–2 m | 1 | Separar el receptor de la laptop para reducir el ruido que ésta genera |
| Brújula (o app de brújula en el teléfono) | 1 | Orientar la V de norte a sur |
| Cinchos, cinta de aislar y una bolsa o caja plástica | – | Fijar el coaxial y proteger el LNA de la lluvia |

Si se compró RG-58 en vez de RG-6, suele venir ya con SMA y no hacen falta los adaptadores F.

---

## 1. Conexión del hardware

### 1.1 Armar la antena

La AUNMAS es un dipolo en V telescópico con base de PCB y salida SMA hembra. Se ajusta así:

1. Extender cada brazo telescópico hasta **53 cm**, medidos desde el centro de la base (el punto donde el brazo toca la placa) hasta la punta. Los dos brazos deben medir lo mismo.
2. Abrir los brazos a **120°** entre sí. Con un transportador del teléfono o marcando el ángulo en un cartón basta.
3. Montar la antena **horizontal**, con los dos brazos en un plano paralelo al suelo.
4. Orientar la V de modo que su **eje de simetría apunte de norte a sur**. Da igual si el vértice mira al norte o al sur.
5. Fijar la base al tubo de PVC a **2 m o más** del suelo natural, lejos al menos 1 m de muros, rejas o cables. Si se monta sobre una azotea de lámina, la altura óptima sobre la lámina es 0.5–0.6 m (sección 3.4 del documento de diseño).

El montaje sobre un tripié o un tubo que se pueda girar a mano es útil con el N2-3: su señal se desvanece durante el pase y a veces se recupera girando la V ±30°.

### 1.2 Configuración A: sin LNA (opcional, para comparar)

```
Dipolo V (SMA-H)
   └─ adaptador SMA-M / F-H
        └─ RG-6, 5 m (F-M en ambos extremos)
             └─ adaptador F-H / SMA-M
                  └─ receptor NESDR SMArt (SMA-H)
                       └─ extensión USB ─ laptop con SatDump
```

- Apretar los SMA solo con los dedos. Una llave dobla el pin central.
- Según el balance de enlace, sin LNA se espera decodificar el N2-4 desde unos 10° de elevación en campo abierto y el N2-3 solo en pases altos (≥ 30–45°).

### 1.3 Configuración B: con SAWbird+ NOAA (configuración definitiva)

```
Dipolo V (SMA-H)
   └─ SMA-M / SMA-M, 15–30 cm
        └─ SAWbird+ NOAA  [IN]       (junto a la antena, en el mástil)
                          [OUT]
                             └─ adaptador SMA-M / F-H
                                  └─ RG-6, 5 m
                                       └─ adaptador F-H / SMA-M
                                            └─ NESDR SMArt (SMA-H) ─ USB ─ laptop

Alimentación del SAWbird+:
  micro-USB del SAWbird+ ─ power bank de 5 V sujeto al mástil
```

- **Respetar el sentido**: la antena va a la entrada del LNA (marcada "IN" o "RF IN") y el cable hacia el receptor sale por "OUT". Al revés, el LNA no amplifica y la señal se pierde.
- El LNA va **arriba, junto a la antena**, no junto a la laptop. Así la pérdida del coaxial queda después de la amplificación.
- El power bank va sujeto al mástil junto al LNA, con un cable micro-USB corto. Encenderlo antes del pase; algunos power bank se apagan solos con consumos bajos, así que conviene comprobar que el LED del LNA sigue encendido a los pocos minutos.
- Envolver el LNA en una bolsa plástica o meterlo en una caja, dejando los cables saliendo hacia abajo para que no escurra agua a los conectores.
- Fijar el coaxial al mástil con cinchos para que su peso no cuelgue de la antena ni del LNA.
- Con el LNA alimentado, en la mayoría de modelos se enciende un LED. El consumo es de unos 170 mA; un power bank de 10 000 mAh dura muchas horas.

---

## 2. Instalación del software en Windows

### 2.1 Driver del receptor con Zadig (solo la primera vez)

1. Conectar el receptor a un puerto USB. Windows lo detecta como "Bulk-In, Interface" o intenta instalarlo como sintonizador de TV; ignorar lo que haga.
2. Descargar Zadig desde https://zadig.akeo.ie y ejecutarlo (no requiere instalación).
3. Menú **Options → List All Devices**.
4. En la lista elegir **"Bulk-In, Interface (Interface 0)"**. Si aparece también "Interface 1", no tocarla.
5. En el campo de la derecha seleccionar **WinUSB** y pulsar **Replace Driver** (o Install Driver).
6. Si el receptor se conecta después en otro puerto USB, puede ser necesario repetir el proceso para ese puerto.

### 2.2 SatDump

SatDump hace todo el trabajo: control del receptor, demodulación, decodificación, imágenes y seguimiento de pases.

1. Descargar la versión estable más reciente para Windows (1.2.x o superior) desde https://www.satdump.org o desde la página de *Releases* de https://github.com/SatDump/SatDump.
2. Instalar o descomprimir, y abrir `satdump-ui`.
3. En **Settings**, sección de estación o QTH, poner las coordenadas del sitio de prueba: latitud 22.150, longitud −102.267, altitud 1900 m (ajustarlas si la prueba se hace en otro lugar). Guardar.
4. En la misma sección de ajustes, actualizar los TLE (SatDump los descarga de CelesTrak). Esto requiere internet; hacerlo **antes** de salir a campo.
5. Pestaña **Recorder**: elegir la fuente **RTL-SDR** y pulsar **Start**. Si aparece la cascada (waterfall) con ruido, el driver quedó bien. Pulsar **Stop**.

Si SatDump no encuentra el receptor, revisar que Zadig haya instalado WinUSB en la interfaz 0 y cerrar cualquier otro programa que lo esté usando (solo un programa a la vez puede abrir el receptor).

### 2.3 Herramientas de apoyo (opcionales)

| Herramienta | Para qué |
|---|---|
| **SDR++** (https://www.sdrpp.org) | Ver el espectro y comprobar el receptor con emisoras de FM en el banco |
| **Python 3 + sgp4** (`pip install sgp4`) | Ejecutar `scripts/passes.py` para la tabla de pases del N2-3 |
| **Look4Sat** (Android) | Ver azimut y elevación en tiempo real en el teléfono durante el pase |

### 2.4 Hora del sistema

La predicción de pases y el Doppler dependen de la hora de la laptop. En **Configuración → Hora e idioma → Fecha y hora**, activar la hora automática y pulsar **Sincronizar ahora** antes de salir.

---

## 3. Prueba en el banco (antes de salir a campo)

Hacer estas pruebas en casa o en el laboratorio evita perder un pase por un conector flojo o un driver.

### 3.1 El receptor funciona

1. Conectar al receptor la antena telescópica pequeña que trae el kit, o la AUNMAS directamente, **sin LNA**.
2. En SatDump (Recorder) o SDR++: frecuencia **100.0 MHz**, muestreo 2.048 MS/s, ganancia 30 dB.
3. En la cascada deben verse las emisoras de FM comercial como franjas anchas y brillantes. Si se ven, el receptor, el driver y el cable USB están bien.

### 3.2 La cadena completa no pierde señal

1. Armar la configuración que se usará en campo (A o B) con el RG-6 y los adaptadores.
2. Sintonizar **137.5 MHz** con 1.024 MS/s.
3. Sin LNA, el piso de ruido debe verse plano. Con el SAWbird+ NOAA alimentado, el piso de ruido debe **subir de forma visible** (varios dB) y verse una "joroba" de unos 2–3 MHz de ancho alrededor de 137.5 MHz: esa es la forma del filtro SAW. Si el piso no cambia al conectar el LNA, no está alimentado o está conectado al revés.
4. Sintonizar de nuevo 100 MHz con el SAWbird+ NOAA puesto: la FM debe verse **muy atenuada o desaparecer**. Eso confirma que el filtro está trabajando.

### 3.3 Ganancia

| Configuración | Ganancia inicial en SatDump |
|---|---|
| A, sin LNA | 40–45 dB. Si con la cascada a 137.5 MHz aparecen muchas líneas o espejos de FM, bajar a 35 dB |
| B, con SAWbird+ NOAA | 20–30 dB. Subir hasta que el piso de ruido suba 1–2 dB y no más; ganancia de más satura el receptor |

Apuntar el valor que quedó bien para usarlo en campo.

---

## 4. Planear el pase

### 4.1 Elegir satélite y pase

Para la **primera prueba** se recomienda apuntar a **Meteor-M N2-4** (NORAD 59051). Su antena funciona normalmente y su señal es unos 6 dB más fuerte que la del N2-3, así que valida la cadena sin depender de la suerte. Una vez que la estación decodifique el N2-4, se pasa al N2-3 (NORAD 57166), cuyo enlace es marginal.

| Satélite | Pases diurnos (visible + IR) | Elevación mínima recomendada |
|---|---|---|
| N2-4 | Por la tarde; órbita con cruce ecuatorial alrededor de las 15:00 hora solar | ≥ 20° con cualquier configuración |
| N2-3 | Por la mañana, entre 08:30 y 11:30 hora local, de norte a sur | ≥ 30° con LNA; ≥ 45° sin LNA |

Los pases nocturnos también sirven para validar la recepción, pero solo traen el canal infrarrojo.

Cómo obtener la lista de pases:

- **SatDump**, pestaña de seguimiento (Tracking / Scheduler): seleccionar el satélite, ver la lista de próximos pases con hora, elevación máxima y azimut.
- **Script del repo** (solo N2-3): descargar el TLE fresco y ejecutar el script desde su carpeta:

```bash
cd scripts
curl -o tle_57166.txt "https://celestrak.org/NORAD/elements/gp.php?CATNR=57166&FORMAT=TLE"
python passes.py
```

### 4.2 Verificar frecuencia y modo del día

Roshydromet cambia la frecuencia y la tasa de símbolos sin aviso. El día anterior revisar en SatNOGS DB (https://db.satnogs.org) o en https://usradioguy.com qué está transmitiendo cada satélite:

| Parámetro | Valores posibles |
|---|---|
| Frecuencia | 137.900 MHz o 137.100 MHz |
| Tasa | 72k (lo habitual) u 80k |

El pipeline de SatDump se elige según la tasa: **METEOR M2-x LRPT 72k** o **METEOR M2-x LRPT 80k**.

### 4.3 Elegir el sitio

Buscar un lugar con horizonte despejado hacia el norte y el sur, lejos de líneas de alta tensión, antenas de telefonía y repetidoras de radio de 150 MHz. Un campo abierto, una azotea alta o un cerro son buenos sitios; el balance de enlace muestra que el ruido urbano cuesta unos 5 dB, que en el N2-3 es la diferencia entre decodificar o no.

---

## 5. Procedimiento en campo

### 5.1 Qué llevar

- Antena, mástil o tripié, LNA, RG-6 con adaptadores, receptor, extensión USB.
- Laptop con batería llena, SatDump configurado y TLE actualizados.
- Power bank cargado para el LNA, con su cable micro-USB.
- Brújula, cinta de aislar, cinchos, bolsa plástica.
- Hoja de registro (sección 7) y la tabla de pases impresa o en el teléfono.

### 5.2 Cronograma

**T − 30 min: montaje**

1. Armar el mástil y montar la antena horizontal a ≥ 2 m, con el eje de la V de norte a sur.
2. Fijar el LNA en el mástil (configuración B) y conectarlo en el orden de la sección 1.
3. Llevar el coaxial hasta la mesa y conectarlo al receptor. Poner el receptor a 1–2 m de la laptop con la extensión USB.
4. Conectar el power bank al micro-USB del LNA y comprobar el LED.

**T − 10 min: configuración de SatDump (pestaña Recorder)**

| Parámetro | Valor |
|---|---|
| Source | RTL-SDR |
| Samplerate | 1.024 MS/s (2.048 si la laptop va holgada) |
| Frequency | 137.900 MHz, o la que se verificó en 4.2 |
| Gain | El valor encontrado en el banco (sección 3.3) |
| Bias-Tee | OFF (el NESDR SMArt no lo tiene; el LNA va por power bank) |
| Pipeline | METEOR M2-x LRPT 72k (u 80k según 4.2) |
| Processing en vivo | Activado |
| Record baseband | Activado, para reprocesar después si algo falla |
| DC Blocking | Activado |

Pulsar **Start** en el receptor para ver la cascada y confirmar que solo hay ruido. Todavía no aparecerá la señal.

**AOS (el satélite sale por el horizonte)**

1. Pulsar **Start** en el procesamiento (o dejarlo iniciado desde antes; no pierde nada).
2. A los pocos minutos, cuando el satélite suba de 10–20°, aparece en la cascada una banda de unos 100–120 kHz de ancho, cerca de la frecuencia central, que se desplaza lentamente por el Doppler.

**Durante el pase**

| Indicador en SatDump | Significado |
|---|---|
| Constelación con **4 nubes separadas** | Buena señal |
| Constelación como una sola mancha | Señal insuficiente |
| **Viterbi** en verde (lock) | La demodulación está enganchada |
| **Reed-Solomon** en verde o amarillo | Los bloques se decodifican; se están generando líneas de imagen |
| SNR ≥ 5 dB | Suficiente para decodificar |

Si la señal se pierde a media pasada (típico del N2-3), girar la V lentamente ±30° y esperar unos segundos por posición.

Anotar la SNR máxima y la hora a la que se enganchó y se soltó el Viterbi.

**LOS (el satélite se pone)**

Pulsar **Stop**. SatDump termina de procesar y guarda en la carpeta de salida las imágenes por canal (APID 64, 65, 67), los compuestos RGB y, si se activó, la proyección con mapa.

### 5.3 Si el procesamiento en vivo dejó huecos

Abrir la pestaña **Offline processing**, elegir el mismo pipeline, como entrada el archivo baseband grabado y como formato el que se usó al grabar. Activar `fill_missing` y procesar. Con frecuencia se recuperan más líneas que en vivo.

---

## 6. Solución de problemas

| Síntoma | Causa probable | Qué hacer |
|---|---|---|
| SatDump no ve el receptor | Driver o receptor ocupado | Repetir Zadig en ese puerto USB; cerrar SDR++ u otros programas |
| La cascada se ve igual con y sin LNA | LNA sin alimentar o conectado al revés | Revisar el LED, la fuente de alimentación y el sentido IN/OUT |
| Muchas líneas y espejos en la cascada a 137 MHz | Saturación por FM o radios cercanas | Bajar ganancia 5 dB; usar el SAWbird+ NOAA; alejarse de repetidoras |
| Se ve la señal pero la constelación es una mancha | SNR insuficiente | Elegir un pase más alto; subir la antena; girar la V; alejarse del ruido urbano |
| Viterbi engancha pero no se genera imagen | Tasa equivocada | Cambiar entre pipeline 72k y 80k |
| No aparece ninguna señal a la hora del pase | Frecuencia equivocada, TLE viejo o hora de la laptop desfasada | Probar 137.100 MHz; actualizar TLE; sincronizar la hora |
| La imagen sale pero girada o espejada | Pase ascendente (de sur a norte) | Normal; SatDump corrige la orientación al proyectar |
| La laptop se traba durante el pase | Muestreo alto | Bajar a 1.024 MS/s y cerrar otros programas |

---

## 7. Registro de la prueba

Llenar una fila por pase. Con cinco a diez pases se puede comparar la SNR medida con la calculada en la sección 5 del documento de diseño y ajustar el balance de enlace con datos reales.

| Campo | Ejemplo |
|---|---|
| Fecha y hora AOS / LOS (local) | 2026-09-28, 15:02 / 15:17 |
| Satélite | N2-4 |
| Frecuencia y pipeline | 137.900 MHz, 72k |
| Elevación máxima | 54° |
| Sitio y entorno | Campo abierto, rural |
| Configuración | B, SAWbird+ NOAA por power bank |
| Ganancia | 25 dB |
| Altura y orientación de la antena | 2.2 m, eje N–S |
| SNR máxima | 11.3 dB |
| Hora de lock / pérdida de Viterbi | 15:05 / 15:14 |
| Resultado | Imagen completa, 3 canales |
| Observaciones | Pérdida de 20 s al girar la V |

Si al mismo tiempo la estación meteorológica CubeCell está enviando datos, anotar también la hora del pase: permite comparar la nubosidad de la imagen con la luz (BH1750), la humedad y la lluvia medidas en tierra en ese mismo minuto.

---

## 8. Criterio de éxito de la prueba de campo

La prueba se considera superada si se cumplen tres cosas en un mismo pase: la señal aparece en la cascada a la hora predicha, el Viterbi engancha durante al menos 2 minutos seguidos y SatDump genera al menos una imagen reconocible (costa, nubes o relieve). Con eso la cadena hardware y software queda validada, y lo que sigue es optimizar el enlace para el N2-3.
