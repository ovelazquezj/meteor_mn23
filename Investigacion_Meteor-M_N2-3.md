# Investigación: satélite meteorológico Meteor-M N2-3 ("Meteor M2-3")

Fecha de elaboración: 9 de septiembre de 2026
Ámbito: fuentes académicas, documentos oficiales (Roshydromet/Roscosmos, CGMS, OMM) y sitios especializados en recepción de transmisiones de satélites meteorológicos.

> **Nota sobre el nombre.** No existe un satélite llamado "Meteor M-23". La designación correcta es **Meteor-M N2-3** (en ruso «Метеор-М» № 2-3; en la comunidad de radioaficionados "Meteor M2-3"). Es el quinto satélite de la serie Meteor-M y el tercero de la generación N2. Todo este documento se refiere a ese satélite.

---

## 1. Ficha técnica del satélite

| Parámetro | Valor | Fuente |
|---|---|---|
| Nombre oficial | Meteor-M N2-3 (Метеор-М № 2-3) | CGMS-52 WP-01 |
| NORAD ID / COSPAR ID | 57166 / 2023-091A | SatNOGS DB, Gunter's Space Page |
| Lanzamiento | 27 de junio de 2023, 11:34 UTC, Soyuz-2.1b/Fregat-M, cosmódromo de Vostochny (junto con 42 cubesats) | SatNOGS, Everyday Astronaut |
| Fabricante / operador | JSC VNIIEM Corporation (bus) / Roscosmos y Roshydromet | CGMS-53 WP-03 |
| Masa | 2 879 kg (serie: 2 700–2 900 kg) | satellitemap.space, eoPortal |
| Bus / potencia | Resurs-UKP-M, hasta 2 kW, estabilización en 3 ejes | eoPortal |
| Órbita | Heliosíncrona, ~820 km (809–814 km según TLE), inclinación 98.6–98.8°, periodo ~101 min, ~14.2 órbitas/día | CGMS-53, orbitalradar |
| Hora de cruce del ecuador | ~09:30 hora solar local (órbita "de mañana"). El informe CGMS lo etiqueta como ascendente, pero la propagación del TLE del 9 sep 2026 (RAAN 305.8°) muestra que el cruce diurno de las ~09:15 es el **descendente** y el ascendente ocurre a las ~21:15 | CGMS-53 WP-03 (jun 2025); TLE CelesTrak |
| Vida útil prevista | Hasta junio de 2028 (5 años) | WMO OSCAR, CEOS |
| Estado (jun 2025) | "Operativo con limitaciones": falló el enlace de bajada en banda X, por lo que no se transmiten los datos globales ni los del radar SAR | CGMS-52 y CGMS-53 |
| Antecedente | Almacenado desde 2016; lanzamiento pospuesto de 2018 a 2023 | USRadioguy |

Contexto de la constelación (junio 2025): Meteor-M N2-2 fue dado de baja en enero de 2025. Quedan operativos N2-3 y N2-4 (este último lanzado el 29 de febrero de 2024, órbita de tarde, ECT 15:00). Se planean N2-5 (2027), N2-6 (2028), N2-7 (2032), N2-8 (2033) con la misma carga útil, y la nueva generación Meteor-MP después de 2033.

---

## 2. Carga útil (instrumentos)

| Instrumento | Tipo | Características principales |
|---|---|---|
| **MSU-MR** | Radiómetro multiespectral de barrido VIS/IR (equivalente al AVHRR de NOAA) | 6 canales, 1 km en nadir, franja 2 800 km, 1 568 píxeles por línea, ~70 kg, 100 W, 660 kbit/s. Es el instrumento cuyas imágenes se difunden por LRPT y HRPT |
| **KMSS** | Cámaras multiespectrales VIS de resolución media | 3 cámaras (2× MSU-100, 1× MSU-50), 6 canales, 50–60 m y 100–120 m, franja ~960 km, cobertura global en ~3 días |
| **MTVZA-GY** | Radiómetro de microondas imagen/sondeo | 26–29 canales, 10.6–183 GHz, franja ~1 500 km, perfiles de temperatura y humedad, viento sobre el mar |
| **IKFS-2** | Espectrómetro infrarrojo de transformada de Fourier | 5–15 µm, ~2 670 canales, resolución 0.4–0.5 cm⁻¹, huella 30–35 km |
| **MeteoSAR / Severyanin-M** | Radar de apertura sintética banda X (9.623 GHz), antena de fase activa | Franja 450–600 km, resolución 400–1 000 m. Nuevo desde N2-3. En N2-3 sus datos no bajan por la falla en banda X |
| **GGAK-M2** | Complejo heliogeofísico modificado | RIMS-M (espectrómetro de masas), SKIF-6 (radiación corpuscular), GALS-E (rayos cósmicos galácticos) |
| **SSPD / DCS** | Sistema de recolección de datos de plataformas | Enlace ascendente 406 MHz |
| **RK-SM-MKA** | Repetidor COSPAS-SARSAT | 406 MHz ↑ / 1 544.5 MHz ↓ |

