# Estación receptora para Meteor-M N2-3: hardware, software y cálculo de la antena dipolo

Fecha: 9 de septiembre de 2026
Ubicación de referencia: Instituto Tecnológico de Pabellón de Arteaga, Aguascalientes (22.150° N, 102.267° O, ~1 900 m s.n.m., hora local UTC−6).
Objetivo: recibir las imágenes LRPT (137.9 MHz) del satélite Meteor-M N2-3 (NORAD 57166) con una antena dipolo y un receptor SDR de bajo costo.

Los scripts que generan todos los números de este documento están en la carpeta `scripts/` (`calc_meteor.py` y `passes.py`).

---

## 1. Lista de hardware

| # | Componente | Especificación recomendada | Función | Costo aprox. (USD) |
|---|---|---|---|---|
| 1 | **Antena dipolo en V** (construcción propia) | 2 varillas de aluminio de 3–4 mm × 55 cm, bloque de conexión (clema), base de PVC/madera, ángulo 120° | Captura la señal RHCP de 137.9 MHz con polarización lineal (pérdida de 3 dB) | 5–10 |
| 2 | **LNA con filtro SAW** | Nooelec SAWbird+ NOAA: ganancia 41 dB, NF 1.1 dB, pasabanda 2.6 MHz centrado en 137.5 MHz, 170 mA por bias-tee | Compensa la señal débil del N2-3, elimina la FM comercial (88–108 MHz) y anula la pérdida del cable | 35–45 |
| 3 | **Receptor SDR** | RTL-SDR Blog V4 (R828D + RTL2832U, 8 bits, 2.56 MS/s, TCXO 1 ppm, bias-tee 4.5 V / 180 mA, SMA). Alternativas: RTL-SDR V3, Nooelec NESDR SMArTee (con bias-tee), Airspy Mini (12 bits, mejor rango dinámico) | Digitaliza la señal; el bias-tee alimenta el LNA por el mismo coaxial | 40–50 (V4) / 100–120 (Airspy) |
| 4 | **Cable coaxial** | RG-6 de 75 Ω (0.07 dB/m) o RG-58 (0.16 dB/m) para tramos ≤ 10 m; LMR-400 si > 15 m. Conectores SMA macho y adaptadores F/SMA si usas RG-6 | Baja pérdida entre antena/LNA y SDR | 10–25 |
| 5 | **Mástil** | Tubo PVC de 2–3 m sobre azotea o tripié; la antena debe ver el horizonte sin obstáculos hacia N y S | Despejar la línea de vista | 5–15 |
| 6 | **Computadora** | Laptop Windows 10/11, Linux o macOS con USB 2.0/3.0 y ≥ 4 GB RAM. Alternativas: Raspberry Pi 4/5 u Orange Pi 5 (SatDump nativo), teléfono Android con cable OTG | Ejecuta SatDump y el seguimiento | ya disponible |
| 7 | Opcional | Bloque DC en línea (si el LNA se alimenta por USB y no por bias-tee), analizador NanoVNA (~50 USD) para verificar la resonancia de la antena | Verificación | 0–60 |

> **Nota (estación construida).** La estación se armó finalmente con un **Nooelec NESDR SMArt** (RTL2832U + R820T2, TCXO 0,5 ppm), que no tiene bias-tee: el SAWbird+ se alimenta con un power bank de 5 V. Los cálculos de este documento suponen el RTL-SDR Blog V4. Montaje y configuración reales: [`Guia_Prueba_de_Campo.md`](Guia_Prueba_de_Campo.md).

**Costo total de la estación básica: aproximadamente 100–150 USD** (sin computadora).

**Diagrama de la cadena de recepción**

```
Dipolo en V 137.9 MHz  ->  SAWbird+ NOAA (LNA+filtro, en la antena)  ->  coaxial RG-6/RG-58 (5-10 m)  ->  RTL-SDR V4 (bias-tee ON)  ->  USB  ->  PC con SatDump
```

El LNA va **junto a la antena**, no junto al SDR. Así el ruido del cable y del receptor quedan divididos por la ganancia de 41 dB.

---

## 2. Software

