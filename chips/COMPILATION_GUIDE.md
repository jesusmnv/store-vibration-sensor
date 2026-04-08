# Guia de Compilacion del Chip SW-420

## Resumen
Este es un chip custom de Wokwi que simula un modulo digital SW-420 con tres pines: `VCC`, `GND` y `DO`.

## Archivos
- `sw420-vibration-sensor.chip.c` - implementacion del chip en C
- `sw420-vibration-sensor.chip.json` - metadatos del chip y definicion de pines
- `sw420-vibration-sensor.chip.wasm` - binario WebAssembly compilado

## Metodos de compilacion

### Opcion 1: usar Wokwi CLI
```bash
# Instala wokwi-cli si aun no esta disponible
npm install -g wokwi-cli

# Entra al directorio de chips
cd /home/jmart/PlatformIO/Projects/test/chips

# Compila el codigo C a WebAssembly
wokwi-cli chip compile sw420-vibration-sensor.chip.c -o sw420-vibration-sensor.chip.wasm
```

### Opcion 2: compilacion manual con WASI
```bash
# Requiere clang y WASI SDK
clang --target=wasm32-unknown-wasi \
  --sysroot /opt/wasi-libc \
  -nostartfiles \
  -Wl,--import-memory \
  -Wl,--export-table \
  -Wl,--no-entry \
  -o sw420-vibration-sensor.chip.wasm \
  sw420-vibration-sensor.chip.c
```

### Opcion 3: usar Docker
```bash
docker run --rm -v $(pwd):/workspace wokwi/wokwi-cli \
  chip compile /workspace/sw420-vibration-sensor.chip.c \
  -o /workspace/sw420-vibration-sensor.chip.wasm
```

## Integracion con Wokwi

Una vez compilado, el chip queda disponible para la simulacion:

1. `wokwi.toml` incluye la referencia al chip custom
2. `diagram.json` usa el componente `chip-sw420-vibration-sensor`
3. Al ejecutar Wokwi, el simulador carga el binario WASM

## Caracteristicas

- **Interfaz de 3 pines**: `VCC`, `GND`, `DO`
- **Control de sensibilidad**: ajuste de 1 a 10
- **Salida digital**: cambia de estado segun la vibracion simulada
- **Voltaje de operacion**: 3.3 V a 5 V simulado
- **Comportamiento realista**: reproduce la logica basica del modulo SW-420

## Uso en diagram.json

```json
{
  "id": "vibration-sensor-1",
  "type": "chip-sw420-vibration-sensor",
  "left": 300,
  "top": 100,
  "attrs": {
    "sensitivity": "5"
  }
}
```

Conecta los pines asi:
```json
["vibration-sensor-1:VCC", "uno:5V", "red", []],
["vibration-sensor-1:GND", "uno:GND", "black", []],
["vibration-sensor-1:DO", "uno:7", "green", []]
```

## Siguientes pasos

1. Compila el archivo WASM con alguno de los metodos anteriores
2. Reinicia el simulador de Wokwi
3. El sensor aparecera en tu circuito
4. Haz clic en el sensor dentro de Wokwi para ajustar sus controles
