################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Config/Src/battery_config.c \
../Config/Src/battery_profiles.c \
../Config/Src/bq41z90_config.c 

OBJS += \
./Config/Src/battery_config.o \
./Config/Src/battery_profiles.o \
./Config/Src/bq41z90_config.o 

C_DEPS += \
./Config/Src/battery_config.d \
./Config/Src/battery_profiles.d \
./Config/Src/bq41z90_config.d 


# Each subdirectory must supply rules for building sources it contributes
Config/Src/%.o Config/Src/%.su Config/Src/%.cyclo: ../Config/Src/%.c Config/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -I../Middleware/BQ41Z90/Inc -I../Middleware/CLI/Inc -I../Middleware/LOGGING/Inc -I../Config/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Config-2f-Src

clean-Config-2f-Src:
	-$(RM) ./Config/Src/battery_config.cyclo ./Config/Src/battery_config.d ./Config/Src/battery_config.o ./Config/Src/battery_config.su ./Config/Src/battery_profiles.cyclo ./Config/Src/battery_profiles.d ./Config/Src/battery_profiles.o ./Config/Src/battery_profiles.su ./Config/Src/bq41z90_config.cyclo ./Config/Src/bq41z90_config.d ./Config/Src/bq41z90_config.o ./Config/Src/bq41z90_config.su

.PHONY: clean-Config-2f-Src