Canales espectrales del MSU-MR (Dascal et al., 2015; SatDump):

| Canal | Banda | Rango nominal | APID en LRPT |
|---|---|---|---|
| 1 | Visible | 0.5–0.7 µm | 64 |
| 2 | VNIR | 0.7–1.1 µm | 65 |
| 3 | SWIR | 1.6–1.8 µm | 66 |
| 4 | MWIR | 3.5–4.1 µm | 67 |
| 5 | TIR | 10.5–11.5 µm | 68 |
| 6 | TIR | 11.5–12.5 µm | 69 |

---

## 3. Enlaces de transmisión (datos oficiales de Roshydromet)

Según los informes CGMS-52 (2024) y CGMS-53 (2025), Meteor-M N2-3 tiene tres líneas de bajada:

| Enlace | Banda / frecuencia | Tasa | Uso | Estado en N2-3 |
|---|---|---|---|---|
| Datos globales | Banda X, 8.192 y 8.320 GHz (2 canales) | 122.88 Mbit/s por canal | Volcado de datos globales y SAR sobre los centros de SRC Planeta | **No operativo** (falla del enlace) |
| HRPT (AHRPT) | Banda L, 1 700 MHz (1 705 MHz según OSCAR) | 665.4 kbit/s | Difusión directa de MSU-MR a resolución completa + MTVZA-GY + DCP + telemetría | Operativo |
| LRPT | VHF, 137.1 / 137.9 / 137.9125 MHz | 72 o 80 kbit/s | Difusión directa de 3 canales MSU-MR comprimidos | Operativo con señal reducida |

Otros transmisores registrados en SatNOGS: telemetría en banda S (3 405.235 MHz, 32 kbps) y SARSAT en 1 544.5 MHz (BPSK 2 400 bps).

### 3.1 LRPT (Low Rate Picture Transmission), enlace VHF de 137 MHz

Es el enlace de interés para estaciones terrenas académicas de bajo costo. Especificaciones consolidadas:

- **Frecuencias**: 137.900 MHz (principal en N2-3) y 137.100 MHz (respaldo). El operador las cambia con cierta frecuencia; SatNOGS lista ambas frecuencias con ambas tasas de símbolo. En marzo de 2025 USRadioguy reporta N2-3 en 137.900 MHz a 72 k; SDR-es (marzo 2024) reporta N2-3 en 137.900 y N2-4 en 137.100.
- **Polarización**: circular derecha (RHCP).
- **Potencia**: PIRE 3.2–8 dBW (2–6.3 W) según la especificación LRPT.
- **Modulación**: QPSK (modo 72 k) u OQPSK (modo 80 k). Tasa de símbolo 72 000 o 80 000 sym/s; tasa binaria codificada 144 o 160 kbit/s. Ancho de banda ocupado ~120–150 kHz.
- **Codificación de canal** (concatenada, compatible CCSDS):
  1. Compresión de imagen tipo JPEG (DCT 8×8, MCU) de los canales del MSU-MR, empaquetada en paquetes fuente CCSDS por APID.
  2. Multiplexado en VCDU/M_PDU y tramas CADU de 1 024 bytes con palabra de sincronismo de 32 bits **0x1ACFFC1D**.
  3. Aleatorización (scrambler CCSDS).
  4. Reed-Solomon RS(255,223), corrige hasta 16 símbolos por bloque.
  5. En modo 80 k se añade **entrelazado** (interleaving) convolucional; en 72 k no hay entrelazado.
  6. Código convolucional tasa 1/2, longitud de restricción K=7, polinomios 171/133 octal (0x79/0x5B), decodificado con Viterbi de decisión suave.
  7. Codificación diferencial en algunos modos (soportada por SatDump y meteor_decode).
