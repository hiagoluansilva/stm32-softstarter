# STM32 Soft Starter — Partida Suave de Motor

🇧🇷 **Português** | 🇺🇸 [English](#english)

---

## Português

Controlador de partida suave para motor elétrico baseado em STM32F4xx, com interface LCD I2C, ADC, DMA e USART.

### O que faz
- Controla a rampa de aceleração/desaceleração do motor via PWM
- Lê realimentação analógica via **ADC + DMA**
- Exibe status em **display LCD via I2C**
- Comunica via **USART** para monitoramento externo
- Parâmetros configuráveis: `temp_sub` (3–55 s) e `temp_des` (3–55 s)

### Periféricos utilizados
| Periférico | Função |
|---|---|
| ADC + DMA | Leitura de corrente/tensão |
| I2C | Comunicação com LCD |
| TIM | Base de tempo PWM |
| USART | Monitoramento serial |

### Parâmetros de controle
- Tempo de subida (`temp_sub`): **3 a 55 segundos**
- Tempo de descida (`temp_des`): **3 a 55 segundos**
- Microcontrolador: STM32F4xx (Atollic TrueSTUDIO)

---

## English

Soft starter controller for electric motors based on STM32F4xx, with I2C LCD interface, ADC, DMA, and USART.

### What it does
- Controls motor acceleration/deceleration ramp via PWM
- Reads analog feedback via **ADC + DMA**
- Displays status on **I2C LCD display**
- Communicates via **USART** for external monitoring
- Configurable parameters: `temp_sub` (3–55 s) and `temp_des` (3–55 s)

### Peripherals used
| Peripheral | Function |
|---|---|
| ADC + DMA | Current/voltage reading |
| I2C | LCD communication |
| TIM | PWM time base |
| USART | Serial monitoring |

### Control parameters
- Ramp-up time (`temp_sub`): **3 to 55 seconds**
- Ramp-down time (`temp_des`): **3 to 55 seconds**
- MCU: STM32F4xx (Atollic TrueSTUDIO)
