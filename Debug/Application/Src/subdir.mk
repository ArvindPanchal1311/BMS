################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/Src/app_command.c \
../Application/Src/app_main.c \
../Application/Src/battery_manager.c \
../Application/Src/charge_manager.c \
../Application/Src/chemistry_config.c \
../Application/Src/discharge_manager.c \
../Application/Src/gauge_monitor.c \
../Application/Src/manufacturer_access.c 

OBJS += \
./Application/Src/app_command.o \
./Application/Src/app_main.o \
./Application/Src/battery_manager.o \
./Application/Src/charge_manager.o \
./Application/Src/chemistry_config.o \
./Application/Src/discharge_manager.o \
./Application/Src/gauge_monitor.o \
./Application/Src/manufacturer_access.o 

C_DEPS += \
./Application/Src/app_command.d \
./Application/Src/app_main.d \
./Application/Src/battery_manager.d \
./Application/Src/charge_manager.d \
./Application/Src/chemistry_config.d \
./Application/Src/discharge_manager.d \
./Application/Src/gauge_monitor.d \
./Application/Src/manufacturer_access.d 


# Each subdirectory must supply rules for building sources it contributes
Application/Src/%.o Application/Src/%.su Application/Src/%.cyclo: ../Application/Src/%.c Application/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -I../Middleware/BQ41Z90/Inc -I../Middleware/CLI/Inc -I../Middleware/LOGGING/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-Src

clean-Application-2f-Src:
	-$(RM) ./Application/Src/app_command.cyclo ./Application/Src/app_command.d ./Application/Src/app_command.o ./Application/Src/app_command.su ./Application/Src/app_main.cyclo ./Application/Src/app_main.d ./Application/Src/app_main.o ./Application/Src/app_main.su ./Application/Src/battery_manager.cyclo ./Application/Src/battery_manager.d ./Application/Src/battery_manager.o ./Application/Src/battery_manager.su ./Application/Src/charge_manager.cyclo ./Application/Src/charge_manager.d ./Application/Src/charge_manager.o ./Application/Src/charge_manager.su ./Application/Src/chemistry_config.cyclo ./Application/Src/chemistry_config.d ./Application/Src/chemistry_config.o ./Application/Src/chemistry_config.su ./Application/Src/discharge_manager.cyclo ./Application/Src/discharge_manager.d ./Application/Src/discharge_manager.o ./Application/Src/discharge_manager.su ./Application/Src/gauge_monitor.cyclo ./Application/Src/gauge_monitor.d ./Application/Src/gauge_monitor.o ./Application/Src/gauge_monitor.su ./Application/Src/manufacturer_access.cyclo ./Application/Src/manufacturer_access.d ./Application/Src/manufacturer_access.o ./Application/Src/manufacturer_access.su

.PHONY: clean-Application-2f-Src

