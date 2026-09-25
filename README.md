# Meteor-M N2-3: estación receptora y estación meteorológica

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25427637.svg)](https://doi.org/10.5281/zenodo.25427637)

Proyecto académico. Ubicación de referencia usada en los cálculos: Pabellón de Arteaga, Aguascalientes (22.15° N, 102.27° O, ~1900 m).

Dos trabajos complementarios bajo un mismo techo: recibir las imágenes que emite un satélite meteorológico polar, y construir una estación meteorológica terrestre que mida las mismas variables desde el suelo. Juntos permiten comparar lo que ve el satélite con lo que ocurre bajo él.

---

## Qué hay aquí

### 1. Recepción del satélite Meteor-M N2-3

Investigación y diseño de la estación terrena para captar las transmisiones LRPT del satélite ruso Meteor-M N2-3 (NORAD 57166) en la banda de 137 MHz.

| Documento | Contenido |
|---|---|
| [`Investigacion_Meteor-M_N2-3.md`](Investigacion_Meteor-M_N2-3.md) | Ficha técnica del satélite, instrumentos, enlaces de bajada y estado operativo, con fuentes académicas y documentos oficiales de Roshydromet |
| [`Estacion_Receptora_Hardware_Software_y_Calculo_Dipolo.md`](Estacion_Receptora_Hardware_Software_y_Calculo_Dipolo.md) | Hardware y software necesarios, cálculo de la antena dipolo en V y balance de enlace completo |
| [`Guia_Prueba_de_Campo.md`](Guia_Prueba_de_Campo.md) | Cómo conectar el hardware comprado, instalar SatDump en Windows, probar en el banco y recibir el primer pase en campo |

Puntos clave de esa parte:

- El satélite se llama **Meteor-M N2-3**, no "Meteor M-23". Transmite LRPT en 137.9 MHz con OQPSK.
- Su antena de 137 MHz **no se desplegó bien** tras el lanzamiento, así que la señal es más débil de lo normal y el enlace resulta marginal con una antena sencilla.
- El pin ADC del que se habla en la estación meteorológica **no tiene nada que ver** con este apartado.

**Scripts** en [`scripts/`](scripts/):

| Script | Para qué |
|---|---|
| `calc_meteor.py` | Dimensiones del dipolo, geometría de los pases y balance de enlace |
| `passes.py` | Predicción de pases sobre Pabellón de Arteaga a partir de un TLE |
| `tle_57166.txt` | Elementos orbitales del satélite (envejecen: descargar de CelesTrak antes de usar) |

**Fuentes primarias** listadas en [`fuentes/`](fuentes/) con su enlace oficial: informes CGMS de Roshydromet, el artículo de Dascal et al. sobre recepción LRPT con SDR, y las hojas de datos del receptor y del amplificador.

### 2. Estación meteorológica LoRaWAN

Nodo con **Heltec CubeCell HTCC-AB01** que mide temperatura, humedad, presión, luz y lluvia, y las envía cada 60 segundos por LoRaWAN a un servidor ChirpStack.

Todo en [`cubecell-estacion-meteo/`](cubecell-estacion-meteo/):

| Archivo | Contenido |
|---|---|
| [`README.md`](cubecell-estacion-meteo/README.md) | Guía completa paso a paso, desde el join hasta la alimentación solar |
| [`HALLAZGOS.md`](cubecell-estacion-meteo/HALLAZGOS.md) | Los fallos reales de la puesta en marcha y cómo se resolvieron |
| `sketches/cubecell_meteo/` | Firmware de la estación |
| `sketches/test_*/` | Sketches de diagnóstico, uno por sensor |
| `scripts/monitor_serial.ps1` | Monitor del puerto serie con registro |
| `payload_decoder.js` | Codec para ChirpStack |

**Estado: los cuatro sensores verificados en hardware** el 20 de septiembre de 2026.

| Sensor | Mide | Verificado |
|---|---|---|
| DHT11 | temperatura y humedad | 24 °C, 49 %HR |
| BMP280 | presión y temperatura | 26.7 °C, 809.6 hPa |
| BH1750 | luz ambiente | 19 lux |
| MH-RD | lluvia | conmuta al mojar |

**Antes de replicar el montaje, lee [`HALLAZGOS.md`](cubecell-estacion-meteo/HALLAZGOS.md).** Recoge varios comportamientos de esta plataforma que no están en ninguna hoja de datos y que hacen que un sensor sano parezca averiado.

---

## Credenciales

El firmware necesita las credenciales OTAA de tu dispositivo LoRaWAN. **No están en el repositorio**, porque la Application Key es un secreto y esto es público. Hay dos plantillas:

```bash
cd cubecell-estacion-meteo
cp credentials.json.example credentials.json
cp sketches/cubecell_meteo/config_lorawan.h.example sketches/cubecell_meteo/config_lorawan.h
```

Después edita ambos y pon tu Application Key. El Device EUI y el Join EUI son identificadores públicos y ya vienen puestos; solo la Application Key es secreta.

---

## Cómo se relacionan las dos partes

La estación receptora capta imágenes de nubes, temperatura de superficie y cobertura desde 820 km de altura, con una resolución de 1 km por píxel. La estación meteorológica mide las mismas magnitudes en un punto concreto del suelo, cada minuto.

Contrastar ambas series es el objetivo docente: permite ver de primera mano por qué un dato satelital necesita validación en tierra, y qué se pierde y qué se gana en cada escala de medida.

---

## Dependencias

Para la parte de satélite: Python 3 con `sgp4`, y SatDump para decodificar las transmisiones.

Para la estación meteorológica: Arduino IDE 2.x con el paquete CubeCell 1.4.0 de Heltec, o bien `arduino-cli`. Windows PowerShell para el monitor serie, sin instalar nada más.