| Software | Plataforma | Uso | Notas |
|---|---|---|---|
| **SatDump** (v1.2 o superior) | Windows, Linux, macOS, Android, Raspberry Pi | Demodulación OQPSK, Viterbi, Reed-Solomon, decodificación JPEG del MSU-MR, compuestos RGB, proyección con mapas y fronteras | Pipeline `METEOR M2-x LRPT 72k` (o `80k` si el operador cambia de modo). Es la herramienta de referencia en 2024–2026. https://www.satdump.org |
| **Zadig** | Windows | Instala el driver WinUSB del RTL-SDR (seleccionar "Bulk-In, Interface 0") | Solo la primera vez. https://zadig.akeo.ie |
| **Gpredict** / **Orbitron** / **Look4Sat** (Android) | Linux-Mac-Win / Windows / Android | Predicción de pases, azimut y elevación en tiempo real | SatDump también incluye un módulo de seguimiento y programador de pases (pestaña *Tracking*) |
| **TLE** | CelesTrak | Elementos orbitales actualizados del NORAD 57166 | https://celestrak.org/NORAD/elements/gp.php?CATNR=57166&FORMAT=TLE |
| **SDR++** (opcional) | Win/Linux/Mac | Receptor de espectro general con demodulador Meteor integrado | Útil para ver el espectro y grabar baseband |
| **MeteorGIS 2.25 + LRPT-Decoder** (opcional, Windows) | Windows | Cadena alternativa con corrección geométrica y superposición GIS | Manual de instalación de C. van der Laan (PA3CVI): https://leshamilton.co.uk/MANUAL%20versie17.pdf |
| **SatNOGS DB / USRadioguy** | web | Verificar antes de cada campaña la frecuencia (137.9 vs 137.1 MHz) y modo (72k vs 80k) vigentes | https://db.satnogs.org/satellite/TLCE-8079-2988-7210-7028/ |

### Configuración de SatDump para el N2-3 (pestaña Recorder)

| Parámetro | Valor |
|---|---|
| Device | RTL-SDR (V4) |
| Samplerate | 1.024 MS/s (suficiente; 2.048 MS/s si la PC lo permite) |
| Frequency | 137.900 MHz (verificar; respaldo 137.100 MHz) |
| Gain | ~25–30 dB con LNA externo; máxima (49.6 dB) sin LNA |
| Bias-Tee | ON si el SAWbird+ se alimenta por el coaxial |
| Decimation | 1 |
| Pipeline | METEOR M2-x LRPT 72k |
| Opciones del pipeline | `DC Blocking` activado; `fill_missing` activado para rellenar líneas perdidas; `satellite_number` en automático |
| Live processing | activado para ver en tiempo real; además activar *Record baseband* (formato `s8`/`s16`) para reprocesar después |
| Indicadores de éxito | Constelación con 4 nubes separadas; `Viterbi` en verde (lock); bloques `RS` en amarillo o verde; SNR mostrado ≥ 5 dB |

Salidas: imágenes por canal (APID 64, 65, 67), compuesto RGB 221 o "MSA" (visible + IR), opción de proyección equirectangular con costas, fronteras y ciudades.

---

## 3. Cálculo de la antena dipolo para 137.9 MHz

### 3.1 Longitud de onda

λ = c / f = 299 792 458 / 137.9 × 10⁶ = **2.174 m**

| Magnitud | Valor |
|---|---|
| λ/2 (teórico, hilo infinitamente delgado) | 108.7 cm |
| λ/4 | 54.3 cm |
| 3λ/4 | 163.0 cm |

### 3.2 Longitud de los brazos

Un dipolo real de varilla es más corto que λ/2 por el efecto de los extremos (factor de acortamiento ≈ 0.95). Dos fórmulas prácticas:

| Diseño | Fórmula | Longitud total | Cada brazo |
|---|---|---|---|
| Dipolo recto de media onda (clásica) | L(m) = 143 / f(MHz) | 103.7 cm | **51.8 cm** |
| Dipolo en V a 120° (diseño 9A4QV, empírico) | L(m) = 147 / f(MHz) | 106.6 cm | **53.3 cm** |

Recomendación: cortar cada varilla a **53.5 cm** midiendo desde el tornillo de la clema hasta la punta (la longitud incluye el tramo de conexión al coaxial). Si se dispone de NanoVNA, recortar de 5 mm en 5 mm hasta que la resonancia (mínimo de ROE) quede en 137.9 MHz. Es preferible pasarse de largo, porque acortar es fácil.

