# Pin Mapping Table
## Device Connections

| Device | Connection | Notes | 
| ----- | ----- | ----- |
| **Traffic light module 1** | `D3 - D4` | 2 signals $\rightarrow$ 4 states | 
| **Traffic light module 2** | `D5 - D6` | 2 signals $\rightarrow$ 4 states | 
| **Button module 1** | `D7 - D8` | 2 buttons, wired directly to GPIO | 
| **Button module 2** | `D9 - D10` | 2 buttons, wired directly to GPIO | 
| **DHT20 sensor, LCD** | `I2C slot (red)` | All four red I2C slots are connected in parallel to the same `I2C1` bus (`D15`/`D14`). | 
| **On-board LEDs / USER button** | `PA5`, `PC9` / `PC13` | Built into the board | 

---

## Pin Mapping Table
| Arduino / Header pin | STM32 pin | GPIO mode | User Label in `.ioc` |
| ----- | ----- | ----- | ----- |
| **D3** | `PB3` | `GPIO_Output` (Push-Pull) | `TL1_A` | 
| **D4** | `PB5` | `GPIO_Output` (Push-Pull) | `TL1_B` | 
| **D5** | `PB4` | `GPIO_Output` (Push-Pull) | `TL2_A` | 
| **D6** | `PB10` | `GPIO_Output` (Push-Pull) | `TL2_B` | 
| **D7** | `PA8` | `GPIO_Input` | `BTN_1` | 
| **D8** | `PA9` | `GPIO_Input` | `BTN_2` |
| **D9** | `PC7` | `GPIO_Input` | `BTN_3` |
| **D10** | `PB6` | `GPIO_Input` | `BTN_4` |
| **D15 (SCL)** | `PB8` | `I2C1_SCL` (Alternate Function Open Drain) | `I2C_SCL` |
| **D14 (SDA)** | `PB9` | `I2C1_SDA` (Alternate Function Open Drain) | `I2C_SDA` |
| **USER_LED1 (D13)** | `PA5` | `GPIO_Output` (Push-Pull) | `LED_PA5` | 
| **USER_LED2** | `PC9` | `GPIO_Output` (Push-Pull) | `LED_PC9` |
| **USER_BUTTON** | `PC13` | `GPIO_Input` | `BTN_USER` |

---