- **Contenido**: 3 de los 6 canales del MSU-MR (seleccionables por el operador). En N2-3 (2024–2025) se transmite el "modo 123": APID 64 (0.6 µm), 65 (0.9 µm) y 67 (3.8 µm). Segmentos de 8×112 píxeles, líneas de 1 568 píxeles, ~1 km/píxel en nadir. APID 70 lleva telemetría/calibración.
- **Comparación con APT analógico de NOAA**: 3 canales en vez de 2, 10 bits y 1 km/píxel frente a 8 bits y 4 km/píxel (12× más resolución, 4× más precisión).
- **Anomalía conocida**: tras el lanzamiento, varios receptores (dereksgc, rtl-sdr.com) detectaron que la antena QFH de 137 MHz del satélite no se desplegó completamente. Resultado: señal LRPT más débil de lo esperado, sobre todo a baja elevación. WMO OSCAR y sigidwiki lo registran como "reduced signal strength".

### 3.2 HRPT (High Resolution Picture Transmission), banda L de 1.7 GHz

- Frecuencia 1 700 MHz, ancho de banda ~3 MHz, RHCP, 5 W.
- Modulación PSK/PM con codificación Manchester: "1" = símbolo "10", "0" = "01". Tasa de datos 665.4 kbit/s (tasa de transporte 1 330.8 kbit/s).
- Tramas de 1 024 bytes enviadas de forma continua (multiplexado por división de tiempo), bit más significativo primero.
- Contenido: 6 canales del MSU-MR a resolución completa (líneas de 1 568 píxeles, 10 bits), 30 canales del MTVZA-GY, datos DCP, telemetría y reloj de a bordo.
- Formato distinto del HRPT de NOAA; incompatible con decodificadores NOAA. Roshydromet publica la descripción del formato en el sitio de SRC Planeta (planet.iitp.ru / planet.rssi.ru), que desde fuera de Rusia responde de forma intermitente.
- Requiere antena direccional (plato de 60–90 cm o hélice) con seguimiento y LNA para 1.7 GHz.

---

## 4. Fuentes académicas y oficiales

### 4.1 Artículos revisados por pares y tesis

1. **Dascal, P. V., Dolea, P., Cristea, O., Palade, T. (2015).** "LRPT Weather Satellite Image Acquisition Using a SDR-Based Reception System". *Acta Technica Napocensis – Electronics and Telecommunications*, 56(2), 20–25. Universidad Técnica de Cluj-Napoca. Describe una estación con antena QFH (diseño W3KH, ½ vuelta, ½ λ, ganancia ~4 dBi), downconverter de 20 dB/0.5 dB NF, receptor SDR-IQ y decodificación offline; mide que se requieren 5–10 dB de SNR para enganchar el lazo Costas y que la demodulación QPSK es fiable por encima de 15° de elevación. Incluye la tabla de bandas del MSU-MR y referencias a la especificación CGMS LRPT/AHRPT. PDF: https://users.utcluj.ro/~atn/papers/ATN_2_2015_4.pdf
2. **"SDR Based Ground Station for Image Reception from Weather Satellites" (2020).** ResearchGate, publicación 342199345. Estación de bajo costo con SDR para NOAA APT y Meteor-M2 LRPT. https://www.researchgate.net/publication/342199345
3. **Friedt, J.-M. (2019).** "Decoding Meteor-M2: QPSK, Viterbi, Reed Solomon and JPEG", FOSDEM 2019, Free Software Radio devroom. Recorrido completo de la cadena de decodificación con GNU Radio. Artículo: http://jmfriedt.free.fr/glmf_meteor_eng.pdf ; diapositivas: http://jmfriedt.free.fr/fosdem2019_meteor.pdf ; video: https://video.fosdem.org/2019/AW1.120/sdr_meteorm2n.mp4
4. **Xiao, H. et al. (2024).** "First trial for the assimilation of radiance data from MTVZA-GY on board the new Russian satellite Meteor-M N2-2 in the CMA-GFS 4D-VAR system". *Quarterly Journal of the Royal Meteorological Society*, 150(765), 5000–5019. https://doi.org/10.1002/qj.4853 (mismo instrumento que vuela en N2-3).
5. **Eresmaa, R. et al. (2021).** "Infrared Fourier Spectrometer 2 (IKFS-2) radiance assimilation at ECMWF". *QJRMS*. https://doi.org/10.1002/qj.3908
6. **Golomolzin, V. et al. (2019).** "Hyperspectral infrared atmospheric sounder IKFS-2 on Meteor-M No. 2 – four years in orbit". *JQSRT*. https://www.sciencedirect.com/science/article/pii/S0022407319300597
7. **MDPI Atmosphere (2025).** "Assessing Total and Tropospheric Ozone via IKFS-2 Infrared Measurements on Meteor-M No. 2". https://www.mdpi.com/2073-4433/16/7/777
8. **Tesis (español):** "Desarrollo de una estación de recepción de imágenes de satélites meteorológicos LEO usando SDR y seguimiento con antenas monopulso" (ResearchGate 384560049); "Diseño de una estación terrena SDR para satélites de órbita baja" (Fundación Universitaria Los Libertadores, ResearchGate 353674566); "Construcción y Operación de Estación Terrena" (Universidad de la República, Uruguay), https://www.colibri.udelar.edu.uy/jspui/bitstream/20.500.12008/22675/1/GMM19.pdf