### 3.3 Por qué el ángulo de 120°

- Un dipolo recto tiene impedancia ≈ 73 Ω. Al cerrar los brazos a 120° la impedancia baja a **≈ 50 Ω**, lo que adapta directamente al coaxial de 50 Ω sin balun ni red de adaptación (con RG-6 de 75 Ω la desadaptación es de solo 0.2 dB).
- El patrón de radiación de un dipolo horizontal recto tiene nulos en la dirección de los extremos. Al doblarlo en V el patrón se "redondea" y la ganancia hacia el cenit disminuye un poco a cambio de más ganancia a elevaciones bajas, que es donde el satélite pasa más tiempo.
- La polarización horizontal rechaza unos 20 dB las señales terrestres verticales (FM, radios móviles) y solo pierde 3 dB frente a la señal RHCP del satélite.

### 3.4 Ganancia y polarización

| Concepto | Valor usado en el balance |
|---|---|
| Ganancia del dipolo hacia el satélite | ≈ 2.0 dBi (dipolo ideal 2.15 dBi; el V pierde ~0.5 dB en el cenit) |
| Pérdida por polarización (lineal frente a RHCP) | 3.0 dB |
| Efecto del suelo | Un dipolo horizontal a λ/4 = 54 cm sobre un plano conductor (lámina, azotea) gana hasta +5 dB hacia el cenit; a λ/2 = 109 cm aparece un nulo en el cenit. Montar a **0.5–0.6 m sobre una superficie metálica** o bien a **≥ 2 m sobre el suelo natural**, donde el efecto es débil |

### 3.5 Orientación y montaje

1. Montar la V **horizontal**, con la punta de la V (la clema) hacia abajo o hacia un lado y ambos brazos en el mismo plano horizontal.
2. Orientar el **eje de simetría de la V en dirección Norte–Sur**. Los satélites polares cruzan el cielo de N a S o de S a N; así el máximo del patrón (perpendicular a los brazos) queda en el plano de la trayectoria y los nulos parciales quedan hacia E y O.
3. Alejar la antena ≥ 1 m de muros, metal y cables. Fijar el coaxial bajando por el mástil, no colgando de los brazos.
4. Para el N2-3, cuya antena de a bordo no se desplegó bien, conviene poder **girar la V a mano durante el pase** (montaje sobre tripié) para seguir la señal cuando se desvanece; con un QFH omnidireccional eso no es posible.

### 3.6 Materiales y construcción

