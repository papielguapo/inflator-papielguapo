# INFLATOR PAPIELGUAPO

**Versión 1.2.1 · Windows x64 · VST3**

Procesador de densidad armónica para dar presencia y cuerpo con Input, Effect, Curve y Output; incluye CLIP y BAND SPLIT.

[Descargar](https://github.com/papielguapo/inflator-papielguapo/releases/latest) · [Console Link](https://github.com/papielguapo/console-link-papielguapo) · [VCA Comp](https://github.com/papielguapo/vca-comp-papielguapo)

![Interfaz actual de INFLATOR](docs/editor.png)

VST3 independiente de papielguapo, C++17 / JUCE 8. El motor se ha reconstruido mediante REA del Oxford Inflator Native 1.7.1.3039 instalado y contrastado con renders de referencia. El producto no carga ni incluye el plugin original y funciona sin Sonnox instalado.

## Motor y controles

Se sustituyen la curva aproximada y los filtros anteriores por la curva, filtros Band Split a 240/2400 Hz, límites, escala de ganancia y suavizado recuperados del binario. Input −6…+12 dB, Effect 0…100 %, Curve −50…+50 y Output −12…0 dB. Las etiquetas de dB siguen la escala nominal del original; el DSP reproduce su cálculo interno con redondeos float. Los siete controles conservan su valor normalizado sin cuantización.

IN apagado conserva ganancias y limitación de entrada, como el original. CLIP activo limita antes de la curva. Los filtros y el suavizado conservan estado entre bloques. Latencia cero, entrada/salida mono o estéreo. La validación directa del original se ha realizado sobre la ruta estéreo float32.

## Evidencia y límites

Referencia original SHA256: `d6696ecf9969203b40493c62b3656dc99ffabd2d04547fdcfdce782952416a97`.

- Catorce vectores estéreo de ocho segundos: trece coinciden bit a bit; Band Split tiene diferencia máxima de 3.55e−15.
- Automatización: 768.000 muestras coinciden bit a bit en la prueba de tres cambios simultáneos de controles.
- Matriz de 44.1/48/96/192 kHz y bloques 1/127/512/2048: diferencia máxima de 1.78e−15.
- Hay señales de silencio, impulsos, tonos, ruido, asimetrías de canal y sobrecarga; también se comprueban extremos de controles.

Estas mediciones establecen equivalencia en los casos probados, no una prueba universal de identidad binaria. El original usa x87; quedan diferencias ínfimas en muestras casi silenciosas de Band Split. No están validados contra el original la ruta mono, float64, modos de dithering/wordlength ni frecuencias fuera de la matriz. Los medidores y su caída visual son propios.

Los resultados completos y el bundle REA se conservan localmente en `Analysis/`; el repositorio público incluye [mediciones estáticas](docs/reference-static-measurements.csv) y [ajuste documentado](docs/static-fit.json). `Source/OxfordCore.h` contiene el núcleo autónomo; el host que carga el original se usa solo para investigación y no se distribuye dentro del VST3. Las sesiones antiguas pueden sonar distinto: ahora se usa el motor reconstruido y los rangos originales.

Validación local del producto integrado: `Analysis/integrated-comparison.json`; pluginval nivel 5 SUCCESS. Las cifras anteriores corresponden a esa verificación documentada de 1.2.0.

## Interfaz

Skin unificada con VCA COMP y Console Link: marco metálico, contorno interior redondeado, cabecera STEREO / 500, tornillos y firma con la misma proporción. IN/OUT mantienen escala térmica de frío a amarillo, naranja y rojo. Se conservan cuatro knobs, tres botones cuadrados y cuatro tornillos. En 1.2.1 se elimina el medidor RMS central y ACTIVITY pasa al centro superior entre EFFECT y CURVE; mantiene su lectura L/R y su escala naranja/amarilla. EFFECT y CURVE quedan arriba; INPUT y OUTPUT debajo. El DSP de audio no cambia. ACTIVITY usa un degradado naranja y amarillo. CLIP activo se ilumina rojo. Formato 420 × 744, escalable proporcionalmente de 100 a 672 píxeles de ancho. Recuerda el último tamaño en preferencias y el tamaño guardado por instancia en el proyecto. Los tests usan preferencias aisladas.

Nombre de plugin y archivo: INFLATOR. Se mantienen los identificadores VST3 y los siete IDs de parámetros.


## Compilar

```powershell
cmake -S . -B build -A x64 -DJUCE_PATH="C:/ruta/JUCE"
cmake --build build --config Release --target PapiInflate_VST3 InflateChecks InflateRender --parallel 4
ctest --test-dir build -C Release --output-on-failure
```

El núcleo se compila con `/fp:strict` en MSVC. El VST3 queda en `build/PapiInflate_artefacts/Release/VST3/`.

## Descarga

[VST3 Windows x64, versión 1.2.1](https://github.com/papielguapo/inflator-papielguapo/releases/tag/v1.2.1). Descomprime y copia la carpeta completa `INFLATOR.vst3` a `C:/Program Files/Common Files/VST3/`. Reinicia el DAW tras actualizar.