No se localizaron artículos revisados por pares (2024–2026) dedicados específicamente a los resultados en órbita del N2-3. La literatura académica sobre la serie se centra en N2 y N2-2; los resultados del N2-3 aparecen en informes oficiales (CGMS) y en prensa de Roscosmos.

### 4.2 Documentos oficiales

- **CGMS-52-joint-ROSHYDROMET/ROSCOSMOS-WP-01** (6 jun 2024). Estado de la constelación rusa; primera mención oficial de la falla del enlace en banda X del N2-3. https://www.cgms-info.org/Agendas/GetWpFile.ashx?wid=9bef008a-f616-4c28-8d92-7f35edbd4c25&aid=5d051fff-1e59-482b-8083-0712508e4d57
- **CGMS-53-ROSHYDROMET-WP-03** (5 jun 2025). Actualización: N2-2 dado de baja; N2-3 y N2-4 "operativos con limitaciones"; plan de lanzamientos hasta Meteor-MP. https://www.cgms-info.org/Agendas/GetWpFile.ashx?wid=6e57b9e6-9387-4e98-9a9b-e09614333545&aid=f756cf31-080b-4292-9abc-013e8f4457a3
- **WMO OSCAR, ficha Meteor-M N2-3**: https://space.oscar.wmo.int/satellites/view/meteor_m_n2_3 ; ficha MSU-MR: https://space.oscar.wmo.int/instruments/view/msu_mr
- **CEOS EO Handbook, misión 813**: https://database.eohandbook.com/database/missionsummary.aspx?missionID=813
- **eoPortal, Meteor-M2 Meteorological Mission** (ESA): https://www.eoportal.org/satellite-missions/meteor-m-2
- **Gunter's Space Page**: https://space.skyrocket.de/doc_sdat/meteor-m-2-1.htm
- **SRC Planeta (Roshydromet)**, portal de calibración/validación y datos IKFS-2: http://planet.rssi.ru/calval/ (acceso intermitente desde el exterior)
- **Comisión Estatal rusa (2 dic 2024)**: fin de pruebas de vuelo del complejo Meteor-3M con N2-4 y recomendación de aceptación en operación. https://rg.ru/2024/12/02/goskomissiia-zaiavila-ob-okonchanii-letnyh-ispytanij-kompleksa-meteor-3m.html
- **Roscosmos / EIS (28 jun 2023)**: nota sobre la instrumentación del N2-3. https://eis.su/apparatura-sputnika-meteor-m-%E2%84%962-3-povysit-kachestvo-monitoringa-zemli/

### 4.3 Sitios especializados en recepción de señales

