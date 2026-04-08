# Proyecto de Sensor de Vibracion con Arduino Uno v1.1

Proyecto PlatformIO para Arduino Uno con dos sensores digitales de vibracion SW-420 personalizados, dos LEDs y un buzzer. El objetivo es detectar vibracion y mostrar una respuesta visual y sonora usando componentes simulados en Wokwi.

## Caracteristicas

- **Dos sensores digitales de vibracion**: modulos SW-420 simulados mediante entradas digitales
- **Dos indicadores LED**: LED rojo para el sensor 1 y LED verde para el sensor 2
- **Alertas sonoras**: buzzer con tonos distintos para cada sensor
- **Simulacion en Wokwi**: diagrama completo para probar el circuito virtualmente
- **Monitoreo serial**: salida en tiempo real para observar el estado de los sensores

## Requisitos de hardware

- Arduino Uno
- 2 modulos SW-420 de vibracion
- 2 LEDs (rojo y verde)
- 1 buzzer pasivo (se puede sustituir por DFPlayer)
- Cables jumper

## Configuracion de pines

| Componente | Pin |
|-----------|-----|
| LED 1 (rojo) | 2 |
| LED 2 (verde) | 6 |
| Buzzer | 4 |
| Sensor de vibracion 1 (DO) | 3 |
| Sensor de vibracion 2 (DO) | A5 |

## Diagrama del circuito

El archivo `diagram.json` contiene el circuito completo para Wokwi con:
- placa Arduino Uno
- componentes que simulan los sensores SW-420
- conexiones de LEDs y buzzer
- cableado con colores para facilitar su lectura

## Notas importantes

- **Uso de pin analogico**: el sensor 2 usa el pin `A5` como entrada digital para la senal `DO`.
- **Prueba del circuito**: al activar un sensor, se enciende su LED correspondiente y suena el buzzer.

1. **Arma el hardware** siguiendo la configuracion de pines.
2. **Carga el codigo** usando PlatformIO.
3. **Prueba el comportamiento** activando los sensores de vibracion.
4. **Simula el proyecto** abriendo `diagram.json` en Wokwi.

## Simulacion

Para ejecutar la simulacion en Wokwi:
1. Abre `diagram.json` en VS Code.
2. Haz clic en el boton `Run on Wokwi`.
3. **Haz clic en cada sensor SW-420** para ver sus controles.
4. Usa el control **Activar vibracion** (`0 = apagado`, `1 = encendido`) para simular movimiento.
5. Ajusta la **Sensibilidad** para modificar el comportamiento del sensor.
6. Observa la salida del monitor serial durante la simulacion.

## Compilacion

```bash
pio run  # Compila el proyecto
pio run --target upload  # Compila y carga al Arduino
```

## Estructura del proyecto

```text
|-- diagram.json          # Diagrama del circuito en Wokwi
|-- platformio.ini        # Configuracion de PlatformIO
|-- src/
|   `-- main.cpp          # Programa principal de Arduino
|-- wokwi.toml            # Configuracion de simulacion en Wokwi
|-- include/              # Archivos de cabecera
|-- lib/                  # Librerias del proyecto
`-- test/                 # Archivos de prueba
```

## Historial de versiones

- **v1.1**: implementacion del chip custom SW-420 con control manual de activacion
- **v1.0**: version inicial con sensores digitales, LEDs y buzzer

## Licencia

Este proyecto es de codigo abierto y esta disponible bajo la licencia MIT.
