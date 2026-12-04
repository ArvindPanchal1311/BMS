# Project Folder Structure

```text
BatteryCharger_NUCLEO-F302R8/
│
├── Core/
│   ├── Inc/
│   └── Src/
│
├── Application/
│   ├── app_main.c
│   ├── app_battery_manager.c
│   └── app_battery_manager.h
|   |__ app
│
├── Middleware/
│   ├── Logging/
│   │   ├── svc_log.c
│   │   └── svc_log.h
│   │
│   ├── CLI/
│   │   ├── svc_cli.c
│   │   └── svc_cli.h
│   │
│   └── BQ41Z90/
│       ├── svc_bq41z90.c
│       └── svc_bq41z90.h
│
└── Drivers/
|    ├── UART/
|    │   ├── uart_dma.c
|    │   └── uart_dma.h
|    │
|   └── SMBUS/
|       ├── drv_smbus.c
|        └── drv_smbus.h
│
└── README.md