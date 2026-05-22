#include "main.h"

// ===== CONFIGURE AQUI O HORÁRIO DE ACORDAR =====
#define WAKE_HOUR 6
#define WAKE_MINUTE 30
#define WAKE_SECOND 0

void entrarEmSleep()
{
    esp_sleep_enable_timer_wakeup(buscarProximoHorario()); // Converte ms para us
    esp_deep_sleep_start();
}