- **SatNOGS DB (Libre Space Foundation)**, transmisores y estado: https://db.satnogs.org/satellite/TLCE-8079-2988-7210-7028/
- **Signal Identification Wiki**: LRPT https://www.sigidwiki.com/wiki/Low_Rate_Picture_Transmission_(LRPT) ; HRPT https://www.sigidwiki.com/wiki/METEOR-M_High_Resolution_Picture_Transmission_(HRPT)
- **USRadioguy**, tabla de estado de la serie y modos APID: https://usradioguy.com/meteor-satellite/ ; página del N2-3: https://usradioguy.com/satellites/meteor-m-no-2-3/
- **RTL-SDR.com**: primeras imágenes del N2-3 (28 jun 2023) https://www.rtl-sdr.com/meteor-m2-3-now-in-orbit-and-transmitting-weather-images/ ; video LRPT/HRPT/telemetría y problema de antena https://www.rtl-sdr.com/video-on-meteor-m2-3-lrpt-hrpt-and-telemetry-reception/ ; tutorial LRPT https://www.rtl-sdr.com/rtl-sdr-tutorial-receiving-meteor-m-n2-lrpt-weather-satellite-images-rtl-sdr/
- **SatDump** (software de referencia): pipelines `meteor_m2-x_lrpt` (72k), `meteor_m2-x_lrpt_80k`, `meteor_hrpt`. Documentación: https://docs.satdump.org/ ; https://deepwiki.com/SatDump/SatDump/6.3-meteor-and-metop-satellites
- **Decodificadores de código abierto**: meteor_demod y meteor_decode (dbdexter) https://github.com/dbdexter-dev/meteor_decode ; meteor_decoder (artlav) https://github.com/artlav/meteor_decoder ; scripts GNU Radio https://github.com/otti-soft/meteor-m2-lrpt ; guía LRPT-Decoder + MeteorGIS https://github.com/NAP3XD/Setup-Meteor-M-N2-N2-2-with-LRPT-Decoder-and-MeteorGIS
- **Análisis técnico del protocolo**: https://meteorm2.particlesector.com/technical/
- **Seguimiento orbital (TLE)**: https://www.n2yo.com/satellite/?s=57166 ; https://orbitalradar.com/satellite/57166 ; CelesTrak grupo "weather".
- **En español**: SDR-es https://sdr-es.com/recepcion-satelites-meteorologicos-meteor/ ; Astronáutica Amateur https://sites.google.com/site/astronauticamateur/taller-de-sat%C3%A9lites/meteor-m

---

## 5. Recomendaciones para una estación receptora académica

Requisitos mínimos para recibir LRPT del N2-3 con equipo de bajo costo, derivados de Dascal et al. (2015), rtl-sdr.com y SatDump:

1. **Antena**: QFH o V-dipolo a 137 MHz, RHCP. Dada la señal reducida del N2-3, conviene QFH bien construida y con LNA en la antena (ganancia ~20 dB, NF < 1 dB) y filtro pasabanda de 137 MHz.
2. **Receptor**: RTL-SDR v3/v4, Airspy o similar. Muestreo ≥ 150 kS/s (típico 1–2.4 MS/s con decimación).
3. **Software**: SatDump (Windows/Linux/macOS/Android) con el pipeline "METEOR M2-x LRPT" 72k u 80k según el modo activo; alternativas SDR++ con demodulador Meteor, o SDR# + plugin Meteor Demodulator + LRPT Decoder + MeteorGIS.
4. **Seguimiento**: Gpredict u Orbitron con TLE del NORAD 57166; el desplazamiento Doppler a 137 MHz es ~±3 kHz.
5. **Ventana útil**: pases con elevación > 15–20°; en pases nocturnos los canales visibles (APID 64/65) no llevan información, solo el IR (APID 67).
6. **Verificación de modo**: antes de cada campaña, comprobar en SatNOGS DB o USRadioguy la frecuencia (137.9 vs 137.1 MHz) y la tasa (72k vs 80k) vigentes, ya que Roshydromet las cambia sin aviso.
7. **Para HRPT** (1.7 GHz): plato de 60–90 cm o hélice, LNA de banda L, SDR con ≥ 3 MHz de ancho de banda y seguimiento motorizado o manual; SatDump pipeline "METEOR HRPT". Permite los 6 canales del MSU-MR a resolución completa y los datos del MTVZA-GY.

---

## 6. Vacíos y advertencias

- Las frecuencias y tasas LRPT publicadas por las distintas fuentes difieren según la fecha; este documento reporta la última información disponible con su fecha.
- La hora de cruce del ecuador del N2-3 aparece como 09:30 ascendente en CGMS-53 (2025) y como 15:00 ascendente en WMO OSCAR; se prioriza el informe de Roshydromet.
- El sitio de SRC Planeta con la descripción oficial de los formatos HRPT/LRPT (planet.iitp.ru) no respondió durante esta investigación desde fuera de Rusia.
- No se encontró literatura revisada por pares específica del N2-3 en IEEE, Elsevier, Springer o MDPI (2023–2026).
