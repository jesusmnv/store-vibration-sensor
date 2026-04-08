#include "wokwi-api.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
  pin_t pin_vcc;
  pin_t pin_gnd;
  pin_t pin_do;
  uint32_t sensitivity;
  uint32_t vibration_active;
  uint32_t timer_id;
  uint32_t vibration_counter;
  uint32_t attr_sensitivity;
  uint32_t attr_trigger;
} chip_state_t;

static void on_timer_tick(void *user_data);

static void set_sensitivity(void *user_data, const char *attr, const char *value) {
  // Sin uso: se mantiene la lectura por sondeo periodico.
}

static void set_trigger(void *user_data, const char *attr, const char *value) {
  // Sin uso: se mantiene la lectura por sondeo periodico.
}

static void chip_pin_change(void *user_data, pin_t pin, uint32_t value) {
  // Cambios en VCC o GND. Se deja como punto de extension, aunque aqui no se usa.
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  memset(chip, 0, sizeof(chip_state_t));
  
  // Inicializa los pines del modulo.
  chip->pin_vcc = pin_init("VCC", INPUT);
  chip->pin_gnd = pin_init("GND", INPUT);
  chip->pin_do = pin_init("DO", OUTPUT_HIGH);  // En reposo el SW-420 entrega HIGH.
  
  // Inicializa los controles visibles en Wokwi.
  chip->attr_sensitivity = attr_init("sensitivity", 5);
  chip->attr_trigger = attr_init("trigger", 0);
  
  // Valores iniciales del estado interno.
  chip->sensitivity = 5;
  chip->vibration_active = 0;
  chip->vibration_counter = 0;
  
  // Observa VCC y GND por si mas adelante se quiere reaccionar a cambios de alimentacion.
  const pin_watch_config_t vcc_config = {
    .edge = BOTH,
    .pin_change = chip_pin_change,
    .user_data = chip,
  };
  pin_watch(chip->pin_vcc, &vcc_config);
  pin_watch(chip->pin_gnd, &vcc_config);
  
  // El pin DO inicia en HIGH, que representa ausencia de vibracion.
  pin_write(chip->pin_do, HIGH);
  
  // Inicia un temporizador para revisar periodicamente los controles del chip.
  const timer_config_t timer_config = {
    .callback = on_timer_tick,
    .user_data = chip,
  };
  chip->timer_id = timer_init(&timer_config);
  timer_start(chip->timer_id, 200, true);  // Revisa el estado cada 200 ms.
}

// Lee los controles del chip y actualiza la salida digital segun el estado simulado.
static void on_timer_tick(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  
  // Lee el valor actual de los controles.
  uint32_t current_sensitivity = attr_read(chip->attr_sensitivity);
  uint32_t trigger_pressed = attr_read(chip->attr_trigger);
  
  // Actualiza la sensibilidad cuando cambia y permanece dentro del rango valido.
  if (current_sensitivity != chip->sensitivity && current_sensitivity >= 1 && current_sensitivity <= 10) {
    chip->sensitivity = current_sensitivity;
  }
  
  // Mientras el control trigger este activo, el sensor simula vibracion.
  if (trigger_pressed) {
    if (!chip->vibration_active) {
      // Activa la vibracion simulada.
      chip->vibration_active = 1;
      pin_write(chip->pin_do, LOW);
    }
    // Mantiene la vibracion mientras el control siga activo.
  } else {
    if (chip->vibration_active) {
      // Finaliza la vibracion simulada.
      chip->vibration_active = 0;
      pin_write(chip->pin_do, HIGH);
    }
  }
}

// Referencia historica:
// el temporizador periodico se inicializa dentro de chip_init().
// chip->timer_id = timer_init(on_timer_tick, chip);