- 2 varillas de aluminio de 3.2 mm (1/8") o tubo de aluminio de 6 mm, 55 cm cada una (se recortan a 53.3 cm).
- Clema (bloque de conexión de 2 polos) o conector SO-239/SMA hembra sobre una placa de plástico.
- Coaxial RG-58 de 30–50 cm con SMA macho hasta el LNA; el LNA se fija al mástil con cinta de aislar o abrazadera y se protege de la lluvia con una bolsa o caja plástica.
- Base: tubo PVC de 25 mm con dos perforaciones a 120° o una escuadra de madera marcada con transportador.

---

## 4. Geometría de los pases (h = 820 km)

| Parámetro | Valor |
|---|---|
| Periodo orbital | 101.1 min (≈ 14.2 órbitas/día) |
| Velocidad orbital | 7.45 km/s |
| Velocidad angular vista desde el centro de la Tierra | 3.56°/min |
| Distancia al satélite en el cenit | 820 km |
| Distancia al satélite en el horizonte (0°) | 3 335 km |
| Radio del círculo de visibilidad (0° / 10° / 20°) | 3 070 / 2 140 / 1 520 km |
| Duración máxima de un pase por encima de 0° / 10° / 20° | 15.5 / 10.8 / 7.7 min |
| Desplazamiento Doppler máximo a 137.9 MHz | ± 3.0 kHz (variación total de 6 kHz durante el pase) |
| Error del TCXO de 1 ppm | 138 Hz (despreciable; SatDump corrige Doppler automáticamente) |

Distancia oblicua en función de la elevación (fórmula: d = −R·sen(el) + √((R·sen(el))² + 2Rh + h²), R = 6 371 km):

| Elevación | 5° | 10° | 15° | 20° | 30° | 45° | 60° | 90° |
|---|---|---|---|---|---|---|---|---|
| Distancia (km) | 2 825 | 2 407 | 2 071 | 1 805 | 1 426 | 1 100 | 930 | 820 |
| Pérdida en espacio libre (dB) | 144.3 | 142.9 | 141.6 | 140.4 | 138.3 | 136.1 | 134.6 | 133.5 |

Pérdida en espacio libre: FSPL(dB) = 20·log₁₀(d) + 20·log₁₀(f) − 147.55, con d en metros y f en Hz. A 137.9 MHz: FSPL = 20·log₁₀(d_km) + 75.2.

---

## 5. Balance de enlace LRPT

### 5.1 Parámetros

| Parámetro | Valor | Origen |
|---|---|---|
| PIRE del transmisor LRPT | 7.0 dBW (5 W). La especificación LRPT admite 3.2–8 dBW | Dascal et al. 2015; especificación CGMS LRPT |
| Caso degradado N2-3 (antena mal desplegada) | 1.0 dBW (−6 dB) | Estimación propia a partir de reportes de recepción |
| Ganancia del dipolo | +2.0 dBi | Sección 3 |
| Pérdida de polarización | −3.0 dB | lineal vs RHCP |
| Pérdidas varias (apuntamiento, ROE) | −1.0 dB | supuesto |
| Cable RG-58 de 5 m | −0.9 dB | 16 dB/100 m |
| Figura de ruido RTL-SDR V4 a 137 MHz | 7 dB (típico 5–8 dB) | mediciones de la comunidad |
| Figura de ruido SAWbird+ NOAA | 1.1 dB (84 K), ganancia 41 dB | hoja de datos Nooelec |
| Ruido externo a 137.9 MHz (ITU-R P.372) | galáctico 2.8 dB (550 K); rural 7.9 dB (1 800 K); residencial 13.2 dB (6 100 K) | ITU-R P.372 |
| Tasa de símbolo | 72 000 sym/s (ancho de banda de ruido ≈ 72 kHz) | |
| SNR requerida para enganche Viterbi y RS | **5 dB** (teórico Eb/N0 ≈ 2.5–3 dB para QPSK + convolucional 1/2 K=7 + RS(255,223), más 1.5–2 dB de pérdidas de implementación) | comunidad SatDump; teoría de codificación |

Fórmulas:

```
Pr   = PIRE − FSPL + G_ant − L_pol − L_misc − L_cable          [dBW]
C/N0 = Pr − 10·log10(k) − 10·log10(T_sys)   con 10·log10(k) = −228.6 dBW/Hz/K
SNR  = C/N0 − 10·log10(R_s)                 con R_s = 72 000
Margen = SNR − 5 dB
```

Temperatura de sistema: T_sys = T_antena + T_cable + T_receptor, con T_rx = 290·(10^(NF/10) − 1).

### 5.2 Resultados: SNR estimada (dB) frente a elevación

**Entorno rural / campus (T_ant = 1 800 K)**

| Elevación | 5° | 10° | 15° | 20° | 30° | 45° | 60° | 90° |
|---|---|---|---|---|---|---|---|---|
| A. RTL-SDR solo, 5 m RG-58 (T_sys 2 700 K) | 5.5 | 6.9 | 8.2 | 9.4 | 11.5 | 13.7 | 15.2 | 16.3 |
| B. SAWbird+ en la antena + RTL-SDR (T_sys 1 890 K) | 8.0 | 9.4 | 10.7 | 11.9 | 13.9 | 16.2 | 17.7 | 18.7 |
| Margen caso B, PIRE nominal | +3.0 | +4.4 | +5.7 | +6.9 | +8.9 | +11.2 | +12.7 | +13.7 |
| Margen caso B, PIRE −6 dB (N2-3 degradado) | −3.0 | −1.6 | −0.3 | +0.9 | +2.9 | +5.2 | +6.7 | +7.7 |

**Entorno residencial / urbano (T_ant = 6 100 K)**

| Elevación | 5° | 10° | 15° | 20° | 30° | 45° | 60° | 90° |
|---|---|---|---|---|---|---|---|---|
| A. RTL-SDR solo (T_sys 6 190 K) | 1.9 | 3.3 | 4.6 | 5.8 | 7.9 | 10.1 | 11.6 | 12.7 |
| B. SAWbird+ + RTL-SDR (T_sys 6 190 K) | 2.8 | 4.2 | 5.5 | 6.7 | 8.8 | 11.0 | 12.5 | 13.6 |
| Margen caso B, PIRE −6 dB | −8.2 | −6.8 | −5.5 | −4.3 | −2.2 | 0.0 | +1.5 | +2.6 |

### 5.3 Interpretación

- **Con PIRE nominal, un dipolo en V basta** para decodificar desde ~5–10° de elevación en entorno rural y desde ~15–20° en entorno urbano. Es la situación típica con Meteor-M N2-4.
- **Con el N2-3 degradado (−6 dB) el enlace es marginal**: en campus rural con LNA se obtiene lock desde ~15–20° de elevación; en entorno urbano solo por encima de ~45°. Esto coincide con los reportes de la comunidad, que describen la señal del N2-3 "entrando y saliendo" durante el pase.
- **El LNA aporta poco en entorno ruidoso** (1 dB), porque a 137 MHz domina el ruido externo, no el del receptor. Su valor real está en el **filtro SAW**, que evita que la FM comercial y las radios de 150 MHz saturen el RTL-SDR, y en permitir cables largos sin pérdida. Sin filtro, un RTL-SDR cerca de una ciudad suele mostrar 3–6 dB menos de SNR que lo calculado por intermodulación.
- **La ganancia por reflexión en el suelo** (hasta +5 dB a λ/4 sobre lámina) puede convertir un pase marginal en decodificable. Vale la pena probar la antena sobre una lámina metálica de 1.5 × 1.5 m a 54 cm de altura.
- Cada 6 dB de margen extra equivale a bajar la elevación mínima útil unos 10–15°. Si el dipolo no alcanza, el siguiente paso es un QFH (+1–2 dB efectivos por polarización circular) o una Yagi de 3–4 elementos apuntada a mano (+5–7 dB).

---

## 6. Predicción de pases sobre Pabellón de Arteaga (TLE del 9 sep 2026)

Calculado con SGP4 a partir del TLE de CelesTrak (época 2026-252.62). Hora local UTC−6. Solo se listan los pases útiles (elevación máxima ≥ 20°); los demás quedan por debajo del margen calculado para el N2-3.

| Fecha y hora local (AOS → LOS) | Duración | Elev. máx. | Azimut AOS → máx → LOS | Distancia mín. | Sentido | Canales útiles |
|---|---|---|---|---|---|---|
| 09 sep 22:26 → 22:40 | 14.0 min | 25° | 195° → 261° → 330° | 1 576 km | S→N | solo IR (APID 67) |
| 10 sep 09:12 → 09:26 | 13.8 min | 24° | 32° → 98° → 165° | 1 633 km | N→S | VIS + IR |
| 10 sep 10:52 → 11:06 | 14.0 min | 27° | 355° → 289° → 219° | 1 516 km | N→S | VIS + IR |
| 10 sep 22:02 → 22:17 | 15.0 min | 45° | 181° → 262° → 339° | 1 085 km | S→N | solo IR |
| 11 sep 10:28 → 10:43 | 15.0 min | 48° | 3° → 284° → 207° | 1 050 km | N→S | VIS + IR |
| 11 sep 21:39 → 21:54 | 15.3 min | **83°** | 168° → 247° → 347° | 818 km | S→N | solo IR |
| 12 sep 10:05 → 10:20 | 15.2 min | **87°** | 11° → 274° → 194° | 815 km | N→S | VIS + IR |
| 12 sep 21:16 → 21:31 | 15.0 min | 54° | 156° → 77° → 355° | 974 km | S→N | solo IR |

Patrón general: **los pases diurnos ocurren entre las 08:30 y las 11:30 hora local y son descendentes (de norte a sur)**; los nocturnos entre las 20:00 y las 23:30, ascendentes. Cada 3–4 días se repite un pase casi cenital. El TLE indica que el nodo descendente del N2-3 está a las ~09:15 hora solar local (el informe CGMS lo etiqueta "asc", pero la propagación orbital muestra que el cruce diurno es descendente).

Para actualizar la tabla: ejecutar `python scripts/passes.py` después de descargar un TLE nuevo con el enlace de CelesTrak indicado en la sección 2 (el TLE envejece; con más de 7 días el error de tiempo supera 1 min).

---

## 7. Procedimiento para un pase

1. **Un día antes**: descargar TLE, elegir un pase diurno con elevación ≥ 30° (sección 6). Verificar en SatNOGS DB la frecuencia y el modo del N2-3.
2. **Instalación**: conectar dipolo → SAWbird+ → coaxial → RTL-SDR → USB. En SatDump activar bias-tee y comprobar que el LNA calienta ligeramente (consume 170 mA).
3. **10 min antes**: abrir SatDump, pestaña Recorder, sintonizar 137.900 MHz, 1.024 MS/s, ganancia ~25 dB, seleccionar pipeline "METEOR M2-x LRPT 72k", activar *Live processing* y *Record baseband*.
4. **AOS**: al aparecer la señal en la cascada (una banda de ~100 kHz de ancho), pulsar *Start*. Observar la constelación: 4 nubes = buena SNR; una mancha = insuficiente. Si la señal se desvanece, girar la V ±30° hasta recuperar el lock.
5. **Durante el pase**: `Viterbi` verde y `RS` verde o amarillo indican decodificación correcta. Anotar la SNR máxima para comparar con la tabla de la sección 5.
6. **LOS**: pulsar *Stop*. SatDump genera las imágenes por canal y los compuestos en la carpeta de salida. Si el resultado en vivo tiene huecos, reprocesar la grabación baseband desde la pestaña *Offline processing* con `fill_missing` activado.
7. **Registro**: guardar fecha, elevación máxima, SNR máxima, porcentaje de líneas decodificadas y condiciones de la antena. Con 5–10 pases se puede ajustar empíricamente el balance de enlace de la sección 5.

---

## 8. Referencias

- Dascal, P. V. et al. (2015). *LRPT Weather Satellite Image Acquisition Using a SDR-Based Reception System*. Acta Technica Napocensis 56(2). https://users.utcluj.ro/~atn/papers/ATN_2_2015_4.pdf
- Adam 9A4QV (2017). *DIY 137 MHz WX SAT V-dipole antenna*. https://lna4all.blogspot.com/2017/02/diy-137-mhz-wx-sat-v-dipole-antenna.html
- RTL-SDR.com. *Simple NOAA/Meteor Weather Satellite Antenna: A 137 MHz V-Dipole*. https://www.rtl-sdr.com/simple-noaameteor-weather-satellite-antenna-137-mhz-v-dipole/
- RTL-SDR Blog V4 Datasheet v1.0 (2024). https://www.rtl-sdr.com/wp-content/uploads/2024/12/RTLSDR_V4_Datasheet_V_1_0.pdf
- Nooelec. *SAWbird+ NOAA Datasheet rev. 1* (2022). https://www.nooelec.com/store/downloads/dl/file/id/112/product/308/sawbird_noaa_datasheet_revision_1.pdf
- Jacopo's Lair. *METEOR-M (N2-3, N2-4) satellites reception*. https://www.a-centauri.com/articoli/meteor-satellite-reception
- SDR Store. *SatDump V2 with RTL-SDR: Complete Beginner Setup Guide* (2026). https://www.sdrstore.eu/satdump-v2-rtl-sdr-complete-beginner-setup-guide/
- SatDump documentation. https://docs.satdump.org/
- RTL-SDR.com. *Video on Meteor M2-3 LRPT, HRPT and Telemetry Reception* (problema de antena del N2-3). https://www.rtl-sdr.com/video-on-meteor-m2-3-lrpt-hrpt-and-telemetry-reception/
- van der Laan, C. (PA3CVI). *MeteorGIS installation manual v17*. https://leshamilton.co.uk/MANUAL%20versie17.pdf
- ITU-R P.372, *Radio noise* (valores de ruido galáctico y artificial).
- CelesTrak TLE NORAD 57166. https://celestrak.org/NORAD/elements/gp.php?CATNR=57166&FORMAT=TLE
