# stm32-softstarter

Soft Starter para motor de indução com controle de rampa de tensão, display LCD I2C e interface serial. Desenvolvido com STM32F446RE.

## Descrição

Sistema de partida suave que controla a tensão aplicada ao motor durante a aceleração e desaceleração, reduzindo corrente de pico e estresse mecânico. Parâmetros de tempo de subida e descida são configuráveis via interface.

## Hardware

- Microcontrolador: STM32F446RE (Nucleo-F446RE)
- Display: LCD 16×2 via I2C
- Comunicação: USART serial

## Periféricos utilizados

| Periférico | Função |
|------------|--------|
| ADC + DMA | Leitura de grandezas analógicas |
| I2C | Display LCD |
| TIM | Geração PWM / base de tempo |
| USART | Comunicação com IHM |
| GPIO | Botões e sinais de controle |

## Parâmetros configuráveis

- `temp_sub` — Tempo de subida (3–55 s)
- `temp_des` — Tempo de descida (3–55 s)

## Estrutura do projeto

```
SoftStarter_01/
├── Src/
│   ├── main.c
│   ├── adc.c / dma.c / gpio.c
│   ├── i2c.c / i2c-lcd.c
│   ├── tim.c / usart.c
│   └── system_stm32f4xx.c
├── Inc/
├── Drivers/
└── STM32F446RE_FLASH.ld
```

## IDE

STM32CubeIDE / Atollic TrueSTUDIO

## Escola

Centro Tecnológico Liberato — Novo Hamburgo/RS
